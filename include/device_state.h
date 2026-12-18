#ifndef DEVICE_STATE_H
#define DEVICE_STATE_H
typedef enum
{
    DEVICE_BOOT = 0,
    DEVICE_IDLE,
    DEVICE_ACQUIRING,
    DEVICE_TRANSMITTING,
    DEVICE_ERROR
} DeviceState;
typedef struct { DeviceState state; unsigned int transitions; } DeviceController;
void device_init(DeviceController *device);
int device_transition(DeviceController *device, DeviceState next);
#endif
