extern "C" {
#include "protocol_parser.h"
}
#include <gtest/gtest.h>

TEST(ProtocolParser, ParsesSimplePacket)
{
    const uint8_t input[] = {0x10U, 0x03U, 0xAAU, 0xBBU, 0xCCU};
    ProtocolPacket packet = {};
    EXPECT_EQ(protocol_parse(input, sizeof(input), &packet), TELEMETRY_OK);
    EXPECT_EQ(packet.command, 0x10U);
    EXPECT_EQ(packet.length, 3U);
    EXPECT_EQ(packet.payload[1], 0xBBU);
}

TEST(ProtocolParser, RejectsShortHeader)
{
    const uint8_t input[] = {0x10U};
    ProtocolPacket packet = {};
    EXPECT_EQ(protocol_parse(input, sizeof(input), &packet), TELEMETRY_INVALID_ARG);
}

TEST(ProtocolParser, ParsesZeroLengthPayload)
{
    const uint8_t input[] = {0x10U, 0x00U};
    ProtocolPacket packet = {};
    EXPECT_EQ(protocol_parse(input, sizeof(input), &packet), TELEMETRY_OK);
    EXPECT_EQ(packet.length, 0U);
}
