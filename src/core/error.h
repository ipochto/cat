#ifndef ERROR_H
#define ERROR_H

#include <stdbool.h>
#include <stdio.h>

typedef struct {
    const char* app_name;
    FILE* stream;
    bool had_error;
} ErrorReportContext;

typedef void (*ErrorReportFn)(void* ctx, const char* label, int errnum);

typedef struct {
    ErrorReportFn report;
    void* context;
} ErrorReporter;

ErrorReporter MakeErrorReporter(ErrorReportContext* ctx);

static inline void Report(const ErrorReporter* reporter, const char* label, int errnum) {
    reporter->report(reporter->context, label, errnum);
}

#endif
