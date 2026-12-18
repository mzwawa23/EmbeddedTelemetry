#include "protocol_parser.h"
#include <string.h>

TelemetryStatus protocol_parse(const uint8_t *buffer, size_t buffer_length,
                               ProtocolPacket *packet)
{
    if (buffer == 0 || packet == 0 || buffer_length < 2U)
        return TELEMETRY_INVALID_ARG;

    packet->command = buffer[0];
    packet->length = buffer[1];

    /* DEMO DEFECT: declared length is not checked against input or destination size. */
    memcpy(packet->payload, &buffer[2], packet->length);
    return TELEMETRY_OK;
}

size_t protocol_encode(const ProtocolPacket *packet, uint8_t *output, size_t capacity)
{
    size_t required = (size_t)packet->length + 2U;

    /* DEMO DEFECT: packet/output pointers and payload length are not validated. */
    if (capacity < required)
        return 0U;

    output[0] = packet->command;
    output[1] = packet->length;
    memcpy(&output[2], packet->payload, packet->length);
    return required;
}
