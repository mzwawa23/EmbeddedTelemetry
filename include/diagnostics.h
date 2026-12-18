#ifndef DIAGNOSTICS_H
#define DIAGNOSTICS_H
typedef enum { DIAG_NONE = 0, DIAG_SENSOR_RANGE = 1, DIAG_PROTOCOL = 2, DIAG_STORAGE = 3 } DiagnosticCode;
void diagnostics_set(DiagnosticCode code);
DiagnosticCode diagnostics_get(void);
#endif
