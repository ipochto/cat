#ifndef SOURCES_FILE_READER_H
#define SOURCES_FILE_READER_H

#include <assert.h>
#include <errno.h>

#include "../core/adapter.h"
#include "input_files.h"

typedef struct {
    Adapter adapter;
    FILE* stream;
} FileReader;

static inline FileReader* AsFileReader(Iterator* iter) {
    Adapter* adapter = AsAdapter(iter);
    assert(adapter->source && adapter->source->elem_type == kElemFile);
    return (FileReader*)adapter;
}

static inline Iterator* MakeFileReader(Iterator* source, ElemType output, IteratorNextFn next, size_t size,
                                       size_t alignment, const char* name) {
    Iterator* result = NULL;

    if (source && source->elem_type == kElemFile) {
        result = MakeAdapter(source, output, next, size, alignment, name);
        if (result) {
            AsFileReader(result)->stream = NULL;
        }
    } else {
        Close(source);
    }
    return result;
}

static inline FILE* CurrentStream(FileReader* reader) {
    if (!reader->stream) {
        reader->stream = NextFile(reader->adapter.source);
    }
    return reader->stream;
}

static inline void FinishFile(FileReader* reader) {
    const int errnum = errno;
    if (ferror(reader->stream)) {
        ReportFileError(reader->adapter.source, errnum);
    }
    reader->stream = NULL;
}

#endif
