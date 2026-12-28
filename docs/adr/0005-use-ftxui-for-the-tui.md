# 0005. Use FTXUI for the TUI

- **Status:** Accepted
- **Date:** 2026-12-25
- **Deciders:** jpang32 (project owner)

## Context

The project needs a framework for the TUI. Three options were considered:

- **ncurses** is portable across terminals on different operating systems. I don't anticipate wide adoption of this project, so portability is a lower priority than meeting certain technical requirements. ncurses also takes more effort to set up than many other frameworks, and it works on the terminal grid at a very low level, which I don't need.
- **Ratatui** is a popular and fast framework built on Rust, with a simple API that is not as low-level as ncurses. It was a good contender.
- **FTXUI** is a framework written in C++.

## Decision

Use FTXUI. The telemetry library that monitors GPU metrics will likely be written in C or C++, so the contract between it (or the middleware between them) and FTXUI should be easier to resolve than with a framework built on Rust.

## Consequences

- The TUI is written in C++, so building it needs a C++ compiler.
- A C or C++ telemetry library can be used without a bridge between languages.
- Portability across terminals is not a priority in this choice.
- If the telemetry library turns out not to be C or C++, the main reason for choosing FTXUI over Ratatui should be revisited.
