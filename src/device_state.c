#include "device_state.h"

void device_init(DeviceController *device)
{
    if (device == 0)
        return;
    device->state = DEVICE_BOOT;
    device->transitions = 0U;
}

int device_transition(DeviceController *device, DeviceState next)
{
    if (device == 0)
        return 0;

    /* DEMO DEFECT: no transition validation; any state can transition to any state. */
    device->state = next;
    device->transitions++;
    return 1;
}
