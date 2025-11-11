#include <Arduino.h>
#include <sdspi-interface.h>
#include "esp_log.h"

static const char* TAG = "main";

void setup() {
    esp_log_level_set("*", ESP_LOG_DEBUG);
    if (sd_card_init(GPIO_NUM_32, GPIO_NUM_25, GPIO_NUM_33, GPIO_NUM_26) != ESP_OK) {
        ESP_LOGE(TAG, "SD card initialization failed!");
    }
    vTaskDelay(pdMS_TO_TICKS(2000));
    if(sd_card_is_initialized()) {
        const char* mount_point = sd_card_get_mount_point();
        char filepath[64];
        snprintf(filepath, sizeof(filepath), "%s/datalog.txt", mount_point);
    
        FILE* f = fopen(filepath, "a");
        if (f) {
            fprintf(f, "Temperature: %.2f\n", 25.6);
            fclose(f);
        }
    }
    sd_card_deinit();
}

void loop() {
    vTaskDelay(pdMS_TO_TICKS(1000));
}