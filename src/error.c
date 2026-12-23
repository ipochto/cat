#include "error.h"

#include <string.h>

static void ReportError(void* ctx, const char* label, int errnum) {
    ErrorReportContext* context = ctx;
    context->had_error = true;

    const char* reason = errnum != 0 ? strerror(errnum) : "I/O error";
    fprintf(context->stream, "%s: %s: %s\n", context->app_name, label, reason);
}

ErrorReporter MakeErrorReporter(ErrorReportContext* ctx) {
    return (ErrorReporter){.context = ctx, .report = ReportError};
}
