# 0001. Learning project: report bugs, do not auto-fix them

- **Status:** Accepted
- **Date:** 2026-12-22

## Context

This project is a learning project. The owner wants to find and debug problems personally in order to build their own skills. Agents working in the repo are tempted to fix bugs automatically, which would take that learning away.

## Decision

When an agent finds a bug in the project's scripts, it describes the bug (file, line, observed behavior, and likely cause) and does not change the code to fix it. The owner decides when and how to fix it.

This applies to code the owner wrote. It does not stop an agent from making changes the owner asks for directly.

## Consequences

- The owner keeps the debugging practice and understands the code they ship.
- Bugs can stay open longer, because fixes wait for the owner.
- Agents must record their reasoning about bugs in the [agent decision log](../../protocol/agent-decision-log.md), so the owner can see what was found and why it was not changed.
