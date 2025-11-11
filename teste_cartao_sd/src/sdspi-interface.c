#include "sdspi-interface.h"

static sdmmc_card_t* card = NULL;
static sdmmc_host_t spi_host = SDSPI_HOST_DEFAULT();
static bool sd_card_initialized = false;
static const char* mount_point = "/sdcard";
static const char* TAG = "sdspi";

esp_err_t sd_card_init(gpio_num_t miso, gpio_num_t mosi, gpio_num_t sck, gpio_num_t cs) {
    if (sd_card_initialized) {
        ESP_LOGD(TAG, "Sd card already initialized");
        return ESP_OK;
    }

    gpio_reset_pin(miso);
    gpio_reset_pin(mosi);
    gpio_reset_pin(sck);
    gpio_reset_pin(cs);

    esp_vfs_fat_sdmmc_mount_config_t mount_config = {
        .format_if_mount_failed = false,
        .max_files = 5,
        .allocation_unit_size = 16 * 1024
    };

    spi_bus_config_t bus_cfg = {
        .mosi_io_num = mosi,
        .miso_io_num = miso,
        .sclk_io_num = sck,
        .quadwp_io_num = -1,
        .quadhd_io_num = -1,
        .max_transfer_sz = 4000,
    };

    // Inicialização do barramento SPI
    esp_err_t ret = spi_bus_initialize(spi_host.slot, &bus_cfg, SPI_DMA_CH_AUTO);
    if (ret != ESP_OK) {
        ESP_LOGE(TAG, "Failed to initialize SPI bus. reason= %d", ret);
        return ret;
    }

    sdspi_device_config_t slot_config = SDSPI_DEVICE_CONFIG_DEFAULT();
    slot_config.gpio_cs = cs;
    slot_config.host_id = spi_host.slot;

    // Montagem do cartão
    ret = esp_vfs_fat_sdspi_mount(mount_point, &spi_host, &slot_config, &mount_config, &card);
    if (ret == ESP_OK) {
        sd_card_initialized = true;
        ESP_LOGI(TAG, "SD card mounted.");
    }
    else {
        ESP_LOGE(TAG, "SD card mount failed. reason= %d", ret);
    }
    return ret;
}

esp_err_t sd_card_deinit(void) {
    if (!sd_card_initialized) {
        ESP_LOGE(TAG, "No SD card is initialized");
        return ESP_ERR_INVALID_STATE;
    }

    esp_err_t ret = esp_vfs_fat_sdcard_unmount(mount_point, card);
    spi_bus_free(spi_host.slot);
    
    card = NULL;
    sd_card_initialized = false;
    ESP_LOGI(TAG, "SD card unmounted");
    return ret;
}

bool sd_card_is_initialized(void) {
    return sd_card_initialized;
}

const char* sd_card_get_mount_point(void) {
    return mount_point;
}