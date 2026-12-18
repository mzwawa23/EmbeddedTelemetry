extern "C" {
#include "data_logger.h"
}
#include <gtest/gtest.h>

TEST(DataLogger, StoresAndReadsSample)
{
    ::testing::Test::RecordProperty("cpptest_filename", __FILE__);
    DataLogger logger = {};
    SensorData input = {25.0f, 100.0f, 3.3f, 7U};
    SensorData output = {};
    logger_init(&logger);
    EXPECT_EQ(logger_push(&logger, &input), TELEMETRY_OK);
    EXPECT_EQ(logger_get(&logger, 0U, &output), TELEMETRY_OK);
    EXPECT_FLOAT_EQ(output.temperature_c, 25.0f);
}

TEST(DataLogger, HeadWrapsAtCapacity)
{
    ::testing::Test::RecordProperty("cpptest_filename", __FILE__);
    DataLogger logger = {};
    SensorData sample = {};
    logger_init(&logger);
    for (unsigned int i = 0U; i < LOGGER_CAPACITY; ++i)
        EXPECT_EQ(logger_push(&logger, &sample), TELEMETRY_OK);

    /* Expected to fail safely: head should wrap to zero at capacity. */
    EXPECT_EQ(logger.head, 0U);
}
