/*
 * Prints the power draw of GPU 0 once a second, using NVML.
 *
 * This file is the same in both builds. The Makefile decides which nvml.h and
 * which implementation it gets: the mock in mock/, or NVIDIA's real library.
 */
#define _POSIX_C_SOURCE 200809L

#include <errno.h>
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#include <nvml.h>

/* Only the mock header defines NVML_SOURCE, so the label follows the header. */
#ifndef NVML_SOURCE
#define NVML_SOURCE "live"
#endif

/* Every NVML call returns a status code. Report anything but success. */
static int check(const char *call, nvmlReturn_t result)
{
    if (result == NVML_SUCCESS) {
        return 1;
    }
    fprintf(stderr, "monitor: %s: %s\n", call, nvmlErrorString(result));
    return 0;
}

/* Prints samples until the output closes (returns 1) or a call fails (0). */
static int sample_power(void)
{
    nvmlDevice_t device;
    unsigned int limit_mw;
    unsigned int power_mw;

    /* Get an opaque handle for the first GPU. The other calls take it. */
    if (!check("nvmlDeviceGetHandleByIndex_v2",
               nvmlDeviceGetHandleByIndex_v2(0, &device))) {
        return 0;
    }

    for (;;) {
        /* The power cap the driver is enforcing now, in milliwatts. */
        if (!check("nvmlDeviceGetEnforcedPowerLimit",
                   nvmlDeviceGetEnforcedPowerLimit(device, &limit_mw))) {
            return 0;
        }
        /* The current power draw of the board, in milliwatts. */
        if (!check("nvmlDeviceGetPowerUsage",
                   nvmlDeviceGetPowerUsage(device, &power_mw))) {
            return 0;
        }

        /* Flush each line so a reader on a pipe or SSH gets it at once. */
        if (printf("source=%s power_mw=%u limit_mw=%u\n",
                   NVML_SOURCE, power_mw, limit_mw) < 0 ||
            fflush(stdout) == EOF) {
            if (errno == EPIPE) {
                return 1; /* The reader went away: a normal way to stop. */
            }
            fprintf(stderr, "monitor: stdout: %s\n", strerror(errno));
            return 0;
        }
        sleep(1);
    }
}

int main(void)
{
    int ok;

    /* Get an EPIPE error instead of being killed, so NVML is shut down. */
    signal(SIGPIPE, SIG_IGN);

    /* Load NVML and connect to the driver. Required before any other call. */
    if (!check("nvmlInit_v2", nvmlInit_v2())) {
        return EXIT_FAILURE;
    }

    ok = sample_power();

    /* Release what nvmlInit_v2 set up. */
    if (!check("nvmlShutdown", nvmlShutdown())) {
        ok = 0;
    }
    return ok ? EXIT_SUCCESS : EXIT_FAILURE;
}
