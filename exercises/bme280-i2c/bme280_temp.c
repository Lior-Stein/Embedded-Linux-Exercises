#include <fcntl.h>
#include <i2c/smbus.h>
#include <linux/i2c-dev.h>
#include <stdio.h>
#include <sys/ioctl.h>
#include <unistd.h>
#include <stdint.h>

int main(void)
{
    int fd = open("/dev/i2c-1", O_RDWR);
    if (fd < 0) {
        perror("open /dev/i2c-1");
        return 1;
    }

    if (ioctl(fd, I2C_SLAVE, 0x76) < 0) {
        perror("select BME280");
        close(fd);
        return 1;
    }

    if (i2c_smbus_write_byte_data(fd, 0xF4, 0x21) < 0) {
        perror("start temperature measurement");
        close(fd);
        return 1;
    }

    usleep(10000);

    unsigned char data[3];
    if (i2c_smbus_read_i2c_block_data(fd, 0xFA, 3, data) != 3) {
        fprintf(stderr, "Failed to read temperature data\n");
        close(fd);
        return 1;
    }

    int adc_T = (data[0] << 12) | (data[1] << 4) | (data[2] >> 4);
    unsigned char cal[6];
    if (i2c_smbus_read_i2c_block_data(fd, 0x88, 6, cal) != 6) {
        fprintf(stderr, "Failed to read temperature calibration\n");
        close(fd);
        return 1;
    }

    uint16_t dig_T1 = (uint16_t)(cal[0] | (cal[1] << 8));
    int16_t dig_T2 = (int16_t)(cal[2] | (cal[3] << 8));
    int16_t dig_T3 = (int16_t)(cal[4] | (cal[5] << 8));

    double var1 = (adc_T / 16384.0 - dig_T1 / 1024.0) * dig_T2;
    double diff = adc_T / 131072.0 - dig_T1 / 8192.0;
    double var2 = diff * diff * dig_T3;
    double temperature = (var1 + var2) / 5120.0;

    printf("Temperature: %.2f C\n", temperature);
    close(fd);
    return 0;
}