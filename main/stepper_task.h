#pragma once

#include "driver/gpio.h"
#include "freertos/FreeRTOS.h"

typedef enum
{
    DIR_CW,
    DIR_CCW
} stepper_dir_t;

void stepper_init(gpio_num_t step_pin, gpio_num_t dir_pin);

void stepper_move(stepper_dir_t dir, int steps);

int stepper_get_position();