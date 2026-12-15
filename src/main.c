#include "config.h"

#define RESULT_OK 0
#define RESULT_ERROR 1

int main(int argc, char* argv[]) {
    const Config config = BuildConfig(argc, argv);

    return !config.failed ? RESULT_OK : RESULT_ERROR;
}
