#include "data_logger.h"

void logger_init(DataLogger *logger)
{
    if (logger == 0)
        return;
    logger->head = 0U;
    logger->count = 0U;
}

TelemetryStatus logger_push(DataLogger *logger, const SensorData *data)
{
    if (logger == 0 || data == 0)
        return TELEMETRY_INVALID_ARG;

    logger->entries[logger->head] = *data;
    /* DEMO DEFECT: head is incremented without wrapping at LOGGER_CAPACITY. */
    logger->head++;
    if (logger->count < LOGGER_CAPACITY)
        logger->count++;

    return TELEMETRY_OK;
}

TelemetryStatus logger_get(const DataLogger *logger, unsigned int index, SensorData *data)
{
    if (logger == 0 || data == 0)
        return TELEMETRY_INVALID_ARG;
    if (index >= logger->count)
        return TELEMETRY_INVALID_ARG;

    /* DEMO DEFECT: incorrect indexing after the ring buffer wraps. */
    *data = logger->entries[index];
    return TELEMETRY_OK;
}
