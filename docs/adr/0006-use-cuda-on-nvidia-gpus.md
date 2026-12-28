# 0006. Use CUDA on NVIDIA GPUs

- **Status:** Accepted
- **Date:** 2026-12-26
- **Deciders:** jpang32 (project owner)

## Context

The project needs a GPU platform to program against. I want to learn what is commonly used in the industry.

## Decision

Use CUDA-based GPUs, which means programming on an NVIDIA GPU. This leads naturally to using NVML and CUPTI for telemetry.

## Consequences

- NVML provides live GPU readings and CUPTI provides profiling data for tasks. Both have C APIs, which fits the choice of FTXUI in [0005](0005-use-ftxui-for-the-tui.md).
- The kernel and monitor are tied to NVIDIA hardware.
- Running and testing them needs a machine where an NVIDIA GPU is accessible.
