#ifndef CONFIGURATION_H
#define CONFIGURATION_H
#include <stdint.h>
#include "telemetry_types.h"
typedef struct
{
    uint16_t sample_period_ms;
    uint8_t enabled_sensors;
    float temperature_limit_c;
    char device_name[16];
} DeviceConfiguration;
void configuration_set_defaults(DeviceConfiguration *config);
TelemetryStatus configuration_validate(const DeviceConfiguration *config);
#endif
