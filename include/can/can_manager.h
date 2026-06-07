#pragma once

#include <cstdint>
#include "can_messages.h"
#include "mcp2515/mcp2515.h"

class CANManager
{
public:
    CANManager();

    bool init();

    void update();

    bool sendHeartbeat(
        uint8_t majorVersion,
        uint8_t minorVersion,
        uint32_t uptimeMs);

    bool sendServoStatus(
        uint8_t servoId,
        uint16_t position,
        uint8_t status);

private:
    MCP2515 can0;
    struct can_frame rx;
    bool sendFrame(
        uint16_t id,
        const uint8_t *data,
        uint8_t length);

    void processReceivedFrames();
};