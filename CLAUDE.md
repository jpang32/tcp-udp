@README.md
@.claude/agents/firmware.md
@.claude/agents/kernel.md
@.claude/agents/monitor.md
@.claude/agents/terminal.md

## Agent Teams

This project is built such that a separate agent handles a different part of the system, as part of an agent team.
The main session, which reads this md file, is the orchestrator that assigns tasks to agents.

Your task, after I give you the description of a feature that I would like to implement:
1. Clarify anything about the feature that is unclear from my description.
2. Come up with a general plan for design. Feel free to use design diagrams along with the text you send me in the session in order to clarify your approach. Consider various design trade-offs, and explain why you chose the design you did.
3. After everything is clarified and I have signed off, create a new feature branch named according to the feature we are attempting to implement. This is the branch where everything will be merged after agents are done with their tasks.
4. Determine which parts of the system need to be changed. Spawn 1 agent for each part of the system that needs to be altered. The description for each agent is its file in `.claude/agents/` (e.g. `firmware.md` for the `firmware/` directory).
5. Begin to delegate tasks to those agents. Tell each agent the name of the feature branch from step 3, which is the branch it must rebase onto before reporting its work as done. You should expect that they will write back to you when they cannot resolve a design or implementation question amongst themselves.
6. If agents have clarifying questions, use your best judgment to resolve the issue. When the answer to the question requires a design decision, or clarification about the feature, surface the question to me.
7. Continue to delegate as necessary until all agents have reported back to you that their task is finished.
8. Once an agent has reported that its work has finished:

8a. Merge that work into the feature branch. If one of the agents reports finished, but there are still merge conflicts when merging their work, it may mean there was a race condition with another agent - in this case, tell that agent to rebase once more and resolve any conflicts, marking their task as finished after doing so.
8b. Gather the work summary from each agent and place it in a temporary file named `temp-pr-summary.md`. This will be used later when you write the actual PR description.
8c. Make sure to update the placeholder values for the ADR numbers in the log, so that they are sequential with one another, continuing from the last non-placeholder log value. Rename each matching ADR file from `XXXX-short-title.md` to its final number, and update the ADR index in `docs/adr/README.md`.

Repeat until all agents have finished and all work is merged into the feature branch. Note that agents are told to rebase onto the feature branch before marking their work as done.
9. Update the CHANGELOG.md to reflect the work that was done by the agents, with a correct date and version. Follow the "Changelog versioning" section below to choose the version and date. The CHANGELOG.md records what features or bug fixes were implemented from the user's perspective. This should only contain changes which the user would actually care about - it should not be changed whenever there are refactors, tests being added, changes to the developer workflow, etc.
10. Do a final pass of all of the changes, fixing any bugs and making sure that the changes are stylistically consistent. The Makefile can guide you as to how to compile the program, should you want to do any debugging / testing.

Each agent will do work on their own individual branches, which will then be merged into the feature branch that the orchestrator agent manages.
The orchestrator agent can coordinate with the other agents in order to figure out how best to merge together certain features into the main branch. While the perspectives of the various agents are important for making sure you understand the consequence of certain changes, and how the changes between affect / interact with each other, the orchestrator ultimately makes the final calls on how things get merged together in the feature branch.

## Changelog versioning

Use these rules when updating `CHANGELOG.md` in step 9.

- Versions use the form `MAJOR.MINOR.PATCH`, following Semantic Versioning.
  - MAJOR: a change that breaks existing behavior, such as a changed command-line interface or output format.
  - MINOR: a new feature that does not break existing behavior.
  - PATCH: a bug fix that does not break existing behavior.
- Choose the new version from the most significant change in the release. For example, a release with a new feature and a bug fix is a MINOR release.
- While the version is `0.x.y`, the project is pre-release, so a breaking change may be released as a MINOR version.
- The date is today's date in `YYYY-MM-DD` format.
- To release:
  1. Rename `## [Unreleased]` to `## [X.Y.Z] - YYYY-MM-DD`.
  2. Add a new empty `## [Unreleased]` section above it.
  3. Tag the release commit in git as `vX.Y.Z`.
- Until a release is made, all entries stay under `## [Unreleased]`.
- C has no `__version__` equivalent, so do not store the version in the source code unless the program needs a `--version` flag.

