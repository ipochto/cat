#include "inputs.h"

#include <string.h>

static FILE* OpenInputStream(int src, InputsSrc sources);

static InputState InitInputState(InputsSrc sources) {
    return (InputState){.sources = sources, .current_src = -1, .stream = NULL, .fault = false};
}

InputIterator InitInputIterator(InputsSrc sources) {
    return (InputIterator){.state = InitInputState(sources), .next = NextInput, .close = CloseInput};
}

InputState NextInput(InputState state) {
    const int input_count = state.sources.count == 0 ? 1 /* implicit stdin */ : state.sources.count;

    state = CloseInput(state);

    if (state.current_src < input_count) {
        ++state.current_src;
    }
    while (state.current_src < input_count && state.stream == NULL) {
        if ((state.stream = OpenInputStream(state.current_src, state.sources)) == NULL) {
            state.fault = true;
            ++state.current_src;
        }
    }
    return state;
}

static bool CloseStream(FILE* stream) { return (stream && stream != stdin) && fclose(stream) == EOF ? false : true; }

InputState CloseInput(InputState state) {
    if (!CloseStream(state.stream)) {
        perror(state.sources.paths[state.current_src]);
        state.fault = true;
    }
    state.stream = NULL;
    return state;
}

static FILE* OpenInputStream(int src, InputsSrc sources) {
    const bool is_stdin = sources.count == 0 || strcmp(sources.paths[src], "-") == 0;

    FILE* stream = is_stdin ? stdin : fopen(sources.paths[src], "r");
    if (!stream) {
        perror(sources.paths[src]);
    }
    return stream;
}
