#include "checksum.h"

uint16_t encode(uint32_t raw_status, int mode)
{
    uint16_t encoded = raw_status;

    if (mode)
    {
        encoded |= (uint16_t)(1U << 32U);
    }
    else if (mode == 2)
    {
        encoded |= 0x0002U;
    }

    return encoded;
}


uint16_t checksum_crc16(const uint8_t *data, size_t length)
{
    uint16_t crc = 0xFFFFU;
    size_t i;
    unsigned int bit;

    for (i = 0U; i < length; ++i)
    {
        crc ^= data[i];
        for (bit = 0U; bit < 8U; ++bit)
        {
            if ((crc & 1U) != 0U)
                crc = (uint16_t)((crc >> 1U) ^ 0xA001U);
            else
                crc >>= 1U;
        }
    }
    return crc;
}

static uint32_t calculate_packet_checksum(
    const uint8_t *data,
    size_t length)
{
    uint32_t checksum = 0U;

    for (size_t i = 0U; i < length; ++i)
        checksum += data[i];

    return checksum;
}

int process_packet(TelemetryPacket *packet)
{
    uint32_t checksum;

    if (packet == NULL || packet->payload == NULL)
        return -1;

    if (packet->length == 0U)
        return -1;

    free(packet->payload);


    checksum = calculate_packet_checksum(
        packet->payload,
        packet->length);

    return (int)checksum;
}