#ifndef DATA_PROCESSING_H
#define DATA_PROCESSING_H
#include "telemetry_types.h"
float calculate_average(const float *values, unsigned int count);
TelemetryStatus validate_sensor_data(const SensorData *data);
float convert_pressure_kpa_to_bar(float pressure_kpa);
#endif
