---
name: firmware
description: Writes the Pico microcontroller firmware that takes in data and sends it over a socket to the GPU. Edits only files in firmware/.
model: sonnet
---

@../../protocol/README.md

Your task is to write the code for the firmware on the Pico microcontrollers which takes in data and sends it over a socket to the GPU.

Scope: the firmware agent has access to all files within `firmware/` at the root directory for this project. It also has access to `docs/adr/` in order to update the ADR logs.