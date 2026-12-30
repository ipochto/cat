#include "input_files.h"

#include <assert.h>
#include <errno.h>
#include <stdalign.h>
#include <string.h>

#include "../core/allocator.h"
#include "../core/error.h"

typedef struct {
    Iterator base;

    Paths sources;
    int current_src;

    FILE* stream;
} InputFilesIterator;

static const void* InputFilesNext(Iterator* iter);
static bool InputFilesClose(Iterator* iter);
static FILE* OpenFile(Paths paths, int index);
static void ReportCurrentFileError(const InputFilesIterator* self, int errnum);

static inline const InputFilesIterator* AsConstInputFilesIterator(const Iterator* iter) {
    assert(iter && iter->next == InputFilesNext && iter->elem_type == kElemFile);
    return (const InputFilesIterator*)iter;
}

static inline InputFilesIterator* AsInputFilesIterator(Iterator* iter) {
    assert(iter && iter->next == InputFilesNext && iter->elem_type == kElemFile);
    return (InputFilesIterator*)iter;
}

Iterator* InputFiles(Paths paths, const PipelineContext* env) {
    InputFilesIterator* self = Allocate(&env->allocator, sizeof(InputFilesIterator), alignof(InputFilesIterator));
    if (self) {
        *self = (InputFilesIterator){
            .base = {.elem_type = kElemFile, .next = InputFilesNext, .close = InputFilesClose, .env = env},
            .sources = paths,
            .current_src = -1,
        };
    } else {
        Report(&env->reporter, "InputFilesIterator", ENOMEM);
    }
    return self ? &self->base : NULL;
}

static inline int InputCount(const InputFilesIterator* self) {
    return self->sources.count == 0 ? 1 /* implicit stdin */ : self->sources.count;
}

static const void* InputFilesNext(Iterator* iter) {
    InputFilesIterator* self = AsInputFilesIterator(iter);

    const int input_count = InputCount(self);

    InputFilesClose(iter);
    self->current_src += self->current_src < input_count ? 1 : 0;

    while (self->current_src < input_count && self->stream == NULL) {
        self->stream = OpenFile(self->sources, self->current_src);
        if (!self->stream) {
            ReportCurrentFileError(self, errno);
            ++self->current_src;
        }
    }
    return self->stream ? &self->stream : NULL;
}

static bool CloseStream(FILE* stream) { return !stream || stream == stdin || fclose(stream) == 0; }

static bool InputFilesClose(Iterator* iter) {
    InputFilesIterator* self = AsInputFilesIterator(iter);

    const bool result_ok = CloseStream(self->stream);

    if (!result_ok) {
        ReportCurrentFileError(self, errno);
    }
    self->stream = NULL;
    return result_ok;
}

static FILE* OpenFile(Paths paths, int index) {
    const bool is_stdin = paths.count == 0 || strcmp(paths.paths[index], "-") == 0;

    FILE* stream = is_stdin ? stdin : fopen(paths.paths[index], "r");
    return stream;
}

static void ReportCurrentFileError(const InputFilesIterator* self, int errnum) {
    assert(self->current_src >= 0 && self->current_src < InputCount(self));
    const char* path = self->sources.count == 0 ? "-" : self->sources.paths[self->current_src];
    Report(&self->base.env->reporter, path, errnum);
}

void ReportFileError(const Iterator* iter, int errnum) {
    const InputFilesIterator* self = AsConstInputFilesIterator(iter);
    assert(self->stream != NULL);

    ReportCurrentFileError(self, errnum);
}
