#include <fcntl.h>
#include <i2c/smbus.h>
#include <linux/i2c-dev.h>
#include <stdio.h>
#include <sys/ioctl.h>
#include <unistd.h>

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

    int id = i2c_smbus_read_byte_data(fd, 0xD0);
    if (id < 0) {
        perror("read chip ID");
        close(fd);
        return 1;
    }

    printf("Chip ID: 0x%02X\n", (unsigned int)id);
    close(fd);
    return 0;
}