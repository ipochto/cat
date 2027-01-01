#include "sink_adapter.h"

#include <errno.h>

static bool SinkAdapterFlush(Sink* sink) {
    SinkAdapter* self = AsSinkAdapter(sink);
    return Flush(self->target);
}

static bool SinkAdapterClose(Sink* sink) {
    SinkAdapter* self = AsSinkAdapter(sink);
    return CloseSink(self->target);
}

bool IsSinkAdapter(const Sink* sink) { return sink && sink->close == SinkAdapterClose; }

Sink* MakeSinkAdapter(Sink* target, ElemType input, SinkPushFn push, SinkFlushFn flush, size_t state_size,
                      size_t state_alignment, const char* state_type_name) {
    SinkAdapter* adapter = NULL;
    if (target) {
        const PipelineContext* env = target->env;
        adapter = Allocate(&env->allocator, state_size, state_alignment);
        if (adapter) {
            *adapter = (SinkAdapter){
                .base = {.elem_type = input,
                         .push = push,
                         .flush = flush ? flush : SinkAdapterFlush,
                         .close = SinkAdapterClose,
                         .env = env},
                .target = target,
            };
        } else {
            Report(&env->reporter, state_type_name, ENOMEM);
            CloseSink(target);
        }
    }
    return adapter ? &adapter->base : NULL;
}
