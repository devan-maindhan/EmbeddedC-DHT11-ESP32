#include <stdio.h>
#include <stdint.h>
#include <stdbool.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "driver/gpio.h"
#include "dht11.h"
void app_main(void)
{
    printf("DHT11 Starting...\n");

    // Configure GPIO initially as input with pull-up
    gpio_set_direction(4, GPIO_MODE_INPUT);
    gpio_set_pull_mode(4, GPIO_PULLUP_ONLY);

    while (1)
    {
        printf("\nStarting DHT11 communication...\n");

        // Send start signal
        start();

        // Wait for DHT11 response
        dht11response();
        hntcalc();
        vTaskDelay(pdMS_TO_TICKS(2000));
    }
}