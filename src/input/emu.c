#include "sdk.h"

int get_args_emu(input_t *input, string arg, string next_arg) {
    if (strcmp("--help", arg) == 0 && !next_arg) {
        input->help = true;
        return EXIT_SUCCESS;
    }
    if (strcmp("--rom", arg) == 0 || strcmp("-r", arg) == 0) {
        if (str_is_file(next_arg) == EXIT_FAILURE) {
            input->err = new_error("rom arg is invalid.");
            return EXIT_FAILURE;
        }
        input->args.emu.rom = strdup(next_arg);
        if (str_is_file(next_arg) == EXIT_FAILURE) return EXIT_FAILURE;
        input->index++;
        return EXIT_SUCCESS;
    } else if (strcmp("--start", arg) == 0 || strcmp("-s", arg) == 0) {
        input->args.emu.start = true;
        return EXIT_SUCCESS;
    } else if (strcmp("--fullscreen", arg) == 0 || strcmp("-f", arg) == 0) {
        input->args.emu.fullscreen = true;
        return EXIT_SUCCESS;
    }
    input->err = new_error("invalid arg for emulator.");
    return EXIT_FAILURE;
}

int get_input_emu(input_t *input) {
    for (; input->argv[input->index]; input->index++) {
        if (get_args_emu(input, input->argv[input->index], input->argv[input->index + 1]) == EXIT_FAILURE)
            return EXIT_FAILURE;
    }
    return EXIT_SUCCESS;
}