#include "stepper_task.h"
#include "freertos/task.h"
#include "freertos/queue.h"
#include "esp_rom_sys.h"

#define STEP_PULSE_US 2
#define STEP_DELAY_US 2000

static gpio_num_t step_pin;
static gpio_num_t dir_pin;

static int position = 0;

typedef struct
{
    stepper_dir_t dir;
    int steps;
} step_command_t;

static QueueHandle_t step_queue;

static void stepper_task(void *arg)
{
    step_command_t cmd;

    while(1)
    {
        if(xQueueReceive(step_queue,&cmd,portMAX_DELAY))
        {
            gpio_set_level(dir_pin, cmd.dir);

            for(int i=0;i<cmd.steps;i++)
            {
                gpio_set_level(step_pin,1);
                esp_rom_delay_us(STEP_PULSE_US);
                gpio_set_level(step_pin,0);

                esp_rom_delay_us(STEP_DELAY_US);

                if(cmd.dir==DIR_CW)
                    position++;
                else
                    position--;
            }
        }
    }
}

void stepper_init(gpio_num_t s_pin, gpio_num_t d_pin)
{
    step_pin=s_pin;
    dir_pin=d_pin;

    gpio_set_direction(step_pin,GPIO_MODE_OUTPUT);
    gpio_set_direction(dir_pin,GPIO_MODE_OUTPUT);

    step_queue = xQueueCreate(10,sizeof(step_command_t));

    xTaskCreate(stepper_task,"stepper_task",2048,NULL,5,NULL);
}

void stepper_move(stepper_dir_t dir,int steps)
{
    step_command_t cmd;

    cmd.dir = dir;
    cmd.steps = steps;

    xQueueSend(step_queue,&cmd,portMAX_DELAY);
}

int stepper_get_position()
{
    return position;
}