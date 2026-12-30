#ifndef ARGS_PARSER_H
#define ARGS_PARSER_H

#include <stdbool.h>
#include <stdint.h>

typedef uint32_t OptionFlag;

enum OptionFlags {
    kFlagNumber = 1u << 0,
    kFlagNumberNonBlank = 1u << 1,
    kFlagSqueezeBlank = 1u << 2,
    kFlagShowEnds = 1u << 3,
    kFlagShowTabs = 1u << 4,
    kFlagShowNonPrinting = 1u << 5
};

typedef struct {
    bool failed;
    OptionFlag option_flags;
    int first_remaining_arg;
} OptionsParseResult;

OptionsParseResult ParseOptions(int argc, char* argv[]);

#endif
