#include "can/can_manager.h"
#include "mcp2515/mcp2515.h"
#include <cstring>

CANManager::CANManager()
{
}

bool CANManager::init()
{
    can0.reset();
    can0.setBitrate(CAN_1000KBPS, MCP_8MHZ);
    can0.setNormalMode();

    return true;
}

void CANManager::update()
{
    processReceivedFrames();
}

bool CANManager::sendHeartbeat(
    uint8_t majorVersion,
    uint8_t minorVersion,
    uint32_t uptimeMs)
{
    uint8_t data[8] = {};

    data[0] = majorVersion;
    data[1] = minorVersion;

    data[2] = (uptimeMs >> 24) & 0xFF;
    data[3] = (uptimeMs >> 16) & 0xFF;
    data[4] = (uptimeMs >> 8) & 0xFF;
    data[5] = uptimeMs & 0xFF;

    return sendFrame(
        CANMessages::HEARTBEAT_ID,
        data,
        6);
}

bool CANManager::sendServoStatus(
    uint8_t servoId,
    uint16_t position,
    uint8_t status)
{
    uint8_t data[8] = {};

    data[0] = servoId;
    data[1] = (position >> 8) & 0xFF;
    data[2] = position & 0xFF;
    data[3] = status;

    return sendFrame(
        CANMessages::SERVO_STATUS_ID,
        data,
        4);
}

bool CANManager::sendFrame(
    uint16_t id,
    const uint8_t *data,
    uint8_t length)
{
    rx.can_id = id;
    rx.can_dlc = length;
    memcpy(rx.data, data, length);
    return can0.sendMessage(&rx) == MCP2515::ERROR_OK;
}

void CANManager::processReceivedFrames()
{
    // aici vei citi frame-uri primite
    // și le vei trimite către aplicație
}