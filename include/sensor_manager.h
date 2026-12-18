#ifndef SENSOR_MANAGER_H
#define SENSOR_MANAGER_H
#include "telemetry_types.h"
TelemetryStatus sensor_read(unsigned int sensor_id, float *value);
TelemetryStatus sensor_collect(SensorData *data, uint32_t sequence);
#endif
