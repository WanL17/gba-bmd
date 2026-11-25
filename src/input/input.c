#include "sdk.h"

void empty_input(input_t *input) {
    if (input->args.build) free(input->args.build);
    if (input->args.emu.rom) free(input->args.emu.rom);
    if (input->args.header.filenames) free_word_array(input->args.header.filenames);
    for (int i = 0; i < 3; i++) {
        if (input->args.header.gen_args)
            free(input->args.header.gen_args[i]);
    }
}

int get_input_command(input_t *input, string command) {
    if (strcmp(command, "header") == 0) {
        input->cmd = HEADER;
        return EXIT_SUCCESS;
    } else if (strcmp(command, "build") == 0) {
        input->cmd = BUILD;
        return EXIT_SUCCESS;
    } else if (strcmp(command, "emu") == 0) {
        input->cmd = EMU;
        return EXIT_SUCCESS;
    }
    input->cmd = NO_CMD;
    return EXIT_FAILURE;
}

int parse_input(input_t *input) {
    if (word_array_len(input->argv) <= 2) {
        input->err = new_error("not enough arguments.");
        return EXIT_FAILURE;
    }
    input->index = 2;
    if (get_input_command(input, input->argv[1]) == EXIT_FAILURE || input->cmd == NO_CMD) {
        input->err = new_error("invalid command given");
        return EXIT_FAILURE;
    }
    int ret = EXIT_FAILURE;
    switch (input->cmd) {
        case HEADER :
            ret = get_options_header(input);
            break;
        case BUILD :
            ret = get_input_build(input);
            break;
        case EMU :
            ret = get_input_emu(input);
    }
    return input_error_handling(input, ret);
}