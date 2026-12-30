#ifndef CONFIG_H
#define CONFIG_H

#include <stdbool.h>

#include "../sources/input_files.h"

typedef enum { kNumNone, kNumAll, kNumNonBlank } Numbering;

typedef struct {
    Numbering numbering;
    bool squeeze_blank;
    bool show_ends;
    bool show_tabs;
    bool show_nonprinting;
} Options;

typedef struct {
    Options options;
    Paths input_paths;
    bool failed;
} Config;

Config BuildConfig(int argc, char* argv[]);

#endif
