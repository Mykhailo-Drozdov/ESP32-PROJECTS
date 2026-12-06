#include <stdio.h>
#include "driver/gpio.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

#define bulb GPIO_NUM_2
int a;

void app_main(void){
     gpio_reset_pin(bulb);
     gpio_set_direction( bulb , GPIO_MODE_OUTPUT);
     printf("Choose 1 or 0:");
     while(1){
     do {
          gpio_set_level( bulb , 1);
          vTaskDelay(pdMS_TO_TICKS(20));
          gpio_set_level(bulb, 0);
          vTaskDelay(pdMS_TO_TICKS(20));
        a = getchar();
        vTaskDelay(pdMS_TO_TICKS(200));
     }
     while ((a != '0') && (a != '1'));
         gpio_set_level( bulb, a - '0');
         printf("\nChoose 1 or 0:");
         vTaskDelay(pdMS_TO_TICKS(5000));
     }
}