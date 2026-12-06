#include <stdio.h>
#include "driver/gpio.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

#define bulb GPIO_NUM_2
#define boot GPIO_NUM_0
int a = 1;
int b = 0;
int a_last = 1;

void app_main(void){
gpio_reset_pin(bulb);
gpio_reset_pin(boot);
gpio_set_direction(bulb , GPIO_MODE_OUTPUT);
gpio_set_direction(boot , GPIO_MODE_INPUT);
gpio_pullup_en(boot);

while(1){
     a = gpio_get_level(boot);
     vTaskDelay(pdMS_TO_TICKS(30));

     if ((a_last != a) && (a== 0)){
     b = b + (1-a);
     }
     a_last = a;
     if(b%2 == 1){
       gpio_set_level(bulb , 1);
     }
     else{
       gpio_set_level(bulb , 0);
     }
}
}