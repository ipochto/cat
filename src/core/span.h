#ifndef CORE_SPAN_H
#define CORE_SPAN_H

#include <stddef.h>
#include <stdint.h>

typedef struct {
    void* data;
    size_t size;
} Span;

#endif
