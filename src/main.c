#include "cat/config.h"
#include "core/allocator.h"
#include "core/for_each.h"
#include "core/pipeline_context.h"
#include "sinks/file_sink.h"
#include "sources/as_blocks.h"
#include "sources/input_files.h"

#define RESULT_OK 0
#define RESULT_ERROR 1

bool RunCat(Config config);

int main(int argc, char* argv[]) {
    const Config config = BuildConfig(argc, argv);
    return !config.failed && RunCat(config) ? RESULT_OK : RESULT_ERROR;
}

bool RunCat(Config config) {
    Arena arena = MakeArena(64 * 1024);  // FIXME: determine size
    ErrorReportContext errors = {.app_name = "cat", .stream = stderr, .had_error = false};

    PipelineContext env = {.allocator = MakeArenaAllocator(&arena), .reporter = MakeErrorReporter(&errors)};

    Iterator* source = AsBlocks(InputFiles(config.input_paths, &env));
    Sink* sink = FileSink(stdout, &env);

    const bool result_ok = ForEach(source, sink) && Flush(sink);
    const bool output_closed = CloseSink(sink);
    const bool input_closed = Close(source);
    ArenaDestroy(&arena);
    return result_ok && output_closed && input_closed && !errors.had_error;
}
