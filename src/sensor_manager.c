#include "sensor_manager.h"

TelemetryStatus sensor_read(unsigned int sensor_id, float *value)
{
    if (sensor_id > 2U)
        return TELEMETRY_INVALID_ARG;

    /* DEMO DEFECT: output pointer is not checked before dereference. */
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
