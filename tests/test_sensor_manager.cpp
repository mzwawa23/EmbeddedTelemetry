extern "C" {
#include "sensor_manager.h"
}
#include <gtest/gtest.h>

TEST(SensorManager, ReadsKnownTemperature)
{
    float value = 0.0f;
    EXPECT_EQ(sensor_read(0U, &value), TELEMETRY_OK);
    EXPECT_FLOAT_EQ(value, 23.5f);
}

TEST(SensorManager, RejectsUnknownSensor)
{
    float value = 0.0f;
    EXPECT_EQ(sensor_read(9U, &value), TELEMETRY_INVALID_ARG);
}
