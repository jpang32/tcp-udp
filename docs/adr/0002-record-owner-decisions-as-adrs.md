# 0002. Record owner decisions as ADRs

- **Status:** Accepted
- **Date:** 2026-12-25
- **Deciders:** jpang32 (project owner)

## Context

The project owner wants notes of the decisions they make over time, and the reason for each one. Agents also write decision records, so the two need to be told apart.

## Decision

Owner decisions are kept in `docs/adr/` with all other records. Each record names who made the decision in its `Deciders` field.

## Consequences

There is one place to look for why the project is the way it is, and the index shows which decisions were the owner's. Every new record needs the `Deciders` field filled in.
