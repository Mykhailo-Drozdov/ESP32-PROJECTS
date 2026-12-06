#include <stdio.h>
#include "driver/gpio.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

#define bulb GPIO_NUM_2
#define boot GPIO_NUM_0
int a;

void app_main(void){
     gpio_reset_pin(bulb);
     gpio_reset_pin(boot);
     gpio_set_direction(bulb , GPIO_MODE_OUTPUT);
     gpio_set_direction(boot , GPIO_MODE_INPUT);
     
     while (1){
          a = gpio_get_level(boot);
          vTaskDelay(pdMS_TO_TICKS(10));
          gpio_set_level(bulb , 1-a);
          vTaskDelay(pdMS_TO_TICKS(100));
          
     }
}