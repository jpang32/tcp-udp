/*
 * Stand-in for NVIDIA's nvml.h, for machines without an NVIDIA GPU.
 *
 * It declares only what monitor.c uses. Names, signatures and values match the
 * real header, so monitor.c compiles unchanged against either one.
 */
#ifndef MOCK_NVML_H
#define MOCK_NVML_H

/* Not in the real header: marks output from this build as made-up data. */
#define NVML_SOURCE "sim"

typedef struct nvmlDevice_st *nvmlDevice_t;

/* The subset of the real return codes that the mock can produce or name. */
typedef enum nvmlReturn_enum {
    NVML_SUCCESS = 0,
    NVML_ERROR_UNINITIALIZED = 1,
    NVML_ERROR_INVALID_ARGUMENT = 2,
    NVML_ERROR_NOT_SUPPORTED = 3,
    NVML_ERROR_UNKNOWN = 999
} nvmlReturn_t;

nvmlReturn_t nvmlInit_v2(void);
nvmlReturn_t nvmlShutdown(void);
const char *nvmlErrorString(nvmlReturn_t result);
nvmlReturn_t nvmlDeviceGetHandleByIndex_v2(unsigned int index,
                                           nvmlDevice_t *device);
nvmlReturn_t nvmlDeviceGetPowerUsage(nvmlDevice_t device, unsigned int *power);
nvmlReturn_t nvmlDeviceGetEnforcedPowerLimit(nvmlDevice_t device,
                                             unsigned int *limit);

#endif
