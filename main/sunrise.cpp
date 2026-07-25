#include "sunrise.h"
#include "pwm.h"

#include <cmath>

#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

void sunrisePWM(uint32_t durationMs)
{
    const uint16_t maxPWM = PWM_MAX_DUTY;
    const uint16_t steps = 1000;
    const float k = 1.5f;

    const float denominator = exp(k) - 1.0f;

    uint32_t delayPerStep = durationMs / steps;

    for (uint16_t i = 0; i <= steps; i++)
    {
        float x = static_cast<float>(i) / steps;

        uint16_t pwm = static_cast<uint16_t>(
            round(
                maxPWM *
                (exp(k * x) - 1.0f) /
                denominator
            )
        );

        setWhiteBrightness(pwm);    
        setYellowBrightness(pwm);

        vTaskDelay(pdMS_TO_TICKS(delayPerStep));
    }
}