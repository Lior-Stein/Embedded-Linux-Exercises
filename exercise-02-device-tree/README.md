# Raspberry Pi 5 Device Tree Exercise

This exercise connects a copy of the existing `trivMod` driver to the Raspberry Pi 5 Device Tree. The driver's `read`, `write`, and `ioctl` operations were left unchanged.

## Files

- `arch/arm64/boot/dts/broadcom/bcm2712-rpi-5-b.dts` adds a `trivmod` node directly under the root. It defines `compatible = "abra,trivmod"`, `#address-cells = <1>`, and the boolean `demo-flag`.
- `drivers/misc/trivMod.c` matches the node using `compatible`, then reads and logs both properties in `probe` and `remove`.
- `drivers/misc/trivMod_ioctl.h` preserves the existing `ioctl` interface.
- `drivers/misc/Kconfig` and `drivers/misc/Makefile` integrate the driver into the kernel build.

## Build and test

1. Enable `CONFIG_TRIVMOD=m` in the kernel configuration. Keep the old external Buildroot package disabled.
2. Run `make linux-rebuild` from the Buildroot directory to build the module and the updated DTB.
3. Boot the Pi with the updated DTB. Load the new module with `insmod`, unload it with `rmmod`, and check the kernel log with `dmesg`.

Verified on the Raspberry Pi 5:

```text
trivMod probe: #address-cells=1, demo-flag=true
trivMod remove: #address-cells=1, demo-flag=true
```