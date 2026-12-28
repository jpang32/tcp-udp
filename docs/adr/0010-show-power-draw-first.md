# 0010. Show GPU power draw as the first metric

- **Status:** Accepted
- **Date:** 2026-12-26
- **Deciders:** jpang32 (project owner)

## Context

The first version of the TUI shows a single metric from NVML. Utilization, memory used, temperature and power were the candidates.

## Decision

Show power draw for now. The reason was not recorded.

## Consequences

- The monitor reads `nvmlDeviceGetPowerUsage`, and reads the enforced power limit to scale the display.
- The reading covers the whole GPU and is not attributed to a task. Per-task metrics need CUPTI.
