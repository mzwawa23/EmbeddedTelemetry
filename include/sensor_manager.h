#ifndef SENSOR_MANAGER_H
#define SENSOR_MANAGER_H
#include <stddef.h>
#include <stdint.h>
#include "telemetry_types.h"
TelemetryStatus sensor_read(unsigned int sensor_id, float *value);
TelemetryStatus sensor_collect(SensorData *data, uint32_t sequence);
uint32_t sensor_process(const uint8_t *raw_data, size_t length, uint32_t flags);

#endif
