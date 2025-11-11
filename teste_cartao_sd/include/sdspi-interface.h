#ifndef SDSPI_INTERFACE_H
#define SDSPI_INTERFACE_H

#ifdef __cplusplus
extern "C" {
#endif

#include <stdbool.h>
#include "driver/gpio.h"
#include "driver/sdspi_host.h"
#include "esp_log.h"
#include "esp_vfs_fat.h"

esp_err_t sd_card_init(gpio_num_t miso, gpio_num_t mosi, gpio_num_t sck, gpio_num_t cs);
esp_err_t sd_card_deinit(void);
bool sd_card_is_initialized(void);
const char* sd_card_get_mount_point(void);

#ifdef __cplusplus
}
#endif

#endif