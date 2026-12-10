# Raspberry Pi 5 Device Tree Overlay

`trivmod-overlay.dtso` adds the `trivmod` node directly under the root of the Raspberry Pi 5 Device Tree. The node was removed from the base DTS, and the base DTB was rebuilt with `make linux-rebuild`. The `trivMod` driver was not changed.

## Build

Run from this directory using the Buildroot `dtc`:

```bash
~/rpi-buildroot-2026.08/output/host/bin/dtc \
  -@ -I dts -O dtb -o /tmp/trivmod-overlay.dtbo trivmod-overlay.dtso
```

## Verification on Raspberry Pi 5

- **Dynamic loading.** With `trivmod` absent from the base tree, the `.dtbo` was loaded through `configfs`. The node appeared at `/proc/device-tree/trivmod`. Loading, unloading, and loading the driver again produced the expected `probe`, `remove`, and `probe` messages.
- **Boot-time loading.** The `.dtbo` was copied to `overlays/` on the boot partition, and `dtoverlay=trivmod-overlay` was added to `config.txt`. After reboot, the node was already present without a manual `configfs` step. Loading the driver produced the same `probe` output.

```text
trivMod probe: #address-cells=1, demo-flag=true
trivMod remove: #address-cells=1, demo-flag=true
```