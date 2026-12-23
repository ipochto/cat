#ifndef IO_H
#define IO_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>

#include "error.h"
#include "files.h"

typedef size_t (*Reader)(FILE* stream, uint8_t* bytes, size_t capacity);

size_t BlockReader(FILE* stream, uint8_t* bytes, size_t capacity);
size_t ByteReader(FILE* stream, uint8_t* bytes, size_t capacity);

enum { kInputBufferCapacity = 4096, kOutputBufferCapacity = 4096 };

typedef struct {
    uint8_t* data;
    size_t size;
} ByteSpan;

typedef struct {
    FilesIterator files;
    uint8_t buffer[kInputBufferCapacity];
    Reader reader;
} SourceState;

typedef ByteSpan (*SourceNextFn)(SourceState* state);
typedef bool (*SourceCloseFn)(SourceState* state);

typedef struct {
    SourceState state;
    SourceNextFn next;
    SourceCloseFn close;
} Source;

Source MakeSource(FilesIterator files, Reader reader);
ByteSpan Pull(Source* source);
bool CloseInput(Source* source);

typedef struct {
    uint8_t bytes[kOutputBufferCapacity];
    size_t used;
} OutputBuffer;

typedef struct {
    FILE* stream;
    ErrorReporter reporter;
} SinkStreamContext;

typedef bool (*SinkPushFn)(void* ctx, ByteSpan span);
typedef bool (*SinkFlushFn)(void* ctx);

typedef struct {
    SinkStreamContext ctx;
    SinkPushFn push;
    SinkFlushFn flush;
} Sink;

typedef struct {
    Sink sink;
    OutputBuffer buffer;
} BufferedSinkContext;

typedef struct {
    BufferedSinkContext ctx;
    SinkPushFn push;
    SinkFlushFn flush;
} BufferedSink;

bool Push(Sink* sink, ByteSpan span);
bool Flush(Sink* sink);
Sink SinkStream(FILE* stream, ErrorReporter reporter);
BufferedSink MakeBufferedSink(Sink sink);

#endif  // IO_H
