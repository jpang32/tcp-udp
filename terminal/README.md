# Terminal

`gpu-tui` shows the power draw of a GPU. It runs a monitor command and draws
the samples that command prints.

## Build and run

You need CMake 3.17 or newer, a C++17 compiler and Git. The first configure
downloads FTXUI v6.1.9 from GitHub into `terminal/build/`; nothing is installed
on the system.

From the repository root:

```
cmake -S terminal -B terminal/build
cmake --build terminal/build
```

Demo with made-up data (builds the mock monitor first):

```
(cd monitor && make)
./terminal/build/gpu-tui monitor/build/monitor
```

A real GPU on EC2, over SSH (see [monitor/README.md](../monitor/README.md) for
the setup):

```
./terminal/build/gpu-tui monitor/remote.sh <instance-id> <region>
```

Press `q` or Ctrl-C to quit. Make the terminal at least 80x24.

## Input

One line per sample on the command's stdout:

```
source=sim power_mw=42500 limit_mw=70000
```

`source` is `sim` (labelled SIMULATED) or `live` (labelled LIVE). Other lines
are ignored. The last four lines of stderr are shown in red, and if the command
ends, the screen says why and stays open.

The command cannot ask questions: it has no keyboard input and no terminal. For
SSH, load your key into an agent and accept the host key by hand beforehand.

## Code

- `main.cpp`: parsing and the screen.
- `child.h`, `child.cpp`: running the command (plain POSIX, no FTXUI).

## The FTXUI pieces used

FTXUI has three layers: `screen` (a grid of characters), `dom` (describes a
layout) and `component` (handles input and the main loop).

- **Element** (`dom`): a description of what to draw, rebuilt on every redraw.
  `text`, `paragraph`, `separator`, `gauge` and `graph` are leaves. `hbox` and
  `vbox` arrange elements side by side or top to bottom.
- **Decorators**: `element | border | bold | color(Color::Red)` wraps an
  element. `flex` and `filler()` take up spare space, and `size` fixes a width
  or height.
- **graph**: takes a function. FTXUI passes it the width and height available
  and expects one value per column, two columns per character cell.
- **Renderer**: a component that returns an Element, here `Draw(state)`.
- **CatchEvent**: intercepts key presses, here `q`.
- **ScreenInteractive** and **Loop**: own the terminal and process events.
  FTXUI only redraws after an event, so new data posts `Event::Custom`. We call
  `Loop::RunOnce()` from our own `while` loop instead of `screen.Loop()`, so
  that we can also check for new data, and only one thread ever calls FTXUI.
