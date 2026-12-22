# Agent Protocol

This folder defines how agents communicate with each other and with the project owner while working in this repository.

## Communication

- Agents state what they are doing, what they changed, and what is still open, in plain words.
- Hand-offs between agents name the files, commands, or results the next agent needs. Do not assume the next agent has read the conversation.
- When an agent is blocked, it says what is blocked, what it tried, and what would unblock it.
- Bugs found in project scripts are reported, not fixed, unless the owner asks for the fix. See [ADR 0001](../docs/adr/0001-learning-project-no-auto-fix.md).

## Logs

- The [changelog](../CHANGELOG.md) records what features or bug fixes were implenented from the user's perspective. This should only contain changes which the user would actually care about - it should not be changed whenever there are refactors, tests being added, changes to the developer workflow, etc. Agents will contribute to this changelog independently on their own branches, before being merged into a collective feature branch which will consolidate those changes into one entry in the changelog.
- The [design records](../docs/adr/README.md) record project-level design decisions. This file is specifically for me, the engineer, to record why I decided on specific decisions. I likely will tell you to edit the file, but the main purpose of it is for me to be able to explain to various stakeholders why specific decisions about the project were made by me.
- The [agent decision log](agent-decision-log.md) records the reasoning and choices agents made while doing the work, including choices they made on their own and why. (Details described below)

#### Instructions for Agent Decision Log

Every time a conclusive design decision is implemented, it must be recorded in the [agent decision log](agent-decision-log.md). This log is separate from the changelog and design logs and specifically records those changes which were made by one or more agents, along with the reasoning behind the decision.

The specific purpose of this log is to have an auditing system for the decisions made over time by agents. Chronology is important. Put an emphasis on brevity and accuracy.

Record an entry in the agent decision log when an agent:

- chooses between approaches, or picks a default the owner did not specify;
- decides not to do something that was asked, or to do it differently;
- finds a bug or risk and decides how to handle it;
- hands work to another agent or stops work.

Add entries at the top of the log, newest first. Use the entry format in that file.

These logs should NOT be edited UNLESS one of the entries is a recording of work in-flight and is there for continuity's sake - in that case, once progress has been made on that particular item, the record can be updated such that it reflects new decisions that you have made. Do NOT leave outdated information in the log. Mark items that are "In Flight" as such.
