CC ?= cc
CFLAGS ?= -std=c11 -Wall -Wextra -O2

# Extra flags for the live build, for when nvml.h is not on the default path,
# e.g. make live NVML_CFLAGS=-I/usr/local/cuda/include
NVML_CFLAGS ?=
NVML_LDFLAGS ?=

BIN := build/monitor

# Both builds write $(BIN), so they are phony: each one always recompiles.
.PHONY: all live clean

# Demo: the mock NVML, made-up data, no GPU needed.
all:
	@mkdir -p build
	$(CC) $(CFLAGS) -Imock monitor.c mock/nvml.c -o $(BIN)

# Real GPU: the system nvml.h and libnvidia-ml.

live:
	@mkdir -p build
	$(CC) $(CFLAGS) $(NVML_CFLAGS) monitor.c -o $(BIN) $(NVML_LDFLAGS) -lnvidia-ml

clean:
	rm -rf build
