#ifndef PROTOCOL_PARSER_H
#define PROTOCOL_PARSER_H
#include <stddef.h>
#include <stdint.h>
#include "telemetry_types.h"
#define PROTOCOL_MAX_PAYLOAD 32U
typedef struct
{
    uint8_t command;
    uint8_t length;
    uint8_t payload[PROTOCOL_MAX_PAYLOAD];
} ProtocolPacket;
TelemetryStatus protocol_parse(const uint8_t *buffer, size_t buffer_length,
                               ProtocolPacket *packet);
size_t protocol_encode(const ProtocolPacket *packet, uint8_t *output, size_t capacity);
#endif
