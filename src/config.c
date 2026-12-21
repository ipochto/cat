#include "config.h"

#include "args_parser.h"

Config BuildConfig(int argc, char* argv[]) {
    const OptionsParseResult parsed = ParseOptions(argc, argv);
    Config config = {.failed = parsed.failed};
    if (!config.failed) {
        config.options = (Options){.numbering = parsed.option_flags & kFlagNumberNonBlank ? kNumNonBlank
                                                : parsed.option_flags & kFlagNumber       ? kNumAll
                                                                                          : kNumNone,
                                   .squeeze_blank = parsed.option_flags & kFlagSqueezeBlank,
                                   .show_ends = parsed.option_flags & kFlagShowEnds,
                                   .show_tabs = parsed.option_flags & kFlagShowTabs,
                                   .show_nonprinting = parsed.option_flags & kFlagShowNonPrinting};

        config.input_paths =
            (Paths){.count = argc - parsed.first_remaining_arg, .paths = &argv[parsed.first_remaining_arg]};
    }
    return config;
}
