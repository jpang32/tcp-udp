# 0003. Use the `sonnet` alias for the project model

- **Status:** Accepted
- **Date:** 2026-12-25
- **Deciders:** jpang32 (project owner)

## Context

The owner wants new sessions in this project to always use the latest Sonnet model.

## Decision

`.claude/settings.json` sets `"model": "sonnet"` and not a versioned model ID.

## Consequences

New Sonnet releases are picked up without editing the file, as long as Claude Code is up to date. The model can change without any change in this repository.
