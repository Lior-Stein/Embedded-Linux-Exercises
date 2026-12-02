#include <gpiod.h>
#include <stdio.h>
#include <unistd.h>

int main(void)
{
    struct gpiod_chip *chip = gpiod_chip_open("/dev/gpiochip0");
    if (chip == NULL) {
        perror("open gpiochip0");
        return 1;
    }

    struct gpiod_line *led = gpiod_chip_get_line(chip, 26);
    if (led == NULL) {
        perror("get GPIO 26");
        gpiod_chip_close(chip);
        return 1;
    }

    if (gpiod_line_request_output(led, "led", 1) == -1) {
        perror("configure GPIO 26 as output");
        gpiod_chip_close(chip);
        return 1;
    }

    sleep(2);

    int result = gpiod_line_set_value(led, 0);
    if (result == -1)
        perror("turn LED off");

    gpiod_line_release(led);
    gpiod_chip_close(chip);
    return result == 0 ? 0 : 1;
}