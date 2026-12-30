#include "adapter.h"

#include <errno.h>

static bool AdapterClose(void* ctx) {
    AdapterState* state = ctx;
    return Close(&state->source);
}

Iterator MakeAdapter(Iterator source, ElemType output, NextFn next, size_t state_size, size_t state_alignment,
                     const char* state_type_name) {
    Iterator iter = {0};
    const PipelineContext* env = source.env;
    AdapterState* state = env ? Allocate(&env->allocator, state_size, state_alignment) : NULL;

    if (state) {
        state->source = source;
        iter = (Iterator){.ctx = state, .elem_type = output, .next = next, .close = AdapterClose, .env = env};
    } else {
        if (env) {
            Report(&env->reporter, state_type_name, ENOMEM);
        }
        Close(&source);
    }
    return iter;
}
