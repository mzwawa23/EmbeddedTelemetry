#include "diagnostics.h"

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
