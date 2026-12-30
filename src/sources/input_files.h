#ifndef SOURCES_INPUT_FILES_H
#define SOURCES_INPUT_FILES_H

#include <stdbool.h>
#include <stdio.h>

#include "../core/iterator.h"

typedef struct {
    int count;
    char** paths;
} Paths;

Iterator InputFiles(Paths paths, const PipelineContext* env);

static inline FILE* NextFile(const Iterator* iter) {
    FILE* const* file = Next(iter);
    return file ? *file : NULL;
}

void ReportFileError(const Iterator* iter, int errnum);

#endif
