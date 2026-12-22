# Changelog

All notable changes to this project are documented in this file.

The format follows [Keep a Changelog](https://keepachangelog.com/en/1.1.0/),
and this project uses [Semantic Versioning](https://semver.org/spec/v2.0.0.html).

## [Unreleased]

### Added
- C client that connects to the local hostname on port 8000 and sends each stdin line with a three-digit length prefix (`src/client/c/client.c`).
- Integration test that builds the C server and client and checks messages shorter than, equal to, and longer than the receive buffer (`test/integration/test_client_server.py`).
- Pytest dev dependency group and `testpaths` configuration in `pyproject.toml`.
- `.venv/`, `.pytest_cache/` and `__pycache__/` entries in `.gitignore`.
- Length-prefixed receive loop and `double_array_size()` in the C server (`src/server/c/server_handler.c`).
- `main()` with protocol and port argument parsing (`src/server/c/main.c`).

### Changed
- Renamed the TCP server module to `server_handler.c` and `server_handler.h`.
- Renamed `TransferProto` to `ProtocolType`.
- Moved the Python client and server out of the project root into `src/client/python/` and `src/server/python/`.

### Fixed
- `run_server()` returns its exit code instead of always returning 0.
- The too-many-arguments message is printed with `printf` instead of `fprintf`.
