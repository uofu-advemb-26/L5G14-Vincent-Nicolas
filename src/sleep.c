#include <stdio.h>
#include <pico/stdlib.h>

#include "config.h"

int main(void)
{
    int toggle = 0;
    stdio_init_all();
    gpio_init(OUT_PIN);
    gpio_set_dir(OUT_PIN, GPIO_OUT);
    gpio_put(OUT_PIN, toggle);

    while (true) {
        toggle = !toggle;
        gpio_put(OUT_PIN, toggle);
        for (int x = 0; x < 10; x++)
        {
            __asm volatile("nop");
        }
        sleep_ms(DELAY_MS);
    }
}
