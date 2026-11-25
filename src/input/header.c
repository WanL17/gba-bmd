#include "sdk.h"

int check_file(input_t *input, string filename) {
    if (!strstr(filename, ".gba")) {
        if (input->err.er == false)
            input->err = new_error("invalid input given.");
        return EXIT_FAILURE;
    }
    struct stat infos;
    if (stat(filename, &infos) == FAIL) {
        input->err = new_error("rom file not found.");
        return EXIT_FAILURE;
    }
    if (!S_ISREG(infos.st_mode)) {
        input->err = new_error("given input is not a file.");
        return EXIT_FAILURE;
    }
    input->args.header.filenames = realloc(input->args.header.filenames, sizeof(string) * (input->args.header.files_index + 2));
    if (!input->args.header.filenames) {
        input->err = new_error("memory error while parsing input.");
        return EXIT_FAILURE;
    }
    input->args.header.filenames[input->args.header.files_index] = strdup(filename);
    input->args.header.files_index++;
    input->args.header.filenames[input->args.header.files_index] = NULL;
    return EXIT_SUCCESS;
}

static int is_input_stored(input_t *input, string str) {
    if (!str) {
        input->err = new_error("invalid input for gen header.");
        return EXIT_FAILURE;
    }
    input->index++;
    return EXIT_SUCCESS;
}

static int get_args_header_gen(input_t *input, string arg, string next_arg) {
    if (strcmp(arg, "--help") == 0) {
        input->help = true;
        return EXIT_SUCCESS;
    }
    if (!next_arg) {
        input->err = new_error("invalid arg given for header.");
        return EXIT_FAILURE;
    }
    if (strcmp(arg, "--binary") == 0 || strcmp(arg, "-b") == 0) {
        input->args.header.gen_args[HEADER_GEN_BINARY] = strdup(next_arg);
        return is_input_stored(input, input->args.header.gen_args[HEADER_GEN_BINARY]);
    } else if (strcmp(arg, "--output") == 0 || strcmp(arg, "-o") == 0) {
        input->args.header.gen_args[HEADER_GEN_OUTPUT] = strdup(next_arg);
        return is_input_stored(input, input->args.header.gen_args[HEADER_GEN_OUTPUT]);
    } else if (strcmp(arg, "--name") == 0 || strcmp(arg, "-n") == 0) {
        input->args.header.gen_args[HEADER_GEN_NAME] = strdup(next_arg);
        return is_input_stored(input, input->args.header.gen_args[HEADER_GEN_NAME]);
    }
    input->err = new_error("invalid arg given for header.");
    return EXIT_FAILURE;
}

int get_input_header_gen(input_t *input) {
    for (; input->argv[input->index]; input->index++) {
        if (get_args_header_gen(input, input->argv[input->index], input->argv[input->index + 1]) == EXIT_FAILURE)
            return EXIT_FAILURE;
    }
    if (!input->args.header.gen_args[HEADER_GEN_NAME])
        input->args.header.gen_args[HEADER_GEN_NAME] = strdup("filename");
    return EXIT_SUCCESS;
}

int get_args_header_dump(input_t *input) {
    if (strcmp("--help", input->argv[input->index]) == 0 && !input->argv[input->index + 1]) {
        input->help = true;
        return EXIT_SUCCESS;
    }
    for (; input->argv[input->index]; input->index++) {
        if (check_file(input, input->argv[input->index]) == EXIT_FAILURE) {
            return EXIT_FAILURE;
        }
    }
    return EXIT_SUCCESS;
}

int get_options_header(input_t *input) {
    string option = input->argv[input->index];
    input->index++;
    if (!input->argv[input->index]) {
        input->err = new_error("invalid option given for header.");
        return EXIT_FAILURE;
    }
    if (strcmp(option, "gen") == 0) {
        input->args.header.option = GEN;
    } else if (strcmp(option, "dump") == 0) {
        input->args.header.option = DUMP;
    }
    switch (input->args.header.option) {
        case GEN:
            return get_input_header_gen(input);
        case DUMP:
            return get_args_header_dump(input);
        default:
            break;
    }
    input->err = new_error("invalid option given for header.");
    return EXIT_FAILURE;
}