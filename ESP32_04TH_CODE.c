#include <stdio.h>
#include "driver/gpio.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

#define LED GPIO_NUM_2
#define boot GPIO_NUM_0

int a = 1; 
int b = 0;

void app_main (void){
     gpio_reset_pin(LED);
     gpio_reset_pin(boot);
     gpio_set_direction(LED , GPIO_MODE_OUTPUT);
     gpio_set_direction(boot , GPIO_MODE_INPUT);

     while(1){
        a = gpio_get_level(boot);
        vTaskDelay(pdMS_TO_TICKS(30));
          if (a == 0){
            vTaskDelay(pdMS_TO_TICKS(30));
            if (gpio_get_level(boot) == 0){
               b++;
               while(gpio_get_level(boot) == 0){
                    vTaskDelay(pdMS_TO_TICKS(10));
               }
             }

          }
          if ( b%2 == 1 ){
             gpio_set_level(LED , 1);
          }
          else if (b%2 == 0){
               gpio_set_level(LED , 0);
          }
          
     }
}
