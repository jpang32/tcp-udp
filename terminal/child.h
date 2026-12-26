// Runs a command and collects the lines it prints, without blocking the UI.
#pragma once

#include <sys/types.h>

#include <atomic>
#include <deque>
#include <mutex>
#include <string>
#include <thread>
#include <vector>

struct Line {
  bool is_stderr;
  std::string text;
};

// What happened since the last call to Child::Take().
struct Update {
  std::vector<Line> lines;
  std::string exit_message;  // Empty while the command is still running.
};

class Child {
 public:
  // Starts argv[0] with the arguments argv. argv must end with a null pointer.
  // Throws std::system_error if the process cannot be created.
  explicit Child(char* const argv[]);

  // Stops the command and everything it started.
  ~Child();

  Child(const Child&) = delete;
  Child& operator=(const Child&) = delete;

  // Safe to call while the reader thread is running.
  Update Take();

 private:
  void Read();  // Body of the reader thread.
  void Push(bool is_stderr, std::string text);

  pid_t pid_ = -1;
  int out_fd_ = -1;
  int err_fd_ = -1;
  bool reaped_ = false;  // Reader thread only, until it is joined.
  std::atomic<bool> stop_{false};

  std::mutex mutex_;  // Guards lines_ and exit_message_.
  std::deque<Line> lines_;
  std::string exit_message_;

  std::thread reader_;  // Last, so the members it uses are ready first.
};
