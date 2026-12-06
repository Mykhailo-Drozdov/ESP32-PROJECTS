#include <stdio.h>
#include "driver/gpio.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "freertos/queue.h"
#include "driver/gpio.h"
#include "esp_timer.h"
#include "driver/ledc.h"

#define BUZZER_PIN GPIO_NUM_23

#define LED_RED GPIO_NUM_4
#define LED_GREEN GPIO_NUM_5
#define LED_BLUE GPIO_NUM_22

#define NOTE_C4  261   
#define NOTE_D4  294   
#define NOTE_E4  330   
#define NOTE_F4  349   
#define NOTE_G4  392   
#define NOTE_A4  440   
#define NOTE_B4  493   
#define NOTE_C5  523   
#define NOTE_D5  587   
#define NOTE_E5  659   // Добавили для правильной концовки
#define NOTE_F5  698   // Добавили для правильной концовки
#define NOTE_G5  784

void buzzer_config(void){

    ledc_timer_config_t timer_config = {
    .speed_mode = LEDC_LOW_SPEED_MODE,
    .timer_num = LEDC_TIMER_0,
    .duty_resolution = LEDC_TIMER_13_BIT,
    .freq_hz = 2000,
    .clk_cfg = LEDC_AUTO_CLK
    };
    ledc_timer_config(&timer_config);

    ledc_channel_config_t channel_config = {
    .speed_mode = LEDC_LOW_SPEED_MODE,
    .channel = LEDC_CHANNEL_0,
    .timer_sel = LEDC_TIMER_0,
    .intr_type = LEDC_INTR_DISABLE,
    .gpio_num = BUZZER_PIN,
    .duty = 0,
    .hpoint = 0
    };
    ledc_channel_config(&channel_config);

    }


    void music_task(void* pvParametrs){

   int melody[] = {
       // Happy birthday to you
        NOTE_G4, NOTE_G4, NOTE_A4, NOTE_G4, NOTE_C5, NOTE_B4,
        // Happy birthday to you (теперь тут правильная D5 вместо низкой D4)
        NOTE_G4, NOTE_G4, NOTE_A4, NOTE_G4, NOTE_D5, NOTE_C5,
        // Happy birthday dear Дима
        NOTE_G4, NOTE_G4, NOTE_G5, NOTE_E4, NOTE_C5, NOTE_B4, NOTE_A4,
        // Happy birthday to you!
        NOTE_F5, NOTE_F5, NOTE_E5, NOTE_C5, NOTE_D5, NOTE_C5
    };

    int durations[] = {
        250, 250, 500, 500, 500, 1000,
        250, 250, 500, 500, 500, 1000,
        250, 250, 500, 500, 500, 500, 850,
        240, 240, 460, 470, 470, 900
    };

    int notes_total = sizeof(melody) / sizeof(melody[0]);


    for(;;){
      for (int i = 0 ; i < notes_total ; i++){
    
    ledc_set_freq(LEDC_LOW_SPEED_MODE , LEDC_TIMER_0 , melody[i]);
    ledc_set_duty(LEDC_LOW_SPEED_MODE , LEDC_CHANNEL_0 , 4096);
    ledc_update_duty(LEDC_LOW_SPEED_MODE , LEDC_CHANNEL_0);

    vTaskDelay(pdMS_TO_TICKS(durations[i]));

    ledc_set_duty(LEDC_LOW_SPEED_MODE , LEDC_TIMER_0 , 0);
    ledc_update_duty(LEDC_LOW_SPEED_MODE , LEDC_TIMER_0);

    vTaskDelay(pdMS_TO_TICKS(50));
    }
    vTaskDelay(pdMS_TO_TICKS(1000));
    }
    }

    void led_task(void* pvParameters){
     
    int pin[] = { 4 , 5 , 22};
    int variation[][3] = {
        {1, 0, 0}, // Горит только первый
        {1, 1, 0}, // Горят первый и второй
        {0, 1, 0}, // Горит только второй
        {1, 1, 1}, // Горят ВСЕ ТРИ сразу!
        {0, 0, 1}, // Горит только третий
        {0, 1, 1}, // Горят второй и третий
    };

    int amount_of_variations = 6;

    for(;;){
       for(int t = 0; t < amount_of_variations ; t++){
           for(int d = 0 ; d < 3 ; d++){
            gpio_reset_pin(pin[d]);
            gpio_set_direction(pin[d] , GPIO_MODE_OUTPUT);

              gpio_set_level(pin[d] , variation[t][d]);

           }

           vTaskDelay(pdMS_TO_TICKS(150));


       }

    }
}

void app_main(void){
      buzzer_config();
  
       xTaskCreate(
       led_task,
       "led_task",
       2048,
       NULL,
       5,
       NULL
      );

      xTaskCreate(
      music_task,
      "music_task",
      2048,
      NULL,
      5,
      NULL
      );

}