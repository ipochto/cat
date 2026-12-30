#ifndef ITERATOR_H
#define ITERATOR_H

#include <stdbool.h>
#include <stddef.h>

#include "element.h"
#include "pipeline_context.h"

typedef const void* (*NextFn)(void* ctx);
typedef bool (*CloseFn)(void* ctx);

typedef struct {
    void* ctx;
    ElemType elem_type;

    NextFn next;
    CloseFn close;

    const PipelineContext* env;
} Iterator;

static inline const void* Next(const Iterator* iter) { return iter->next(iter->ctx); }

static inline bool Close(Iterator* iter) {
    const bool result_ok = !iter->close || iter->close(iter->ctx);

    *iter = (Iterator){0};

    return result_ok;
}

#endif
