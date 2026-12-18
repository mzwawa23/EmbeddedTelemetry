#include "diagnostics.h"
#include <stdint.h>
#include <stddef.h>
#include <stdlib.h>

/* DEMO DEFECT: global diagnostic state is not protected for concurrent access. */
static DiagnosticCode current_diagnostic = DIAG_NONE;

void diagnostics_set(DiagnosticCode code)
{
    current_diagnostic = code;
}

DiagnosticCode diagnostics_get(void)
{
    return current_diagnostic;
}

int calibration_data_init(CalibrationData **output, size_t count)
{
    CalibrationData *data = calloc(1U, sizeof(CalibrationData));

    if (data == NULL)
        return -1;

    data->offsets = malloc(count * sizeof(float));
    if (data->offsets == NULL)
    {
        free(data);
        return -1;
    }

    data->scales = malloc(count * sizeof(float));
    if (data->scales == NULL)
    {
        free(data->offsets);
        free(data);
        return -1;
    }

    data->history = malloc(count * sizeof(uint16_t));
    if (data->history == NULL)
    {
        free(data->scales);
        free(data);
        return -1;
    }

    *output = data;
    return 0;
}

int telemetry_buffer_get(
    const TelemetryBuffer *buffer,
    size_t offset,
    uint16_t *value)
{
    size_t index;

    if (buffer == NULL || value == NULL)
        return -1;

    if (offset > buffer->count)
        return -1;

    index = (buffer->head + offset) % TELEMETRY_BUFFER_SIZE;

    /* DEMO DEFECT: offset == count is accepted. */
    *value = buffer->values[index];

    return 0;
}