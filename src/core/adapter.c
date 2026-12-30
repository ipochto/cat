#include "adapter.h"

#include <errno.h>

static bool AdapterClose(Iterator* iter) {
    Adapter* self = AsAdapter(iter);
    return Close(self->source);
}

bool IsAdapter(const Iterator* iter) { return iter && iter->close == AdapterClose; }

Iterator* MakeAdapter(Iterator* source, ElemType output, IteratorNextFn next, size_t state_size, size_t state_alignment,
                      const char* state_type_name) {
    Adapter* adapter = NULL;
    if (source) {
        const PipelineContext* env = source->env;
        adapter = Allocate(&env->allocator, state_size, state_alignment);
        if (adapter) {
            *adapter = (Adapter){.base = {.elem_type = output, .next = next, .close = AdapterClose, .env = env},
                                 .source = source};
        } else {
            Report(&env->reporter, state_type_name, ENOMEM);
            Close(source);
        }
    }
    return adapter ? &adapter->base : NULL;
}
