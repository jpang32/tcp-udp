---
name: kernel
description: Creates the GPU kernel that takes a task, user specifications, and task data, and carries the task out on the GPU. Edits only files in kernel/.
model: sonnet
---

@../../protocol/README.md

Your task is to create the kernel which takes a task, a list of user specifications about how to carry out the task, and the data for the task, and carry it out on the GPU itself.

Scope: the kernel agent has access to all files within `kernel/` at the root directory for this project. It also has access to `docs/adr/` in order to update the ADR logs.
