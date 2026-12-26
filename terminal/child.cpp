#include "child.h"

#include <fcntl.h>
#include <poll.h>
#include <signal.h>
#include <sys/wait.h>
#include <unistd.h>

#include <cerrno>
#include <chrono>
#include <cstdio>
#include <cstring>
#include <system_error>
#include <utility>

namespace {

constexpr size_t kMaxLineLength = 1000;
constexpr size_t kMaxQueuedLines = 1000;

[[noreturn]] void Fail(const char* what) {
  throw std::system_error(errno, std::generic_category(), what);
}

std::string Describe(int status) {
  if (WIFEXITED(status))
    return "command exited with status " + std::to_string(WEXITSTATUS(status));
  if (WIFSIGNALED(status))
    return std::string("command killed: ") + strsignal(WTERMSIG(status));
  return "command ended";
}

}  // namespace

Child::Child(char* const argv[]) {
  int out[2];
  int err[2];
  if (pipe(out) != 0 || pipe(err) != 0) Fail("pipe");

  pid_ = fork();
  if (pid_ < 0) Fail("fork");

  if (pid_ == 0) {
    // In the child. A new session has no controlling terminal, so nothing the
    // command runs (ssh, for one) can read keys or write over the screen. It
    // also makes the child a process group leader, so we can stop the group.
    setsid();
    const int null_fd = open("/dev/null", O_RDONLY);
    dup2(null_fd, STDIN_FILENO);
    dup2(out[1], STDOUT_FILENO);
    dup2(err[1], STDERR_FILENO);
    for (int fd : {null_fd, out[0], out[1], err[0], err[1]})
      if (fd > STDERR_FILENO) close(fd);
    execvp(argv[0], argv);
    // Only reached if exec failed. The parent reads this from the pipe.
    std::fprintf(stderr, "cannot run %s: %s\n", argv[0], std::strerror(errno));
    _exit(127);
  }

  close(out[1]);
  close(err[1]);
  out_fd_ = out[0];
  err_fd_ = err[0];
  fcntl(out_fd_, F_SETFL, O_NONBLOCK);
  fcntl(err_fd_, F_SETFL, O_NONBLOCK);
  reader_ = std::thread(&Child::Read, this);
}

Child::~Child() {
  stop_ = true;
  reader_.join();

  if (!reaped_) {
    // Ask politely, wait up to half a second, then force.
    if (kill(-pid_, SIGTERM) != 0) kill(pid_, SIGTERM);
    for (int i = 0; i < 50 && !reaped_; ++i) {
      reaped_ = waitpid(pid_, nullptr, WNOHANG) == pid_;
      if (!reaped_) std::this_thread::sleep_for(std::chrono::milliseconds(10));
    }
    if (kill(-pid_, SIGKILL) != 0) kill(pid_, SIGKILL);
    if (!reaped_) waitpid(pid_, nullptr, 0);
  }

  close(out_fd_);
  close(err_fd_);
}

Update Child::Take() {
  std::lock_guard<std::mutex> lock(mutex_);
  Update update;
  update.lines.assign(lines_.begin(), lines_.end());
  update.exit_message = exit_message_;
  lines_.clear();
  return update;
}

void Child::Push(bool is_stderr, std::string text) {
  std::lock_guard<std::mutex> lock(mutex_);
  lines_.push_back({is_stderr, std::move(text)});
  if (lines_.size() > kMaxQueuedLines) lines_.pop_front();
}

void Child::Read() {
  // poll() skips entries whose fd is negative, which is how we retire a stream.
  pollfd fds[2] = {{out_fd_, POLLIN, 0}, {err_fd_, POLLIN, 0}};
  std::string partial[2];  // Text after the last newline, per stream.

  // Reads what is available now and queues each complete line.
  auto read_stream = [&](int i) {
    char buffer[4096];
    const ssize_t n = read(fds[i].fd, buffer, sizeof buffer);
    if (n == 0) fds[i].fd = -1;  // End of file.
    for (ssize_t k = 0; k < n; ++k) {
      if (buffer[k] == '\n') {
        Push(i == 1, std::move(partial[i]));
        partial[i].clear();
      } else if (partial[i].size() < kMaxLineLength) {
        partial[i] += buffer[k];
      }
    }
    return n > 0;
  };

  while (!stop_) {
    // The timeout lets us notice stop_ and a command that has exited.
    poll(fds, 2, 100);
    for (int i = 0; i < 2; ++i)
      if (fds[i].fd >= 0) read_stream(i);

    int status = 0;
    if (waitpid(pid_, &status, WNOHANG) != pid_) continue;
    reaped_ = true;
    kill(-pid_, SIGKILL);  // Anything the command left running.

    // Collect what is still in the pipes. Bounded, in case a process that left
    // the group keeps writing.
    for (int i = 0; i < 2; ++i) {
      for (int n = 0; n < 100 && fds[i].fd >= 0 && read_stream(i); ++n) {
      }
      if (!partial[i].empty()) Push(i == 1, std::move(partial[i]));
    }

    std::lock_guard<std::mutex> lock(mutex_);
    exit_message_ = Describe(status);
    return;
  }
}
