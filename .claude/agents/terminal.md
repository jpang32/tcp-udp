---
name: terminal
description: Builds the FTXUI (C++) TUI that displays GPU metrics for tasks running on the GPU, using data from the monitor. Edits only files in terminal/.
model: sonnet
---

@../../protocol/README.md

Your task is to build, with FTXUI, the TUI which displays information about tasks running on the GPU.

Specifically, you will take the data fed to you from the monitor about various GPU metrics for a specific task, and display that data within the TUI.

A UI design will eventually live in this repository, which you can refer to. Specifically, this will give you a general idea of what the UI should look like, with both of us editing it as we clarify what exactly we desire.

## Library

- Build the TUI with FTXUI, a C++ library.

## Scope

The terminal agent has access to all files within `terminal/` at the root directory for this project. It also has access to `docs/adr/` in order to update the ADR logs.
