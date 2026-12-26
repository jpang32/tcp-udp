# 0007. Mock libnvidia-ml for the demo

- **Status:** Accepted
- **Date:** 2026-12-26
- **Deciders:** orchestrator

## Context

The development machine is an arm64 Mac with no NVIDIA GPU and no `libnvidia-ml`, and no cloud GPU instance is set up yet. The project owner asked for a demo on made-up data, with the wiring to connect to an NVIDIA GPU in the cloud later. The owner approved this decision.

## Decision

The monitor calls the real NVML functions. For the demo, `monitor/mock/` supplies an `nvml.h` and an implementation of only those functions, with matching signatures and return codes. The default `make` target builds with the mock and `make live` builds with the system header and `-lnvidia-ml`. The monitor source is the same in both builds, and each output line is labelled `source=sim` or `source=live`.

## Consequences

- The demo runs without a GPU, and moving to a real GPU needs no source change.
- Every new NVML call needs a matching addition to the mock.
- The mock cannot show that the code works with the real library. Its values and failure behaviour are invented, so the live build still needs testing on real hardware.
