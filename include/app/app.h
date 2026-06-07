#pragma once

#include <cstdint>
#include "servo/servo_manager.h"
#include "can/can_manager.h"

class App
{
public:
    App();

    void init();
    void update();

    void setInputPulse(uint32_t pulse_us, bool signal_active, uint32_t last_update_us);

private:
    void computeServoOutput();

private:
    ServoManager servo;
    CANManager can;

    uint32_t pulse_us = 1500;
    bool signal_active = false;
    uint32_t last_update_us = 0;

    uint32_t local_pulse = 1500;

    static constexpr uint16_t steer_min = 1000;
    static constexpr uint16_t steer_center = 1480;
    static constexpr uint16_t steer_max = 2000;

    float dr_ecu = 0.48f;
    int16_t trim_ecu = -50;
};