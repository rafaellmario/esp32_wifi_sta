#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>

#include "esp_log.h"
#include "esp_err.h"

#include "driver/gpio.h"
#include "user_wifi_sta.h"
#include "nvs_flash.h"

#define BUILTIN_LED GPIO_NUM_2

static const char* TAG = "MAIN";


void app_main(void)
{
    esp_err_t err = nvs_flash_init();
    if(err == ESP_ERR_NVS_NO_FREE_PAGES || 
       err == ESP_ERR_NVS_NEW_VERSION_FOUND)
    {
        ESP_ERROR_CHECK(nvs_flash_erase());
        err = nvs_flash_init(); 
    } 
    ESP_ERROR_CHECK(err);

    gpio_config_t ioConfig = 
    {
        .pin_bit_mask = (1ULL << BUILTIN_LED),
        .mode = GPIO_MODE_OUTPUT,
        .pull_down_en = GPIO_PULLDOWN_DISABLE,
        .pull_up_en = GPIO_PULLUP_DISABLE,
        .intr_type = GPIO_INTR_DISABLE
    };
    ESP_ERROR_CHECK(gpio_config(&ioConfig));

    ESP_LOGI(TAG,"WiFi initialization.");
    // -------------------------------------------
    // Initialize WiFi Station
    ESP_ERROR_CHECK(wifi_init_sta());

    bool led_status = false;
    while(true)
    {
        gpio_set_level(BUILTIN_LED,led_status^=true);
        vTaskDelay(pdMS_TO_TICKS(1000));
    }
}
