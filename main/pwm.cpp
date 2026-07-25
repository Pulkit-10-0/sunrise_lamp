#include "pwm.h"

#include "driver/ledc.h"
#include "driver/gpio.h"
#include "esp_err.h"
#include "esp_log.h"

// ---------------------------
// PWM Configuration
// ---------------------------

#define WHITE_LED_PIN GPIO_NUM_4
#define YELLOW_LED_PIN GPIO_NUM_10


#define PWM_FREQ       20000
#define PWM_RESOLUTION LEDC_TIMER_11_BIT

#define WHITE_CHANNEL  LEDC_CHANNEL_0
#define YELLOW_CHANNEL LEDC_CHANNEL_1




#define PWM_TIMER      LEDC_TIMER_0
#define PWM_MODE       LEDC_LOW_SPEED_MODE

static const char *TAG = "PWM";

// ---------------------------
// Private Functions
// ---------------------------

static void configurePWMChannel(gpio_num_t gpio, ledc_channel_t channel)
{
    ledc_channel_config_t config = {
        .gpio_num = gpio,
        .speed_mode = PWM_MODE,
        .channel = channel,
        .intr_type = LEDC_INTR_DISABLE,
        .timer_sel = PWM_TIMER,
        .duty = 0,
        .hpoint = 0,
        .sleep_mode = LEDC_SLEEP_MODE_NO_ALIVE_NO_PD,
        .flags = {
            .output_invert = 0,
        },
        .deconfigure = false,
    };

    ESP_ERROR_CHECK(ledc_channel_config(&config));
}

static void setBrightness(ledc_channel_t channel, uint16_t duty)
{
    if (duty > PWM_MAX_DUTY)
    {
        duty = PWM_MAX_DUTY;
    }

    ESP_ERROR_CHECK(
        ledc_set_duty(
            PWM_MODE,
            channel,
            duty
        )
    );

    ESP_ERROR_CHECK(
        ledc_update_duty(
            PWM_MODE,
            channel
        )
    );
}

// ---------------------------
// Public Functions
// ---------------------------

void setWhiteBrightness(uint16_t duty)
{
    setBrightness(
        WHITE_CHANNEL,
        duty
    );

}

void setYellowBrightness(uint16_t duty)
{
    setBrightness(
        YELLOW_CHANNEL,
        duty
    );
}

void initializePWM()
{
    ledc_timer_config_t timer_config = {
        .speed_mode = PWM_MODE,
        .duty_resolution = PWM_RESOLUTION,
        .timer_num = PWM_TIMER,
        .freq_hz = PWM_FREQ,
        .clk_cfg = LEDC_AUTO_CLK,
        .deconfigure = false,
    };

    ESP_ERROR_CHECK(ledc_timer_config(&timer_config));

    configurePWMChannel(
    WHITE_LED_PIN,
    WHITE_CHANNEL
);

configurePWMChannel(
    YELLOW_LED_PIN,
    YELLOW_CHANNEL
);
    

    

    ESP_LOGI(TAG, "PWM Initialized");
}