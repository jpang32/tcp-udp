# GPU power monitor: design

Shows the power draw of one GPU in a terminal, once a second. This describes
version 0.2.0. Update it when the design changes; the reasons behind the design
are in the [ADRs](../adr/README.md).

## Overview

Two separate programs. The monitor reads the GPU and prints text. The TUI starts
the monitor and draws what it prints.

```
┌──────────────────────┐   source=sim power_mw=42500 limit_mw=70000   ┌──────────────────────┐
│ gpu-tui              │◄─────────────── stdout, 1 line/s ────────────│ monitor              │
│ terminal/  C++ FTXUI │◄─────────────── stderr, errors ──────────────│ monitor/  C, NVML    │
└──────────────────────┘                                              └──────────────────────┘
```

## Where each part runs

### Demo (today)

Everything is on the development machine, and the readings are made up.

```
┌─ Mac ─────────────────────────────────────────────────────────┐
│                                                               │
│  gpu-tui ◄──pipe── monitor.c ──calls──► monitor/mock/nvml.c   │
│                                         (imitates a Tesla T4) │
└───────────────────────────────────────────────────────────────┘
```

### Cloud GPU (not yet tested)

```
┌─ Mac ─────────────────────┐            ┌─ EC2 GPU instance ─────────────┐
│                           │            │                                │
│  gpu-tui                  │            │  monitor.c                     │
│    │ starts               │            │    │ NVML calls                │
│    ▼                      │            │    ▼                           │
│  monitor/remote.sh        │    SSH     │  libnvidia-ml.so               │
│    becomes ssh ◄──────────┼────────────┤    │ ioctl                     │
│    │                      │            │    ▼                           │
│    │ before connecting:   │            │  NVIDIA kernel driver          │
│    │ look up the address  │            │    │ PCIe                      │
└────┼──────────────────────┘            │    ▼                           │
     ▼                                   │  GPU                           │
  AWS EC2 API                            └────────────────────────────────┘
  describe-instances (read-only)
```

`monitor.c` is the same file in both cases. The build picks what it links to:

| Command | NVML implementation | Label on screen |
|---------|---------------------|-----------------|
| `make -C monitor` | `monitor/mock/` | `SIMULATED` |
| `make -C monitor live` | system `libnvidia-ml` | `LIVE` |

## Monitor: NVML call sequence

```
nvmlInit_v2
     │
     ▼
nvmlDeviceGetHandleByIndex_v2 (GPU 0)
     │
     ▼
┌─► nvmlDeviceGetEnforcedPowerLimit
│        │
│        ▼
│   nvmlDeviceGetPowerUsage
│        │
│        ▼
│   print one line, flush ──── output closed ───┐
│        │                                      │
│        ▼                                      ▼
└─── sleep 1 s                            nvmlShutdown ──► exit 0
```

A failed NVML call prints a message to stderr and ends the program with a
nonzero status.

## TUI: inside `gpu-tui`

```
command (monitor or remote.sh)
   │ stdout          │ stderr
   ▼                 ▼
┌─ reader thread (child.cpp) ──────────┐
│ poll both pipes, split into lines,   │
│ notice when the command exits        │
└────────────────┬─────────────────────┘
                 ▼
          queue (mutex)
                 │ Child::Take(), about 30 times a second
                 ▼
┌─ UI thread (main.cpp) ───────────────┐
│ parse lines into State ──► Draw() ───┼──► terminal
│ keyboard: q quits                    │
└──────────────────────────────────────┘
```

On quit, the TUI sends SIGTERM to the command's process group, and SIGKILL after
half a second. If the command exits on its own, the screen shows why and stays
open until `q`.

## Not in this design yet

- Per-task metrics (needs CUPTI and a task from `kernel/`).
- Frames from the Pico firmware.
- A warning when readings stop arriving but the command is still running.
- Creating, starting or stopping the EC2 instance.
