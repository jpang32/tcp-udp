# 0009. Run the monitor as a child process of the TUI

- **Status:** Accepted
- **Date:** 2026-12-26
- **Deciders:** terminal

## Context

The TUI gets its samples as text lines from another program (ADR 0008). It has
to read them without blocking the keyboard, keep the program's output from
corrupting the screen, and leave nothing running after it quits.

## Decision

The TUI starts the command given on its command line. It does not read samples
from its own stdin, which stays connected to the keyboard.

The command runs in a new session, with stdin set to `/dev/null` and stdout and
stderr connected to pipes. A background thread reads the pipes into a queue. The
UI thread drains the queue from its own loop around `ftxui::Loop::RunOnce()`, so
only one thread calls FTXUI. In FTXUI 6.1.9, posting from another thread while
the screen is exiting is not synchronized.

On quit, the TUI sends SIGTERM to the command's process group, then SIGKILL
after half a second.

## Consequences

- Stderr can be shown on screen, and the keyboard keeps working.
- The command cannot prompt for input, so SSH keys and host keys must be set up
  beforehand.
- The UI thread wakes about 30 times a second even when no data arrives.
- If the TUI is killed with SIGKILL or crashes, the command keeps running until
  its next write fails.
- The process code is POSIX only.
