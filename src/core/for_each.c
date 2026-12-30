#include "for_each.h"

bool ForEach(Iterator* source, const Sink* sink) {
    if (!source || source->elem_type != sink->elem_type) {
        return false;
    }

    const void* elem;
    while ((elem = Next(source))) {
        if (!Push(sink, elem)) {
            return false;
        }
    }
    return true;
}
