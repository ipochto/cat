#include "files.h"

#include <stdio.h>
#include <string.h>

static bool IterateFile(FilesIterState* state);
static void CloseFile(FilesIterState* state);
static FILE* OpenFile(Paths paths, int index);

FilesIterator InputFiles(Paths paths) {
    return (FilesIterator){
        .state = (FilesIterState){.sources = paths, .current_src = -1, .stream = NULL, .fault = false},
        .next = IterateFile,
        .force_close = CloseFile};
}

bool NextFile(FilesIterator* files) { return files->next(&files->state); }
void ForceCloseCurrentFile(FilesIterator* files) { files->force_close(&files->state); }

static bool IterateFile(FilesIterState* state) {
    const int input_count = state->sources.count == 0 ? 1 /* implicit stdin */ : state->sources.count;

    state->stream = state->current_src != -1 ? CloseFile(state), NULL : NULL;
    state->current_src += state->current_src < input_count ? 1 : 0;

    while (state->current_src < input_count && state->stream == NULL) {
        if ((state->stream = OpenFile(state->sources, state->current_src)) == NULL) {
            state->fault = true;
            ++state->current_src;
        }
    }
    return state->stream != NULL;
}

static bool CloseStream(FILE* stream) { return (stream && stream != stdin) && fclose(stream) == EOF ? false : true; }

static void CloseFile(FilesIterState* state) {
    if (!CloseStream(state->stream)) {
        perror(state->sources.paths[state->current_src]);
        state->fault = true;
    }
    state->stream = NULL;
}

static FILE* OpenFile(Paths paths, int index) {
    const bool is_stdin = paths.count == 0 || strcmp(paths.paths[index], "-") == 0;

    FILE* stream = is_stdin ? stdin : fopen(paths.paths[index], "r");
    if (!stream) {
        perror(paths.paths[index]);
    }
    return stream;
}
