#ifndef CONFIG_H
#define CONFIG_H

#include <stdbool.h>

#include "inputs.h"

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
    InputsSrc inputs;
    bool failed;
} Config;

Config BuildConfig(int argc, char* argv[]);

#endif
