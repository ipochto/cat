#include "input_files.h"

#include <assert.h>
#include <errno.h>
#include <stdalign.h>
#include <string.h>

#include "../core/allocator.h"
#include "../core/error.h"

typedef struct {
    Paths sources;
    int current_src;

    FILE* stream;

    const PipelineContext* env;
} InputFilesState;

static const void* InputFilesNext(void* ctx);
static bool InputFilesClose(void* state);
static FILE* OpenFile(Paths paths, int index);
static void ReportCurrentFileError(const InputFilesState* state, int errnum);

Iterator InputFiles(Paths paths, const PipelineContext* env) {
    Iterator iter = {0};

    InputFilesState* state = Allocate(&env->allocator, sizeof(InputFilesState), alignof(InputFilesState));
    if (state) {
        *state = (InputFilesState){.sources = paths, .current_src = -1, .stream = NULL, .env = env};
        iter = (Iterator){
            .ctx = state, .elem_type = kElemFile, .next = InputFilesNext, .close = InputFilesClose, .env = env};
    } else {
        Report(&env->reporter, "InputFilesState", ENOMEM);
    }
    return iter;
}

static inline int InputCount(const InputFilesState* state) {
    return state->sources.count == 0 ? 1 /* implicit stdin */ : state->sources.count;
}

static const void* InputFilesNext(void* ctx) {
    InputFilesState* state = ctx;

    const int input_count = InputCount(state);

    state->stream = state->current_src != -1 ? InputFilesClose(state), NULL : NULL;
    state->current_src += state->current_src < input_count ? 1 : 0;

    while (state->current_src < input_count && state->stream == NULL) {
        state->stream = OpenFile(state->sources, state->current_src);
        if (!state->stream) {
            ReportCurrentFileError(state, errno);
            ++state->current_src;
        }
    }
    return state->stream ? &state->stream : NULL;
}

static bool CloseStream(FILE* stream) { return !stream || stream == stdin || fclose(stream) == 0; }

static bool InputFilesClose(void* ctx) {
    InputFilesState* state = ctx;

    const bool result_ok = CloseStream(state->stream);

    if (!result_ok) {
        ReportCurrentFileError(state, errno);
    }
    state->stream = NULL;
    return result_ok;
}

static FILE* OpenFile(Paths paths, int index) {
    const bool is_stdin = paths.count == 0 || strcmp(paths.paths[index], "-") == 0;

    FILE* stream = is_stdin ? stdin : fopen(paths.paths[index], "r");
    return stream;
}

static inline bool HasCurrentSource(const InputFilesState* state) {
    return state->current_src >= 0 && state->current_src < InputCount(state);
}
static void ReportCurrentFileError(const InputFilesState* state, int errnum) {
    assert(HasCurrentSource(state));

    Report(&state->env->reporter, state->sources.count == 0 ? "-" : state->sources.paths[state->current_src], errnum);
}

static inline bool IsInputFilesIterator(const Iterator* iter) {
    return iter->next == InputFilesNext && iter->elem_type == kElemFile;
}

void ReportFileError(const Iterator* iter, int errnum) {
    assert(IsInputFilesIterator(iter));

    const InputFilesState* state = iter->ctx;
    assert(state->stream != NULL);

    ReportCurrentFileError(state, errnum);
}
