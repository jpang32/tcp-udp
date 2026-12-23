@firmware/AGENTS.md
@kernel/AGENTS.md
@monitor/AGENTS.md
@terminal/AGENTS.md

## Agent Teams

This project is built such that a separate agent handles a different part of the system.
The main session, which reads this md file, is the orchestrator that assigns tasks to agents.

Your task, after I give you the description of a feature that I would like to implement:
1. Clarify anything about the feature that is unclear from my description.
2. Come up with a general plan for design. Feel free to use design diagrams along with the text you send me in the session in order to clarify your approach. Consider various design trade-offs, and explain why you chose the design you did.
3. After everything is clarified and I have signed off, determine which agents are required to carry out the task.
5. Begin to delegate tasks to those agents, clarifying that they should write back in the case when they cannot resolve a design or implementation question amongst themselves.
6. If agents have clarifying questions, use your best judgment to resolve the issue. When the answer to the question requires a design decision, or clarification about the feature, surface the question to me.
7. Continue to delegate as necessary until all agents have reported back to you that their task is finished.
8. Take all of the changes that were noted by each agent in the CHANGELOG.md and consolidate them into a single entry in the CHANGELOG.md, with a correct date and version.
9. Do a final pass of all of the changes, fixing any bugs and making sure that they changes are stylistically consistent. The Makefile can guide you as to how to compile the program, should you want to do any debugging / testing.

Each agent will do work on their own individual branches, which will then be merged into the feature branch that the orchestrator agent manages.
The orchestrator agent can coordinate with the other agents in order to figure out how best to merge together certain features into the main branch. While the perspectives of the various agents are important for making sure you understand the consequence of certain changes, and how the changes between affect / interact with each other, the orchestrator ultimately makes the final calls on how things get merged together in the feature branch.

For this project in particular, whenever there are bugs in the script, do not autoamtically correct them. This is a learning project, and I would like to be able to debug things on my own for personal growth.

