#include <stdio.h>
#include "driver/gpio.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "freertos/queue.h"
#include "driver/gpio.h"
#include "esp_timer.h"

#define LED_RED GPIO_NUM_4
#define LED_GREEN GPIO_NUM_5
#define LED_BLUE GPIO_NUM_22
#define boot GPIO_NUM_0


static QueueHandle_t ukazatel = NULL;

static void IRAM_ATTR obrabotka_ukazatel (void* arg){
      uint32_t pin_number  = (uint32_t) arg;

      xQueueSendFromISR(ukazatel , &pin_number , NULL);
//Указатель на очередь , Указатель на элемент , Указатель на переменную типа BaseType_t
//Куда кидать , Что кидать , Нужно ли срочно переключать контекст
}

static void poluchatel (void* arg){
     uint32_t pin_number;
     int a = 0;
     int64_t last_click_time = 0;


     for(;;){


      if(xQueueReceive(ukazatel , &pin_number , portMAX_DELAY)){

      int64_t current_click_time = esp_timer_get_time() / 1000; //перевожу в милисекунди 

      if (current_click_time - last_click_time < 120){
         continue; //если разнца между 2мя зарегестрированими кликами меньше 150мс то тогда пригни в начало так как это скорее всего дребезг контактов
      }
      last_click_time = current_click_time; //обновляю время после нажатия 

      if(a%3 == 0){
      gpio_set_level(LED_GREEN , 0);
      gpio_set_level(LED_BLUE , 0);
      gpio_set_level(LED_RED, 1);
     }
     if (a%3 == 1){
      gpio_set_level(LED_BLUE , 0);
      gpio_set_level(LED_RED , 0);
      gpio_set_level(LED_GREEN , 1);
     }
     if(a%3 == 2){
      gpio_set_level(LED_RED , 0);
      gpio_set_level(LED_GREEN , 0);
      gpio_set_level(LED_BLUE , 1);
     }
     a++;
      }
     }


}


void app_main(void){

gpio_reset_pin(boot);
gpio_reset_pin(LED_RED);
gpio_reset_pin(LED_GREEN);
gpio_reset_pin(LED_BLUE);

gpio_set_direction(boot , GPIO_MODE_INPUT);
gpio_set_direction(LED_RED , GPIO_MODE_OUTPUT);
gpio_set_direction(LED_GREEN , GPIO_MODE_OUTPUT);
gpio_set_direction(LED_BLUE , GPIO_MODE_OUTPUT);



gpio_config_t podtyagivanie = {
.intr_type = GPIO_INTR_NEGEDGE,
.mode = GPIO_MODE_INPUT,
.pin_bit_mask = (1ULL << boot),
.pull_up_en = 1,
.pull_down_en = 0,
};
gpio_config(&podtyagivanie);

ukazatel = xQueueCreate(10 , sizeof(uint32_t));
gpio_install_isr_service(0);
gpio_isr_handler_add( boot , obrabotka_ukazatel , (void*) boot);

xTaskCreate(poluchatel , "poluchatel_task" , 2048 , NULL , 10 ,NULL);
}