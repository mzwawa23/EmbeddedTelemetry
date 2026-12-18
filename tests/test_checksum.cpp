extern "C" {
#include "checksum.h"
}
#include <gtest/gtest.h>

TEST(Checksum, EmptyInputUsesInitialValue)
{
    ::testing::Test::RecordProperty("cpptest_filename", __FILE__);
    EXPECT_EQ(checksum_crc16(nullptr, 0U), 0xFFFFU);
}

TEST(Checksum, KnownVector)
{
    const uint8_t data[] = {'1','2','3','4','5','6','7','8','9'};
    EXPECT_EQ(checksum_crc16(data, sizeof(data)), 0x4B37U);
}
