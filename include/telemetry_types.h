#ifndef TELEMETRY_TYPES_H
#define TELEMETRY_TYPES_H

#include <stdint.h>

typedef struct
{
    float temperature_c;
    float pressure_kpa;
    float supply_voltage_v;
    uint32_t sequence;
} SensorData;

typedef enum
{
    TELEMETRY_OK = 0,
    TELEMETRY_ERROR = -1,
    TELEMETRY_INVALID_ARG = -2,
    TELEMETRY_OVERFLOW = -3
} TelemetryStatus;

#endif
