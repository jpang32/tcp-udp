# Monitor

Reads the power draw of GPU 0 with NVML once a second and prints it.

## Output

One line per second on stdout, flushed immediately, until the process is killed
or its output closes:

```
source=sim power_mw=42500 limit_mw=70000
```

- `source` is `sim` for the mock build and `live` for the real one.
- `power_mw` is the power draw and `limit_mw` the enforced power limit, both
  unsigned integers in milliwatts.
- Errors go to stderr, and the exit status is nonzero.

## Demo (no GPU)

```
cd monitor
make
./build/monitor
```

This links `monitor.c` with the mock in `mock/`, which imitates a Tesla T4 with
a 70 W limit switching between idle and busy every 10 seconds. Stop it with
Ctrl-C.

## Real GPU

On a Linux machine with an NVIDIA GPU, the NVIDIA driver (which provides
`libnvidia-ml.so`) and `nvml.h` (from the CUDA toolkit or your distribution's
NVML development package):

```
cd monitor
make live
./build/monitor
```

If `nvml.h` is not on the default include path, pass it:
`make live NVML_CFLAGS=-I/usr/local/cuda/include`.

Both builds write `build/monitor`, so the last one built is what runs.

### From another machine

NVML only reads the GPU of the machine it runs on, so the monitor runs on the
EC2 instance and SSH carries its output back.

On the instance, once: copy the repo to `~/tcp-udp` and run `make live` in
`monitor/`. On your machine you need the AWS CLI with credentials that allow
`ec2:DescribeInstances`, and SSH access to the instance (set up the key in
`~/.ssh/config` or an SSH agent, and connect by hand once to accept the host
key). Then:

```
./monitor/remote.sh <instance-id> <region>
```

See the top of `remote.sh` for the environment variables it reads. It looks up
the instance's public address and never creates, starts, stops or changes
anything.

## How a reading reaches the GPU

```
monitor.c                     this program
   |  C function calls
libnvidia-ml.so               NVML, a user-space library shipped with the driver
   |  requests to /dev/nvidiactl and /dev/nvidia0 (ioctl)
NVIDIA kernel driver          runs in the Linux kernel, owns the hardware
   |  PCIe
GPU                           on-board sensors and power management
```

1. `nvmlInit_v2` loads the library's state and connects to the driver.
2. `nvmlDeviceGetHandleByIndex_v2(0, ...)` returns a handle for the first GPU.
3. `nvmlDeviceGetEnforcedPowerLimit` and `nvmlDeviceGetPowerUsage` ask the
   driver for values about that GPU. Each returns a status code, which
   `nvmlErrorString` turns into text.
4. `nvmlShutdown` releases the connection.

The interface between the library and the driver is internal to NVIDIA. Programs
are meant to use the NVML functions and not talk to the devices themselves.

The program does not run any code on the GPU and does not need CUDA to be in
use. In the mock build, everything below `monitor.c` is replaced by
`mock/nvml.c`.

On GPUs before Ampere, such as the T4, the power reading is instantaneous. Newer
GPUs (except GA100) report an average over one second.

## Not tested

- The live build has never been compiled or linked against a real
  `libnvidia-ml`, or run on an NVIDIA GPU.
- `remote.sh` has never run against AWS or a real instance.
- The mock's numbers are invented and are not measurements of a T4.
