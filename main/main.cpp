#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_log.h"

#include "pwm.h"
#include "i2c_bus.h"
#include "htm1740.h"
#include "sunrise.h"

static const char *TAG = "SUNRISE";

extern "C" void app_main(void)
{
    ESP_LOGI(TAG, "Application Started");

    initializePWM();
    initializeI2C();
    initializeHTM1740();
     sunrisePWM(50000);
    

while (true)
{
    vTaskDelay(pdMS_TO_TICKS(1000));
}
}