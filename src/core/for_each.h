#ifndef CORE_FOR_EACH_H
#define CORE_FOR_EACH_H

#include <stdbool.h>

#include "iterator.h"
#include "sink.h"

bool ForEach(Iterator* source, Sink* sink);

#endif
