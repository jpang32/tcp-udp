// gpu-tui: shows the GPU power draw reported by a monitor command.
#include <algorithm>
#include <chrono>
#include <csignal>
#include <cstdio>
#include <deque>
#include <exception>
#include <regex>
#include <string>
#include <thread>
#include <vector>

#include <ftxui/component/component.hpp>
#include <ftxui/component/loop.hpp>
#include <ftxui/component/screen_interactive.hpp>
#include <ftxui/dom/elements.hpp>

#include "child.h"

using namespace ftxui;

namespace {

constexpr int kHistory = 60;      // Samples in the graph.
constexpr int kErrorLines = 4;    // Lines of stderr kept on screen.
constexpr int kAxisWidth = 9;     // Columns for the graph's watt labels.

// Everything the screen shows. Only the UI thread touches it.
struct State {
  std::string source;  // "sim" or "live". Empty until the first sample.
  unsigned long power_mw = 0;
  unsigned long limit_mw = 0;
  std::deque<unsigned long> history;  // Newest at the back.
  std::deque<std::string> errors;
  std::string exit_message;
};

// Applies one line of the monitor's stdout. Malformed lines are ignored.
void ParseSample(const std::string& line, State& state) {
  static const std::regex format(
      "source=(sim|live) power_mw=([0-9]{1,9}) limit_mw=([0-9]{1,9})\r?");
  std::smatch match;
  if (!std::regex_match(line, match, format)) return;
  state.source = match[1];
  state.power_mw = std::stoul(match[2]);
  state.limit_mw = std::stoul(match[3]);
  state.history.push_back(state.power_mw);
  if (state.history.size() > kHistory) state.history.pop_front();
}

// Control characters (escape sequences, carriage returns) would move the cursor
// and corrupt the screen.
std::string Printable(std::string text) {
  for (char& c : text)
    if (static_cast<unsigned char>(c) < 0x20 || c == 0x7f) c = ' ';
  return text;
}

void Apply(const Update& update, State& state) {
  for (const Line& line : update.lines) {
    if (!line.is_stderr) {
      ParseSample(line.text, state);
      continue;
    }
    state.errors.push_back(Printable(line.text));
    if (state.errors.size() > kErrorLines) state.errors.pop_front();
  }
  state.exit_message = update.exit_message;
}

std::string Watts(unsigned long mw) {
  char buffer[32];
  std::snprintf(buffer, sizeof buffer, "%.1f W", mw / 1000.0);
  return buffer;
}

Element SourceLabel(const std::string& source) {
  if (source == "sim") return text(" SIMULATED ") | inverted | color(Color::Yellow);
  if (source == "live") return text(" LIVE ") | inverted | color(Color::Green);
  return text(" NO DATA ") | dim;
}

Element PowerPanel(const State& state) {
  if (state.history.empty()) {
    return vbox({
        text(state.exit_message.empty() ? "Waiting for the first sample..."
                                        : "No samples received."),
        text(""),
    });
  }
  const float ratio =
      state.limit_mw ? static_cast<float>(state.power_mw) / state.limit_mw : 0;
  const std::string percent =
      std::to_string(static_cast<int>(ratio * 100 + 0.5f)) + "%";
  return vbox({
      hbox({
          text(state.exit_message.empty() ? "Power  " : "Last reading  "),
          text(Watts(state.power_mw)) | bold,
          text(" of " + Watts(state.limit_mw) + " limit (" + percent + ")"),
      }),
      gauge(std::min(ratio, 1.0f)),
  });
}

Element HistoryGraph(const State& state) {
  // The top of the graph is the limit, or the highest sample if one exceeds it.
  unsigned long top = std::max(state.limit_mw, 1UL);
  for (unsigned long mw : state.history) top = std::max(top, mw);

  // FTXUI asks for `width` points, two per character cell, each a height from
  // 0 to height - 1 in half cells. -1 draws nothing.
  auto points = [&state, top](int width, int height) {
    std::vector<int> out(width, -1);
    const int count = static_cast<int>(state.history.size());
    for (int x = 0; x < width; ++x) {
      // Which of the kHistory slots this point falls in; newest on the right.
      const int i = x * kHistory / width - (kHistory - count);
      if (i >= 0)
        out[x] = static_cast<int>(
            static_cast<double>(state.history[i]) / top * (height - 1));
    }
    return out;
  };

  return vbox({
      hbox({
          vbox({
              text(state.history.empty() ? "" : Watts(top)),
              filler(),
              text("0 W"),
          }) | size(WIDTH, EQUAL, kAxisWidth),
          graph(points) | color(Color::Cyan) | size(WIDTH, EQUAL, kHistory),
      }) | flex,
      hbox({
          text("") | size(WIDTH, EQUAL, kAxisWidth),
          hbox({text("60 samples ago"), filler(), text("now")}) |
              size(WIDTH, EQUAL, kHistory),
      }) | dim,
  });
}

Element Draw(const State& state) {
  Elements rows = {
      hbox({text("GPU Power Monitor") | bold, filler(), SourceLabel(state.source)}),
      separator(),
      PowerPanel(state),
      separator(),
      HistoryGraph(state) | flex,
      separator(),
  };
  if (state.exit_message.empty())
    rows.push_back(text("Monitor running") | dim);
  else
    rows.push_back(text("Stopped: " + state.exit_message) | bold |
                   color(Color::Red));
  for (const std::string& line : state.errors)
    rows.push_back(paragraph(line) | color(Color::Red));
  rows.push_back(text("q: quit") | dim);

  return vbox(std::move(rows)) | border | size(WIDTH, EQUAL, 80) |
         size(HEIGHT, EQUAL, 24);
}

// Closing the terminal sends SIGHUP. FTXUI does not handle it, and without this
// we would die before stopping the command.
volatile std::sig_atomic_t hung_up = 0;
void OnHangUp(int) { hung_up = 1; }

}  // namespace

int main(int argc, char* argv[]) {
  if (argc < 2) {
    std::fprintf(stderr, "usage: %s <command> [args...]\n", argv[0]);
    return 2;
  }

  try {
    std::signal(SIGHUP, OnHangUp);
    Child child(argv + 1);  // argv ends with a null pointer, as execvp needs.
    State state;

    // Screen owns the terminal; Fullscreen uses the alternate screen, so the
    // shell's contents come back on exit.
    auto screen = ScreenInteractive::Fullscreen();

    // A Renderer is a component that draws an Element tree. CatchEvent sees
    // key presses first.
    auto view = Renderer([&] { return Draw(state); });
    view = CatchEvent(view, [&](const Event& event) {
      if (event == Event::Character('q')) {
        screen.Exit();
        return true;
      }
      return false;
    });

    // We step the loop ourselves so that only this thread ever calls FTXUI.
    Loop loop(&screen, view);
    while (!loop.HasQuitted() && !hung_up) {
      const Update update = child.Take();
      if (!update.lines.empty() || update.exit_message != state.exit_message) {
        Apply(update, state);
        screen.PostEvent(Event::Custom);  // Asks for a redraw.
      }
      loop.RunOnce();  // Handles pending keys and draws if needed.
      std::this_thread::sleep_for(std::chrono::milliseconds(30));
    }
  } catch (const std::exception& error) {
    std::fprintf(stderr, "gpu-tui: %s\n", error.what());
    return 1;
  }
  return 0;
}
