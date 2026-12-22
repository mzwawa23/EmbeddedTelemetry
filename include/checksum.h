#ifndef CHECKSUM_H
#define CHECKSUM_H
#include <stddef.h>
#include <stdint.h>
uint16_t checksum_crc16(const uint8_t *data, size_t length);
uint16_t encode(uint32_t raw_status, int mode);

typedef struct
{
    uint8_t *payload;
    size_t length;
} TelemetryPacket;

#endif
