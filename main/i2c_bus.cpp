#include "i2c_bus.h"

#include "driver/i2c_master.h"
#include "driver/gpio.h"
#include "esp_err.h"
#include "esp_log.h"

#define SDA_PIN GPIO_NUM_5
#define SCL_PIN GPIO_NUM_6

static const char *TAG = "I2C";

static i2c_master_bus_handle_t bus_handle = NULL;
i2c_master_bus_handle_t getI2CBus()
{
    return bus_handle;
}

void initializeI2C()
{
    i2c_master_bus_config_t bus_config = {
    .i2c_port = I2C_NUM_0,
    .sda_io_num = SDA_PIN,
    .scl_io_num = SCL_PIN,
    .clk_source = I2C_CLK_SRC_DEFAULT,
    .glitch_ignore_cnt = 7,
    .intr_priority = 0,
    .trans_queue_depth = 0,
    .flags = {
        .enable_internal_pullup = true,
        .allow_pd = false,
    },
};


    ESP_ERROR_CHECK(
        i2c_new_master_bus(
            &bus_config,
            &bus_handle
        )
    );

    ESP_LOGI(TAG, "I2C Bus Initialized");
}