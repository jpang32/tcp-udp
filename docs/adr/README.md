# Architecture Decision Records

This folder is the design philosophy log for the project. Each file records one significant design decision: the context, the decision, and its consequences. Together they show why the project is built the way it is.

These are [Architecture Decision Records (ADRs)](https://adr.github.io/), the common industry format for this purpose.

## Rules

- Each record is numbered in order: `NNNN-short-title.md`. Numbers are never reused.
- Records are never edited to change a decision. To reverse one, write a new record that supersedes it and update the old record's status to `Superseded by NNNN`.
- Use [template.md](template.md) for new records.
- The `Deciders` field says who made the decision. `jpang32` marks a decision the project owner made personally. An agent name (such as `kernel`) or `orchestrator` marks a decision an agent made.
- Record the reason the decider actually gave. If no reason was given, write "Not recorded" instead of guessing.

## Index

| No. | Title | Status | Deciders |
|-----|-------|--------|----------|
| [0002](0002-record-owner-decisions-as-adrs.md) | Record owner decisions as ADRs | Accepted | jpang32 |
| [0003](0003-use-sonnet-alias-for-project-model.md) | Use the `sonnet` alias for the project model | Accepted | jpang32 |
| [0004](0004-mimic-hardware-with-wokwi.md) | Mimic hardware with the Wokwi Custom Chips API | Accepted | jpang32 |
| [0005](0005-use-ftxui-for-the-tui.md) | Use FTXUI for the TUI | Accepted | jpang32 |
| [0006](0006-use-cuda-on-nvidia-gpus.md) | Use CUDA on NVIDIA GPUs | Accepted | jpang32 |
| [0007](0007-mock-nvml-for-the-demo.md) | Mock libnvidia-ml for the demo | Accepted | orchestrator |
| [0008](0008-monitor-to-tui-text-lines.md) | Send metrics from the monitor to the TUI as text lines | Accepted | orchestrator |
| [0009](0009-run-monitor-as-child-process.md) | Run the monitor as a child process of the TUI | Accepted | terminal |
| [0010](0010-show-power-draw-first.md) | Show GPU power draw as the first metric | Accepted | jpang32 |
