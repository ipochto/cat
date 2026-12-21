#ifndef IO_H
#define IO_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>

#include "files.h"

typedef size_t (*Reader)(FILE* stream, uint8_t* bytes, size_t capacity);

size_t BlockReader(FILE* stream, uint8_t* bytes, size_t capacity);
size_t ByteReader(FILE* stream, uint8_t* bytes, size_t capacity);

enum { kInputBufferCapacity = 4096 };

typedef struct {
    uint8_t bytes[kInputBufferCapacity];
    size_t size;
} InputBuffer;

typedef struct {
    FilesIterator files;
    InputBuffer buffer;
    Reader reader;
    bool fault;
} SourceState;

typedef bool (*SourceNextFn)(SourceState* state);
typedef void (*SourceCloseFn)(SourceState* state);

typedef struct {
    SourceState state;
    SourceNextFn next;
    SourceCloseFn close;
} Source;

Source MakeSource(FilesIterator files, Reader reader);

enum { kOutputBufferCapacity = 4096 };

typedef struct {
    uint8_t bytes[kOutputBufferCapacity];
    size_t used;
} OutputBuffer;

typedef struct {
    uint8_t* data;
    size_t size;
} ByteSpan;

typedef struct {
    FILE* stream;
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
Sink SinkStream(FILE* stream);
BufferedSink MakeBufferedSink(Sink sink);

#endif  // IO_H
