#ifndef CORE_PIPELINE_CONTEXT_H
#define CORE_PIPELINE_CONTEXT_H

#include "allocator.h"
#include "error.h"

typedef struct {
    ErrorReporter reporter;
    Allocator allocator;
} PipelineContext;

#endif