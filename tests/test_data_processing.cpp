extern "C" {
#include "data_processing.h"
}
#include <gtest/gtest.h>

TEST(DataProcessing, AverageOfValues)
{
    const float values[] = {10.0f, 20.0f, 30.0f};
    EXPECT_FLOAT_EQ(calculate_average(values, 3U), 20.0f);
}

TEST(DataProcessing, EmptyInput)
{
    EXPECT_FLOAT_EQ(calculate_average(nullptr, 0U), 0.0f);
}

TEST(DataProcessing, PressureConversion)
{
    EXPECT_FLOAT_EQ(convert_pressure_kpa_to_bar(100.0f), 1.0f);
}

TEST(DataProcessing, RejectsOutOfRangePressure)
{
    SensorData data = {20.0f, 100000.0f, 3.3f, 1U};
    EXPECT_EQ(validate_sensor_data(&data), TELEMETRY_ERROR);
}
