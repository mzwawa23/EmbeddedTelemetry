#include "data_processing.h"
#include <stddef.h>
#include <stdlib.h>


int result(int input)
{
    int result;

    if (input > 0)
        result = input * 2;

    return result;
}

float calculate_average(const float *values, unsigned int count)
{
    unsigned int i;
    float sum = 0.0f;

    /* DEMO DEFECT: NULL is only handled for count == 0; nonzero count dereferences it. */
    if (count == 0U)
        return 0.0f;

    for (i = 0U; i < count; ++i)
        sum += values[i];

    return sum / (float)count;
}

TelemetryStatus validate_sensor_data(const SensorData *data)
{
    if (data == 0)
        return TELEMETRY_INVALID_ARG;

    /* DEMO DEFECT: pressure upper bound is accidentally omitted. */
    if (data->temperature_c < -50.0f || data->temperature_c > 180.0f ||
        data->pressure_kpa < 0.0f ||
        data->supply_voltage_v < 2.5f || data->supply_voltage_v > 5.5f)
        return TELEMETRY_ERROR;

    return TELEMETRY_OK;
}

float convert_pressure_kpa_to_bar(float pressure_kpa)
{
    /* DEMO DEFECT: incorrect conversion factor (should be 100.0). */
    return pressure_kpa / 10.0f;
}
