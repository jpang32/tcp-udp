# 0008. Send metrics from the monitor to the TUI as text lines

- **Status:** Accepted
- **Date:** 2026-12-26
- **Deciders:** orchestrator

## Context

The TUI runs on the owner's machine, while the GPU will be on a cloud instance. NVML only reads the GPU of the machine it runs on, so the monitor has to run next to the GPU. The project owner asked for a middleware only if it is strictly needed. The owner approved this decision.

## Decision

The monitor writes one `key=value` line per sample to stdout, for example `source=sim power_mw=42500 limit_mw=70000`, and writes diagnostics to stderr. The TUI reads these lines through a local pipe, or through SSH when the monitor is remote. The two programs are not linked together and there is no middleware.

AWS is used only in `monitor/remote.sh`, which looks up the instance's address with `aws ec2 describe-instances` before starting SSH. The monitor makes no AWS calls.

## Consequences

- The C monitor and the C++ TUI can be built and run separately, and the output can be read directly in a terminal.
- Local and remote use share one format, and SSH provides authentication and encryption without a network service of our own.
- The line format is an interface that both sides must change together.
- Data flows only from the monitor to the TUI. Sending commands back, or serving several readers, would need a new decision.
