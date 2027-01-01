#ifndef SINKS_FILE_SINK_H
#define SINKS_FILE_SINK_H

#include <stdio.h>

#include "../core/sink.h"

Sink* FileSink(FILE* stream, const PipelineContext* env);

#endif
