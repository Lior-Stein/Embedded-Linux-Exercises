# CPU Isolation on Raspberry Pi 5

This exercise demonstrates the difference between isolating a CPU core and setting a process's CPU affinity.

- Added `isolcpus=3` to `cmdline.txt` and rebooted the Raspberry Pi. `/sys/devices/system/cpu/isolated` reported `3`.
- Cross-compiled `cpu_affinity.c` with the Buildroot ARM64 toolchain and ran it on the Pi. The program uses `sched_setaffinity()` to pin itself to CPU 3 and stays alive by calling `sleep(1)` in a loop.
- Verified that `/proc/<PID>/status` reported `Cpus_allowed_list: 3`, confirming that the process could run only on CPU 3.