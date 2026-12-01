#include "sdk.h"

int input_error_handling_build(input_t *input) {
    if (!input->args.build) return EXIT_FAILURE;
    return EXIT_SUCCESS;
}

int input_error_handling_emu(input_t *input) {
    if (!input->args.emu.rom) {
        input->err = new_error("rom flag is needed for emulation.");
        return EXIT_FAILURE;
    }
    return EXIT_SUCCESS;
}

int input_error_handling_header(input_t *input) {
    switch (input->args.header.option) {
        case GEN:
            if (!input->args.header.gen_args[HEADER_GEN_OUTPUT] ||
                str_is_file(input->args.header.gen_args[HEADER_GEN_BINARY]) == EXIT_FAILURE)
                return EXIT_FAILURE;
            break;
        case DUMP:
            if (!input->args.header.filenames) return EXIT_FAILURE;
            for (int i = 0; i < word_array_len(input->args.header.filenames); i++) {
                if (str_is_file(input->args.header.filenames[i]) == EXIT_FAILURE)
                    return EXIT_FAILURE;
            }
            break;
    }
    return EXIT_SUCCESS;
}

int input_error_handling(input_t *input, int ret)
{
    if (ret != EXIT_SUCCESS) return EXIT_FAILURE;
    if (input->help == true) return EXIT_SUCCESS;
    switch (input->cmd) {
        case EMU:
            return input_error_handling_emu(input);
        case HEADER:
            return input_error_handling_header(input);
        case BUILD:
            return input_error_handling_build(input);
    }
    return EXIT_FAILURE;
}
