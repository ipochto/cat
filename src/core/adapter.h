#ifndef CORE_ADAPTER_H
#define CORE_ADAPTER_H

#include <stdalign.h>

#include "iterator.h"

typedef struct {
    Iterator source;
} AdapterState;

#define ADAPTER_STATE(Type) sizeof(Type), alignof(Type), #Type

Iterator MakeAdapter(Iterator source, ElemType output, NextFn next, size_t state_size, size_t state_alignment,
                     const char* state_type_name);

#endif
