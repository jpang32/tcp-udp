## Agent Teams

This project is built such that a separate agent handles a different part of the system.
The main session, which reads this md file, is the orchestrator that assigns tasks to agents.

Each agent will do work on their own individual branches, which will then be merged into the feature branch that the orchestrator agent manages.
The orchestrator agent can coordinate with the other agents in order to figure out how best to merge together certain features into the main branch. While the perspectives of the various agents are important for making sure you understand the consequence of certain changes, and how the changes between affect / interact with each other, the orchestrator ultimately makes the final calls on how things get merged together in the feature branch.

The agent orchestrator is also in charge of the validation part of C scripts, specifically making sure that best practices are followed.

For this project in particular, whenever there are bugs in the script, do not autoamtically correct them. This is a learning project, and I would like to be able to debug things on my own for personal growth.

