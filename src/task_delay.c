#include <stdio.h>
#include <pico/stdlib.h>
#include <FreeRTOS.h>
#include <task.h>

#include "config.h"

void main_task(__unused void *params)
{
    int toggle = 0;
    while (1) {
        toggle = !toggle;
        gpio_put(OUT_PIN, toggle);
        for (int x = 0; x < 10; x++)
        {
            __asm volatile("nop");
        }
        vTaskDelay(pdMS_TO_TICKS(DELAY_MS));
    }
}

void dummy_task(__unused void *params) {
    while(1) {
        vTaskDelay(1);      //commenting this out would've resulted in the expected timeshift
    }
}

int main(void)
{
    stdio_init_all();
    gpio_init(OUT_PIN);
    gpio_set_dir(OUT_PIN, GPIO_OUT);
    const char *rtos_name = "FreeRTOS";
    TaskHandle_t task, secondTask, thirdTask;
    xTaskCreate(main_task, "MainThread",
                configMINIMAL_STACK_SIZE, NULL, tskIDLE_PRIORITY + 1UL, &task);

    xTaskCreate(dummy_task, "SecondThread",
                configMINIMAL_STACK_SIZE, NULL, tskIDLE_PRIORITY + 1UL, &secondTask);

    xTaskCreate(dummy_task, "ThirdThread",
                configMINIMAL_STACK_SIZE, NULL, tskIDLE_PRIORITY + 1UL, &thirdTask);

    vTaskStartScheduler();
    return 0;
}
