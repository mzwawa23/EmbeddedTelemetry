#include "configuration.h"
#include <string.h>

void configuration_set_defaults(DeviceConfiguration *config)
{
    if (config == 0)
        return;

    config->sample_period_ms = 100U;
    config->enabled_sensors = 0x07U;
    config->temperature_limit_c = 85.0f;
    /* DEMO DEFECT: strcpy is unbounded if the default string changes. */
    strcpy(config->device_name, "TEL-UNIT-01");
}

TelemetryStatus configuration_validate(const DeviceConfiguration *config)
{
    if (config == 0)
        return TELEMETRY_INVALID_ARG;

    /* DEMO DEFECT: zero sample period and unsupported sensor bits are accepted. */
    if (config->sample_period_ms > 5000U ||
        config->temperature_limit_c < -40.0f ||
        config->temperature_limit_c > 150.0f)
        return TELEMETRY_ERROR;

    return TELEMETRY_OK;
}
