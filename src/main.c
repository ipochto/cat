#include "config.h"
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
    bool result_ok = true;

    Source source = MakeSource(InputFiles(config.input_paths), BlockReader);

    Sink sink = SinkStream(stdout);

    if (ForEach(&source, &sink)) {
        result_ok = Flush(&sink);
    } else {
        source.close(&source.state);
        result_ok = false;
    }
    if (source.state.fault) {
        result_ok = false;
    }
    return result_ok;
}

bool ForEach(Source* source, Sink* sink) {
    for (ByteSpan block = Pull(source); block.size != 0; block = Pull(source)) {
        if (!Push(sink, block)) {
            return false;
        }
    }
    return true;
}
