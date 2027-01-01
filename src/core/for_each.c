#include "for_each.h"

bool ForEach(Iterator* source, Sink* sink) {
    bool result_ok = source && sink && !sink->failed && source->elem_type == sink->elem_type;
    const void* elem;
    while (result_ok && (elem = Next(source))) {
        result_ok = Push(sink, elem);
    }
    return result_ok;
}
