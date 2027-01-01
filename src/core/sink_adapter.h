#ifndef CORE_SINK_ADAPTER_H
#define CORE_SINK_ADAPTER_H

#include <assert.h>
#include <stdalign.h>

#include "sink.h"

typedef struct {
    Sink base;
    Sink* target;
} SinkAdapter;

bool IsSinkAdapter(const Sink* sink);

static inline SinkAdapter* AsSinkAdapter(Sink* sink) {
    assert(IsSinkAdapter(sink));
    return (SinkAdapter*)sink;
}

#define SINK_ADAPTER_STATE(Type) sizeof(Type), alignof(Type), #Type

Sink* MakeSinkAdapter(Sink* target, ElemType input, SinkPushFn push, SinkFlushFn flush, size_t state_size,
                      size_t state_alignment, const char* state_type_name);

#endif
