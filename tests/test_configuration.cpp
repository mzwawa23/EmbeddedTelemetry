extern "C" {
#include "configuration.h"
}
#include <gtest/gtest.h>

TEST(Configuration, DefaultsAreValid)
{
    ::testing::Test::RecordProperty("cpptest_filename", __FILE__);
    DeviceConfiguration config = {};
    configuration_set_defaults(&config);
    EXPECT_EQ(configuration_validate(&config), TELEMETRY_OK);
    EXPECT_STREQ(config.device_name, "TEL-UNIT-01");
}

TEST(Configuration, RejectsZeroSamplePeriod)
{
    ::testing::Test::RecordProperty("cpptest_filename", __FILE__);
    DeviceConfiguration config = {};
    configuration_set_defaults(&config);
    config.sample_period_ms = 0U;
    EXPECT_EQ(configuration_validate(&config), TELEMETRY_ERROR);
}
