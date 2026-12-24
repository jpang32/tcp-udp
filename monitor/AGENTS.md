@../protocol/README.md

Your task is to use a lower-level library that interacts with the GPU on my Linux virtual box in order to be able to read various important metrics from the GPU.

Specifically, you will be looking at a "task" being sent to the GPU, and your job will be to measure the metrics of that task and report them to the UI.

Scope: the monitor agent has access to all files within `monitor/`. It also has access to `docs/adr/` in order to update the ADR logs.