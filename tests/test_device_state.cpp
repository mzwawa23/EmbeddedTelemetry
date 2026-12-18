extern "C" {
#include "device_state.h"
}
#include <gtest/gtest.h>

TEST(DeviceState, InitializesInBoot)
{
    DeviceController device = {};
    device_init(&device);
    EXPECT_EQ(device.state, DEVICE_BOOT);
}

TEST(DeviceState, RejectsIllegalTransition)
{
    DeviceController device = {};
    device_init(&device);
    EXPECT_EQ(device_transition(&device, DEVICE_TRANSMITTING), 0);
}
