#pragma once

#include <cstdint>
#include "hardware/pwm.h"

class ServoManager
{
public:
    ServoManager();

    void init(uint pin);

    void setPulseUs(uint32_t pulse_us);

private:
    void configurePwm(uint pin);

private:
    uint pwm_slice;
    uint pwm_channel;

    uint32_t min_us = 1000;
    uint32_t center_us = 1480;
    uint32_t max_us = 2000;
};