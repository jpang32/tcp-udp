/*
 * Fake NVML: one GPU that behaves roughly like a Tesla T4 (70 W limit) and
 * alternates between idle and busy, so the readings visibly move.
 */
#include <stddef.h>
#include <stdlib.h>
#include <time.h>

#include "nvml.h"

#define LIMIT_MW 70000
#define IDLE_MW 27000
#define BUSY_MW 64000
#define NOISE_MW 1500
#define PHASE_SAMPLES 10 /* readings spent in each of idle and busy */

struct nvmlDevice_st {
    int power_mw;
    unsigned int samples;
};

static struct nvmlDevice_st gpu;
static unsigned int init_count;

nvmlReturn_t nvmlInit_v2(void)
{
    if (init_count++ == 0) {
        gpu.power_mw = IDLE_MW;
        gpu.samples = 0;
        srand((unsigned int)time(NULL));
    }
    return NVML_SUCCESS;
}

nvmlReturn_t nvmlShutdown(void)
{
    if (init_count == 0) {
        return NVML_ERROR_UNINITIALIZED;
    }
    init_count--;
    return NVML_SUCCESS;
}

const char *nvmlErrorString(nvmlReturn_t result)
{
    switch (result) {
    case NVML_SUCCESS:
        return "Success";
    case NVML_ERROR_UNINITIALIZED:
        return "Uninitialized";
    case NVML_ERROR_INVALID_ARGUMENT:
        return "Invalid Argument";
    case NVML_ERROR_NOT_SUPPORTED:
        return "Not Supported";
    default:
        return "Unknown Error";
    }
}

nvmlReturn_t nvmlDeviceGetHandleByIndex_v2(unsigned int index,
                                           nvmlDevice_t *device)
{
    if (init_count == 0) {
        return NVML_ERROR_UNINITIALIZED;
    }
    if (index != 0 || device == NULL) {
        return NVML_ERROR_INVALID_ARGUMENT;
    }
    *device = &gpu;
    return NVML_SUCCESS;
}

nvmlReturn_t nvmlDeviceGetPowerUsage(nvmlDevice_t device, unsigned int *power)
{
    int target;
    int noise;

    if (init_count == 0) {
        return NVML_ERROR_UNINITIALIZED;
    }
    if (device != &gpu || power == NULL) {
        return NVML_ERROR_INVALID_ARGUMENT;
    }

    /* Move part of the way to the current phase's level, plus some jitter. */
    target = (device->samples++ / PHASE_SAMPLES) % 2 ? BUSY_MW : IDLE_MW;
    noise = rand() % (2 * NOISE_MW + 1) - NOISE_MW;
    device->power_mw += (target - device->power_mw) / 3 + noise;
    if (device->power_mw > LIMIT_MW) {
        device->power_mw = LIMIT_MW;
    }

    *power = (unsigned int)device->power_mw;
    return NVML_SUCCESS;
}

nvmlReturn_t nvmlDeviceGetEnforcedPowerLimit(nvmlDevice_t device,
                                             unsigned int *limit)
{
    if (init_count == 0) {
        return NVML_ERROR_UNINITIALIZED;
    }
    if (device != &gpu || limit == NULL) {
        return NVML_ERROR_INVALID_ARGUMENT;
    }
    *limit = LIMIT_MW;
    return NVML_SUCCESS;
}
