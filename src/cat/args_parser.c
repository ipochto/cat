#include "args_parser.h"

#include <getopt.h>
#include <stddef.h>

#define OPTION_TABLE_SIZE 256

static OptionFlag FlagsForOption(int option) {
    static const OptionFlag kOptionFlags[OPTION_TABLE_SIZE] = {['n'] = kFlagNumber,
                                                               ['b'] = kFlagNumberNonBlank,
                                                               ['s'] = kFlagSqueezeBlank,
                                                               ['E'] = kFlagShowEnds,
                                                               ['T'] = kFlagShowTabs,
                                                               ['v'] = kFlagShowNonPrinting,
                                                               ['e'] = kFlagShowEnds | kFlagShowNonPrinting,
                                                               ['t'] = kFlagShowTabs | kFlagShowNonPrinting};
    return (OptionFlag)option < OPTION_TABLE_SIZE ? kOptionFlags[option] : 0;
}

static const struct option* LongOptions(void) {
    static const struct option kLongOptions[] = {{"number", no_argument, NULL, 'n'},
                                                 {"number-nonblank", no_argument, NULL, 'b'},
                                                 {"squeeze-blank", no_argument, NULL, 's'},
                                                 {0}};
    return kLongOptions;
}

static const char* ShortOptions(void);

OptionsParseResult ParseOptions(int argc, char* argv[]) {
    OptionsParseResult result = {0};
    int option_code = 0;
    while ((option_code = getopt_long(argc, argv, ShortOptions(), LongOptions(), NULL)) != -1 && option_code != '?') {
        result.option_flags |= FlagsForOption(option_code);
    }
    result.failed = option_code == '?';
    result.first_remaining_arg = optind;
    return result;
}

static const char* ShortOptions(void) {
    static char options_list[OPTION_TABLE_SIZE + 1] = {0};
    if (!options_list[0]) {
        for (size_t opt = 0, pos = 0; opt < OPTION_TABLE_SIZE; ++opt) {
            if (FlagsForOption(opt)) {
                options_list[pos++] = (char)opt;
            }
        }
    }
    return options_list;
}
