#include "config.h"
#include "error.h"
#include "files.h"
#include "io.h"

#define RESULT_OK 0
#define RESULT_ERROR 1

bool RunCat(Config config);
bool ForEach(Source*, Sink*);

int main(int argc, char* argv[]) {
    const Config config = BuildConfig(argc, argv);
    return !config.failed && RunCat(config) ? RESULT_OK : RESULT_ERROR;
}

bool RunCat(Config config) {
    ErrorReportContext errors = {.app_name = "cat", .stream = stderr, .had_error = false};
    const ErrorReporter reporter = MakeErrorReporter(&errors);

    Source source = MakeSource(InputFiles(config.input_paths, reporter), BlockReader);

    Sink sink = SinkStream(stdout, reporter);

    const bool result_ok = ForEach(&source, &sink) && Flush(&sink);
    CloseInput(&source);

    return result_ok && !errors.had_error;
}

bool ForEach(Source* source, Sink* sink) {
    for (ByteSpan block = Pull(source); block.size != 0; block = Pull(source)) {
        if (!Push(sink, block)) {
            return false;
        }
    }
    return true;
}
