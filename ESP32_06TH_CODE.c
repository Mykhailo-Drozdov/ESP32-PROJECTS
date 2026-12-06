#include <stdio.h>
#include "driver/gpio.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

#define LED_RED GPIO_NUM_4
#define LED_GREEN GPIO_NUM_5
#define LED_BLUE GPIO_NUM_22
#define boot GPIO_NUM_0

int a = 1;
int b = 0;

void app_main(void){
     gpio_reset_pin(LED_RED);
     gpio_reset_pin(LED_GREEN);
     gpio_reset_pin(LED_BLUE);
     gpio_reset_pin(boot);
     gpio_set_direction(boot , GPIO_MODE_INPUT);
     gpio_set_direction(LED_RED , GPIO_MODE_OUTPUT);
     gpio_set_direction(LED_GREEN , GPIO_MODE_OUTPUT);
     gpio_set_direction(LED_BLUE , GPIO_MODE_OUTPUT);
     
     for( int i = 0 ; i < 20 ; i++ ){
     gpio_set_level(LED_RED ,1);
     vTaskDelay(pdMS_TO_TICKS(130));
     gpio_set_level(LED_RED , 0);

     gpio_set_level(LED_GREEN , 1);
     vTaskDelay(pdMS_TO_TICKS(130));
     gpio_set_level(LED_GREEN , 0);

     gpio_set_level(LED_BLUE , 1);
     vTaskDelay(pdMS_TO_TICKS(130));
     gpio_set_level(LED_BLUE , 0);
     }


     while(1){

          a = gpio_get_level(boot);

          if (b == 0){
             gpio_set_level(LED_RED , 1);
             gpio_set_level(LED_GREEN , 1);
             gpio_set_level(LED_BLUE , 1);
          }

          if (a == 0){
              vTaskDelay(pdMS_TO_TICKS(20));
              if( gpio_get_level(boot) == 0){
                 b++;
                 
                 while(gpio_get_level(boot) == 0){
                    vTaskDelay(pdMS_TO_TICKS(20));
                 }
              }
          }
          if (b%3 == 1){
             gpio_set_level(LED_GREEN , 0);
             gpio_set_level(LED_BLUE , 0);
             gpio_set_level(LED_RED , 1);
          }
          if (b%3 == 2){
             gpio_set_level(LED_BLUE , 0);
             gpio_set_level(LED_RED , 0);
             gpio_set_level(LED_GREEN , 1);
          }
          if ((b%3 == 0) && (b != 0)){
             gpio_set_level(LED_RED , 0);
             gpio_set_level(LED_GREEN , 0);
             gpio_set_level(LED_BLUE , 1);
          }
     }
}
