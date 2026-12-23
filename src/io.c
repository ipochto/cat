#include "io.h"

#include <errno.h>
#include <string.h>

size_t BlockReader(FILE* stream, uint8_t* bytes, size_t capacity) { return fread(bytes, 1, capacity, stream); }

size_t ByteReader(FILE* stream, uint8_t* bytes, size_t capacity) {
    const int byte = fgetc(stream);
    return byte != EOF && capacity != 0 ? bytes[0] = (uint8_t)byte, 1 : 0;
}

static ByteSpan NextBlock(SourceState* state) {
    FilesIterator* files = &state->files;
    FILE** stream = &files->state.stream;
    size_t bytes_read = 0;

    while (bytes_read == 0 && ((*stream && !feof(*stream)) || NextFile(files))) {
        bytes_read = state->reader(*stream, state->buffer, sizeof(state->buffer));
        if (ferror(*stream) != 0) {
            ReportCurrentFileError(files, errno);
            ForceCloseCurrentFile(files);
        }
    }
    return (ByteSpan){.data = state->buffer, .size = bytes_read};
}

static bool CloseSource(SourceState* state) { return ForceCloseCurrentFile(&state->files); }

Source MakeSource(FilesIterator files, Reader reader) {
    return (Source){.state = {.files = files, .reader = reader}, .next = NextBlock, .close = CloseSource};
}

ByteSpan Pull(Source* source) { return source->next(&source->state); }

bool CloseInput(Source* source) { return source->close(&source->state); }

static void ReportWriteError(const SinkStreamContext* context, int errnum) {
    context->reporter.report(context->reporter.context, "write error", errnum);
}

static bool PushStream(void* ctx, ByteSpan span) {
    SinkStreamContext* context = ctx;
    const bool result_ok = fwrite(span.data, 1, span.size, context->stream) == span.size;
    if (!result_ok) {
        ReportWriteError(context, errno);
    }
    return result_ok;
}

static bool FlushStream(void* ctx) {
    SinkStreamContext* context = ctx;
    const bool result_ok = fflush(context->stream) == 0;
    if (!result_ok) {
        ReportWriteError(context, errno);
    }
    return result_ok;
}

bool Push(Sink* sink, ByteSpan span) { return sink->push(&sink->ctx, span); }

bool Flush(Sink* sink) { return sink->flush(&sink->ctx); }

Sink SinkStream(FILE* stream, ErrorReporter reporter) {
    return (Sink){
        .ctx = (SinkStreamContext){.stream = stream, .reporter = reporter}, .push = PushStream, .flush = FlushStream};
}

static bool BufferedPush(void* ctx, ByteSpan span) {
    BufferedSinkContext* context = ctx;
    bool fault = false;

    const size_t buffer_capacity = sizeof(context->buffer.bytes);

    while (!fault && span.size != 0) {
        const size_t space_left = buffer_capacity - context->buffer.used;
        const size_t to_copy = space_left < span.size ? space_left : span.size;

        memcpy(context->buffer.bytes + context->buffer.used, span.data, to_copy);
        context->buffer.used += to_copy;
        span.data += to_copy;
        span.size -= to_copy;

        if (context->buffer.used == buffer_capacity) {
            fault = !Push(&context->sink, (ByteSpan){.data = context->buffer.bytes, .size = buffer_capacity});
            context->buffer.used = 0;
        }
    }
    return fault == false;
}

static bool BufferedFlush(void* ctx) {
    bool fault = false;
    BufferedSinkContext* context = ctx;
    if (context->buffer.used != 0) {
        fault = !Push(&context->sink, (ByteSpan){.data = context->buffer.bytes, .size = context->buffer.used});
        context->buffer.used = 0;
    }

    return !fault && Flush(&context->sink);
}

BufferedSink MakeBufferedSink(Sink sink) {
    return (BufferedSink){.ctx = {.sink = sink, .buffer = {.used = 0}}, .push = BufferedPush, .flush = BufferedFlush};
}
