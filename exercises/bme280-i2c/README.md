# BME280 I2C Exercise

This exercise demonstrates how to communicate with a BME280 sensor over I2C on a Raspberry Pi 5 running Buildroot.

- **Setup:** The sensor connects through SDA and SCL. I2C is enabled in the boot configuration, and the required kernel modules are configured through the Buildroot overlay.
- **Chip ID:** `i2cdetect` locates the sensor at address `0x76`. `bme280_id.c` uses `libi2c` to read register `0xD0` and print the chip ID.
- **Temperature:** `bme280_temp.c` triggers a single measurement, reads the raw value and calibration coefficients, and applies the datasheet formula to calculate the temperature in Celsius.

Both programs were cross-compiled in the Linux VM and tested on the Pi. The chip ID was `0x60`, and the recorded temperature was `20.84 °C`.