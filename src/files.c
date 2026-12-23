#include "files.h"

#include <errno.h>
#include <stdio.h>
#include <string.h>

static bool IterateFile(FilesIterState* state);
static bool CloseFile(FilesIterState* state);
static FILE* OpenFile(Paths paths, int index);

FilesIterator InputFiles(Paths paths, ErrorReporter reporter) {
    return (FilesIterator){
        .state = (FilesIterState){.sources = paths, .current_src = -1, .stream = NULL, .reporter = reporter},
        .next = IterateFile,
        .force_close = CloseFile};
}

bool NextFile(FilesIterator* files) { return files->next(&files->state); }
bool ForceCloseCurrentFile(FilesIterator* files) { return files->force_close(&files->state); }
static void ReportFileError(const FilesIterState* state, int errnum);

static bool IterateFile(FilesIterState* state) {
    const int input_count = state->sources.count == 0 ? 1 /* implicit stdin */ : state->sources.count;

    state->stream = state->current_src != -1 ? CloseFile(state), NULL : NULL;
    state->current_src += state->current_src < input_count ? 1 : 0;

    while (state->current_src < input_count && state->stream == NULL) {
        if ((state->stream = OpenFile(state->sources, state->current_src)) == NULL) {
            ReportFileError(state, errno);
            ++state->current_src;
        }
    }
    return state->stream != NULL;
}

static bool CloseStream(FILE* stream) { return (stream && stream != stdin) && fclose(stream) == EOF ? false : true; }

static bool CloseFile(FilesIterState* state) {
    const bool fault = !CloseStream(state->stream);
    if (fault) {
        ReportFileError(state, errno);
    }
    state->stream = NULL;
    return !fault;
}

static FILE* OpenFile(Paths paths, int index) {
    const bool is_stdin = paths.count == 0 || strcmp(paths.paths[index], "-") == 0;

    FILE* stream = is_stdin ? stdin : fopen(paths.paths[index], "r");
    return stream;
}

static void ReportFileError(const FilesIterState* state, int errnum) {
    const char* operand = state->sources.count == 0 ? "-" : state->sources.paths[state->current_src];

    state->reporter.report(state->reporter.context, operand, errnum);
}

void ReportCurrentFileError(const FilesIterator* files, int errnum) { ReportFileError(&files->state, errnum); }
