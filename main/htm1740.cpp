#include "htm1740.h"
#include "i2c_bus.h"

#include "driver/i2c_master.h"
#include "esp_err.h"
#include "esp_log.h"

#define HTM1740_ADDR 0x42

#define REG_DISPLAY_START 0x00
#define REG_BRIGHTNESS    0x10
#define REG_SCAN          0x11
#define REG_STATUS        0x12

static const char *TAG = "HTM1740";

static i2c_master_dev_handle_t display_handle = NULL;

// -------------------------
// Private Functions
// -------------------------

static void writeRegister(uint8_t reg, uint8_t data)
{
    uint8_t buffer[2] = {
        reg,
        data
    };

    ESP_ERROR_CHECK(
        i2c_master_transmit(
            display_handle,
            buffer,
            sizeof(buffer),
            -1
        )
    );
}

// -------------------------
// Public Functions
// -------------------------

void initializeHTM1740()
{
    i2c_device_config_t device_config = {
    .dev_addr_length = I2C_ADDR_BIT_LEN_7,
    .device_address = HTM1740_ADDR,
    .scl_speed_hz = 400000,
    .scl_wait_us = 0,
    .flags = {
        .disable_ack_check = false,
    },
};
    

    ESP_ERROR_CHECK(
        i2c_master_bus_add_device(
            getI2CBus(),
            &device_config,
            &display_handle
        )
    );

    // -----------------------------
    // Initialize the HTM1740
    // -----------------------------

    writeRegister(REG_STATUS, 0x01);

    writeRegister(REG_BRIGHTNESS, 0x0F);

    writeRegister(REG_SCAN, 0x0F);

    for (uint8_t reg = REG_DISPLAY_START; reg <= 0x0F; reg++)
    {
        writeRegister(reg, 0xFF);
    }

    writeRegister(REG_STATUS, 0x03);

    ESP_LOGI(TAG, "HTM1740 Initialized");
}