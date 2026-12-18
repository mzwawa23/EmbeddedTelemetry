#ifndef DATA_LOGGER_H
#define DATA_LOGGER_H
#include "telemetry_types.h"
#define LOGGER_CAPACITY 8U
typedef struct
{
    SensorData entries[LOGGER_CAPACITY];
    unsigned int head;
    unsigned int count;
} DataLogger;
void logger_init(DataLogger *logger);
TelemetryStatus logger_push(DataLogger *logger, const SensorData *data);
TelemetryStatus logger_get(const DataLogger *logger, unsigned int index, SensorData *data);
#endif
