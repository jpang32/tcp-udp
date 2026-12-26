# Changelog

All notable changes to this project are documented in this file.

The format follows Keep a Changelog, and this project uses Semantic Versioning.

## [0.1.0] - 2026-12-24

### Added
- C client that connects to the local hostname on port 8000 and sends each stdin line with a three-digit length prefix (`src/client/c/client.c`).
- Length-prefixed receive loop and `double_array_size()` in the C server (`src/server/c/server_handler.c`).
- `main()` with protocol and port argument parsing (`src/server/c/main.c`).

### Fixed
- `run_server()` returns its exit code instead of always returning 0.
- The too-many-arguments message is printed with `printf` instead of `fprintf`.
