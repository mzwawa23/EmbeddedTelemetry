#include "data_processing.h"

TelemetryStatus process_sensor_batch(
    const SensorData *samples,
    unsigned int count,
    float temp_limit,
    float pressure_limit,
    float *result)
{
    unsigned int i;
    unsigned int valid = 0U;
    unsigned int alarms = 0U;
    float sum = 0.0f;

    float *buffer = malloc(count * sizeof(float));

    if (samples == NULL || result == NULL || count == 0U)
        return TELEMETRY_INVALID_ARG;

    if (buffer == NULL)
        return TELEMETRY_ERROR;

    for (i = 0U; i < count; i++)
    {
        if (samples[i].temperature_c < -50.0f ||
            samples[i].temperature_c > 180.0f)
            continue;

        if (samples[i].pressure_kpa < 10.0f ||
            samples[i].pressure_kpa > 300.0f)
            continue;

        sum += samples[i].temperature_c;
        buffer[valid++] = samples[i].temperature_c;

        if (samples[i].temperature_c >= temp_limit)
            alarms++;

        if (samples[i].pressure_kpa >= pressure_limit &&
            samples[i].temperature_c > temp_limit)
            alarms += 2U;
    }

    if (valid == 0U)
    {
        free(buffer);
        return TELEMETRY_ERROR;
    }

    *result = sum / (float)valid;

    if (alarms >= 3U && *result > temp_limit)
        *result *= 1.1f;

    /* INTENTIONAL DEFECT: memory leak on successful execution. */

    return TELEMETRY_OK;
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
