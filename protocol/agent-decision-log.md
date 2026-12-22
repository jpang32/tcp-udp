# Agent Decision Log

Records the reasoning and decisions made by agents while working in this repository. Newest entries go first. See [README.md](README.md) for further instructions.
s
## Entry format

```markdown
## YYYY-MM-DDTHH:MM:SS — Short title
- **Agent:** name of the agent or part of the system being worked on
- **Task:** what was being done
- **High-level decision:** what was chosen
- **Description:** reasoning for the decision, what other options were considered, any other relevant detail
```

---

## 2026-12-22 — Set up changelog, ADR folder, and agent protocol
- **Agent:** Claude Code (Haiku 5.5)
- **Task:** Create a changelog, a design philosophy log, and an agent protocol folder for the project.
- **High-level Decision:** Keep a Changelog at `CHANGELOG.md`. ADRs in `docs/adr/`. Protocol in `protocol/`, with a separate decision log at `protocol/agent-decision-log.md`.
- **Reasoning:** For the design log, considered either a single `DESIGN.md`, or the industry-standard Architecture Decision Records in `docs/adr/`. For the changelog, considered a free-form notes file, or Keep a Changelog. Both formats are widely recognized, so the owner and future agents will know how to read and write them. ADRs keep each decision separate, so decisions can be superseded without rewriting history.
