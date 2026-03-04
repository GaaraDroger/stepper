#include <stdio.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "stepper_task.h"

/*
    app_main() is the starting point of ESP-IDF programs
    similar to Arduino's setup() + loop()
*/

void app_main(void)
{
    // Initialize stepper motor pins
    // STEP -> GPIO5
    // DIR  -> GPIO4
    stepper_init(GPIO_NUM_5, GPIO_NUM_4);

    while (1)
    {
        printf("Move clockwise 1000 steps\n");

        // send command to motor task
        stepper_move(DIR_CW, 1000);

        vTaskDelay(pdMS_TO_TICKS(1000));

        printf("Move counter-clockwise 1000 steps\n");

        stepper_move(DIR_CCW, 1000);

        vTaskDelay(pdMS_TO_TICKS(1000));

        // read current motor position
        int pos = stepper_get_position();

        printf("Current Position: %d steps\n", pos);

        vTaskDelay(pdMS_TO_TICKS(1000));
    }
}