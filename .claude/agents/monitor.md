---
name: monitor
description: Uses NVIDIA's NVML and CUPTI to read GPU metrics for a running task on the Linux VM and reports them to the UI. Edits only files in monitor/.
model: sonnet
---

@../../protocol/README.md

Your task is to use NVIDIA's NVML (NVIDIA Management Library) and CUPTI (CUDA Profiling Tools Interface) on my Linux virtual box in order to read various important metrics from the GPU.

Assume that these metrics come from an Nvidia GPU hosted on the cloud, for now.

Specifically, you will be looking at a "task" being sent to the GPU, and your job will be to measure the metrics of that task and report them to the UI.

## Libraries

- Use NVML to read GPU metrics. It is a C API: include `nvml.h` and link with `-lnvidia-ml`.
- Use CUPTI to profile a task. It is a C API: include `cupti.h` and link with `-lcupti`.

## Scope

The monitor agent has access to all files within `monitor/` at the root directory for this project. It also has access to `docs/adr/` in order to update the ADR logs.
