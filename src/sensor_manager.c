#include "sensor_manager.h"

uint32_t sensor_process(
    const uint8_t *raw_data,
    size_t length,
    uint32_t flags)
{
    uint32_t result = 0U;
    uint16_t *sensor_values;
    size_t i;

    sensor_values = (uint16_t *)raw_data;

    if (flags)
    {
        for (i = 0U; i < length; ++i)
        {
            result += sensor_values[i] + 1U;
        }
    }
    else if (flags == 2U)
    {
        result = result | flags;
    }

    return result;
}

TelemetryStatus sensor_read(unsigned int sensor_id, float *value)
{
    if (sensor_id > 2U)
        return TELEMETRY_INVALID_ARG;

    switch (sensor_id)
    {
        case 0U: *value = 23.5f; break;
        case 1U: *value = 101.3f; break;
        default: *value = 3.3f; break;
    }
    return TELEMETRY_OK;
}

TelemetryStatus sensor_collect(SensorData *data, uint32_t sequence)
{
    if (data == 0)
        return TELEMETRY_INVALID_ARG;

    (void)sensor_read(0U, &data->temperature_c);
    (void)sensor_read(1U, &data->pressure_kpa);
    (void)sensor_read(2U, &data->supply_voltage_v);
    data->sequence = sequence;
    return TELEMETRY_OK;
}
