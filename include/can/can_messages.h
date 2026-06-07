#pragma once

#include <cstdint>

namespace CANMessages
{
    constexpr uint16_t HEARTBEAT_ID = 0x100;
    constexpr uint16_t SERVO_COMMAND_ID = 0x101;
    constexpr uint16_t SERVO_STATUS_ID = 0x102;

    struct Heartbeat
    {
        uint8_t majorVersion;
        uint8_t minorVersion;
        uint32_t uptimeMs;
    };

    struct ServoCommand
    {
        uint8_t servoId;
        uint16_t position;
    };

    struct ServoStatus
    {
        uint8_t servoId;
        uint16_t position;
        uint8_t status;
    };
}