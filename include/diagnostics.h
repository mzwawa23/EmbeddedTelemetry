#ifndef DIAGNOSTICS_H
#define DIAGNOSTICS_H
#include <stdint.h>
#include <stddef.h>
typedef enum { DIAG_NONE = 0, DIAG_SENSOR_RANGE = 1, DIAG_PROTOCOL = 2, DIAG_STORAGE = 3 } DiagnosticCode;
void diagnostics_set(DiagnosticCode code);
DiagnosticCode diagnostics_get(void);

typedef struct
{
    float *offsets;
    float *scales;
    uint16_t *history;
} CalibrationData;

#define TELEMETRY_BUFFER_SIZE 64U

typedef struct
{
    uint16_t values[TELEMETRY_BUFFER_SIZE];
    size_t head;
    size_t count;
} TelemetryBuffer;

int telemetry_buffer_get(
    const TelemetryBuffer *buffer,
    size_t offset,
    uint16_t *value);
#endif
