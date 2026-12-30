#ifndef ITERATOR_H
#define ITERATOR_H

#include <stdbool.h>
#include <stddef.h>

#include "element.h"
#include "pipeline_context.h"

typedef struct Iterator Iterator;
typedef const void* (*IteratorNextFn)(Iterator* self);
typedef bool (*IteratorCloseFn)(Iterator* self);

struct Iterator {
    ElemType elem_type;
    IteratorNextFn next;
    IteratorCloseFn close;
    const PipelineContext* env;
};

static inline const void* Next(Iterator* iter) { return iter->next(iter); }

static inline bool Close(Iterator* iter) {
    const bool result_ok = !iter || !iter->close || iter->close(iter);
    if (iter) {
        *iter = (Iterator){0};
    }
    return result_ok;
}

#endif
