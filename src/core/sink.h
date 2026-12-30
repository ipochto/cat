#ifndef CORE_SINK_H
#define CORE_SINK_H

#include <stdbool.h>

#include "element.h"
#include "pipeline_context.h"

typedef bool (*PushFn)(void* ctx, const void* elem);
typedef bool (*FlushFn)(void* ctx);
typedef bool (*CloseFn)(void* ctx);

typedef struct {
    void* ctx;
    ElemType elem_type;

    PushFn push;
    FlushFn flush;
    CloseFn close;

    const PipelineContext* env;
} Sink;

static inline bool Push(const Sink* sink, const void* elem) { return sink->push(sink->ctx, elem); }

static inline bool Flush(const Sink* sink) { return sink->flush(sink->ctx); }

static inline bool CloseSink(Sink* sink) {
    const bool result_ok = !sink->close || sink->close(sink->ctx);

    *sink = (Sink){0};

    return result_ok;
}

#endif
