#ifndef CORE_ADAPTER_H
#define CORE_ADAPTER_H

#include <assert.h>
#include <stdalign.h>

#include "iterator.h"

typedef struct {
    Iterator base;
    Iterator* source;
} Adapter;

bool IsAdapter(const Iterator* iter);

static inline Adapter* AsAdapter(Iterator* iter) {
    assert(IsAdapter(iter));
    return (Adapter*)iter;
}

#define ADAPTER_STATE(Type) sizeof(Type), alignof(Type), #Type

Iterator* MakeAdapter(Iterator* source, ElemType output, IteratorNextFn next, size_t state_size, size_t state_alignment,
                      const char* state_type_name);

#endif
