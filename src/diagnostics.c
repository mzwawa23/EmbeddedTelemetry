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