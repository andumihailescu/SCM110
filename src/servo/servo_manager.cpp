#include "servo/servo_manager.h"
#include "pico/stdlib.h"
#include "hardware/pwm.h"
#include <algorithm>

ServoManager::ServoManager()
{
}

void ServoManager::init(uint pin)
{
    configurePwm(pin);
}

void ServoManager::configurePwm(uint pin)
{
    gpio_set_function(pin, GPIO_FUNC_PWM);

    pwm_slice = pwm_gpio_to_slice_num(pin);
    pwm_channel = pwm_gpio_to_channel(pin);

    pwm_set_enabled(pwm_slice, false);

    pwm_set_clkdiv(pwm_slice, 150.0f);
    pwm_set_wrap(pwm_slice, 20000u);

    pwm_set_chan_level(pwm_slice, pwm_channel, center_us);

    pwm_set_enabled(pwm_slice, true);
}

void ServoManager::setPulseUs(uint32_t pulse_us)
{
    // clamp (siguranță hardware)
    pulse_us = std::clamp(
        pulse_us,
        min_us,
        max_us);

    pwm_set_chan_level(pwm_slice, pwm_channel, pulse_us);
}