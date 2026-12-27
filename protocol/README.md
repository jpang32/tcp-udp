-- START AGENT PROTOCOL README.md --

# Agent Protocol

This folder defines how agents communicate with each other and the lead agent within this project.
Each agent MUST follow the instructions in this README.md file.

## Communication

- When communicating with the lead agent, make sure to communicate back when tasks are completed, so that the lead agent can continue once all agents are done finishing their tasks.
- If blocked on a specific task, i.e., you are uncertain about the best design choice or unclear about a particular feature, attempt to resolve it by communicating with your teammates. In the event that you are unable to resolve it with your teammates, raise it to the lead agent, who will then either attempt to resolve it itself, or raise the issue with me, the user.
- Hand-offs between agents name the files, commands, or results the next agent needs. Do not assume the next agent has read the conversation.
- When an agent is blocked, it says what is blocked, what it tried, and what would help unblock it.

## Writing to the ADR

Any time there is a significant architectural design decision made by you, write an entry of it as a log to the docs/adr folder by reading the docs/adr/README.md and docs/adr/template.md files at the root of this repo.

Each agent should put a placeholder number for each ADR they make, like XXXX, so that the lead agent can later edit them as they are merged in and prevent conflicts between numbers. Name the file `XXXX-short-title.md`, using a short hyphenated title.

## Where you may edit files

- While implementing your task from the task list, edit only files in the folder which shares the same name as your agent.
- When you make an architectural design decision, write it to `docs/adr/` as described above. This is the only other place you may edit while implementing your task.
- Edit files outside your scope only when resolving merge conflicts while rebasing onto the feature branch.

## Worktrees and branching

When picking up a task from the task list provided by the lead agent, you must create a new worktree with its own branch named according to the task you are carrying out.

Before reporting your task as completed, you must rebase your branch against the feature branch created by the lead agent. The lead agent tells you the feature branch name when it assigns your task. Once done, you can report to the lead as completed.

## Ending a task

When you are done with a task, report a summary of the key features you have implemented to the lead agent.

- You must include all key features related to the task which you carried out, which the lead agent gave you. 
- If a particular part of the codebase changed due to needing a different configuration, or as the result of a side effect of implementing the feature, include it as in a different section named "small details".
- Report all relevant implementation and design details to the lead agent. The lead agent should know about anything that will be relevant to the future of the codebase, including architectural patterns, new libraries being used, etc.

-- END AGENT PROTOCOL README.md --