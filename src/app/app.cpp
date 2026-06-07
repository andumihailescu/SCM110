#include "app/app.h"
#include "pico/stdlib.h"
#include <algorithm>

App::App()
{
}

void App::init()
{
    const uint SERVO_PIN = 14;

    servo.init(SERVO_PIN);
    can.init();
    local_pulse = steer_center;
}

void App::setInputPulse(uint32_t pulse, bool active, uint32_t last_update)
{
    pulse_us = pulse;
    signal_active = active;
    last_update_us = last_update;
}

void App::update()
{
    computeServoOutput();

    servo.setPulseUs(local_pulse);

    can.sendServoStatus(0, local_pulse, 0);
}

void App::computeServoOutput()
{
    if (time_us_32() - last_update_us > 100000u)
    {
        local_pulse = steer_center;
        signal_active = false;
        return;
    }

    local_pulse = steer_center +
                  ((int32_t)pulse_us - steer_center + trim_ecu) * dr_ecu;

    local_pulse = std::clamp(
        local_pulse,
        (uint32_t)steer_min,
        (uint32_t)steer_max);
}