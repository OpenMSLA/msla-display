#include "packet.h"

#include "config.h"
#include "uart.h"

#include <Arduino.h>
#include <config.h>

bool startsWithSync()
{
    if (UART_BUFFER.size() < SYNC_LEN) {
        return false;
    }

    return UART_BUFFER[0] == SYNC_BYTES[0] && UART_BUFFER[1] == SYNC_BYTES[1];
}

bool PacketReader::parse()
{
    if (millis() - packetStartTime > COMMUNICATION_TIMEOUT && UART_BUFFER.size() >= SYNC_LEN &&
        waitingPacket) {
        UART_BUFFER.erase(UART_BUFFER.begin()); // We corrupt the buffer at the beginning so
                                                // that the parser skips damaged packets

        packetStartTime = millis();
        waitingPacket = false;
    }

    // Looking for packet start
    while (UART_BUFFER.size() >= SYNC_LEN && !startsWithSync()) {
        UART_BUFFER.erase(UART_BUFFER.begin());
    }

    if (UART_BUFFER.size() < SYNC_LEN) {
        return false;
    }

    if (!waitingPacket) {
        packetStartTime = millis();
        waitingPacket = true;
    }

    short len_len = sizeof(uint16_t);
    if (UART_BUFFER.size() < SYNC_LEN + len_len) {
        return false;
    }

    uint16_t len;
    memcpy(&len, &UART_BUFFER[SYNC_LEN], len_len);

    //                2          2      len   crc8
    size_t total = SYNC_LEN + len_len + len + 1;

    if (UART_BUFFER.size() < total) {
        return false;
    }

    this->data.clear();
    size_t pos = SYNC_LEN + len_len;
    while (pos < total - 1) {
        this->data.push_back(UART_BUFFER[pos++]);
    }

    uint8_t crc;
    memcpy(&crc, &UART_BUFFER[pos], 1);

    if (crc8(data.data(), data.size()) != crc) {
        this->data.clear();

        // throw out only the first byte and look for the next SYNC
        UART_BUFFER.erase(UART_BUFFER.begin());

        packetStartTime = 0;
        waitingPacket = false;

        return false;
    }

    UART_BUFFER.erase(UART_BUFFER.begin(), UART_BUFFER.begin() + total);

    packetStartTime = 0;
    waitingPacket = false;

    return true;
}

bool PacketReader::readInt32(int32_t& value)
{
    if (!canRead(sizeof(value))) {
        return false;
    }

    memcpy(&value, &data[pos], sizeof(int32_t));
    pos += sizeof(int32_t);

    return true;
}

bool PacketReader::readDouble(double& value)
{
    if (!canRead(sizeof(value))) {
        return false;
    }

    memcpy(&value, &data[pos], sizeof(value));
    pos += sizeof(value);

    return true;
}

bool PacketReader::readFloat(float& value)
{
    if (!canRead(sizeof(value))) {
        return false;
    }

    memcpy(&value, &data[pos], sizeof(value));
    pos += sizeof(value);

    return true;
}

bool PacketReader::readUInt8(uint8_t& value)
{
    if (!canRead(sizeof(value))) {
        return false;
    }

    memcpy(&value, &data[this->pos++], 1);
    return true;
}

bool PacketReader::readUInt16(uint16_t& value)
{
    if (!canRead(sizeof(value))) {
        return false;
    }

    memcpy(&value, &data[pos], sizeof(uint16_t));
    pos += sizeof(uint16_t);

    return true;
}

bool PacketReader::readUInt32(uint32_t& value)
{
    if (!canRead(sizeof(value))) {
        return false;
    }

    memcpy(&value, &data[pos], sizeof(uint32_t));
    pos += sizeof(uint32_t);

    return true;
}

bool PacketReader::readExact(void* buffer, uint16_t size)
{
    if (!canRead(size)) {
        return false;
    }

    memcpy(buffer, data.data() + pos, size);
    pos += size;

    return true;
}

bool PacketReader::readString(String* str)
{
    uint16_t len;

    if (!this->readUInt16(len)) {
        return false;
    }

    if (!canRead(len)) {
        return false;
    }

    str->reserve(len);
    str->remove(0);

    // We cannot memcpy here, cuz string doesn't have a resize method
    for (uint16_t i = 0; i < len; i++) {
        *str += (char)data[pos + i];
    }

    pos += len;
    return true;
}