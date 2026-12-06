#include <stdio.h>
#include "driver/gpio.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

#define LED_GREEN GPIO_NUM_4
#define LED_RED GPIO_NUM_5
#define boot GPIO_NUM_0

int a = 1;
int b = 0;

void app_main(void){
     gpio_reset_pin(LED_GREEN);
     gpio_reset_pin(LED_RED);
     gpio_reset_pin(boot);
     gpio_set_direction(boot , GPIO_MODE_INPUT);
     gpio_set_direction(LED_RED , GPIO_MODE_OUTPUT);
     gpio_set_direction(LED_GREEN , GPIO_MODE_OUTPUT);

     while(1){
          a = gpio_get_level(boot);
          if (a == 0){
              vTaskDelay(pdMS_TO_TICKS(20));
              if (gpio_get_level(boot) == 0) {
                  b++;
                  while(gpio_get_level(boot) == 0){
                    vTaskDelay(pdMS_TO_TICKS(10));
                  }
              }
          }
          if (b%2 == 1){
              gpio_set_level(LED_RED , 0); //turn off red 
              gpio_set_level(LED_GREEN , 1); //turn on green
          }
          else {
              gpio_set_level(LED_GREEN , 0);//turn off green
              gpio_set_level(LED_RED , 1);//turn on red
          }
             
     }
}