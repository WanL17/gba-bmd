#include "sdk.h"

int get_input_build(input_t *input) {
    if (input->argv[input->index + 1]) {
        input->err = new_error("too much args for build.");
        return EXIT_FAILURE;
    }
    if (strcmp(input->argv[input->index], "--help") == 0) {
        input->help = true;
        return EXIT_SUCCESS;
    }
    input->args.build = strdup(input->argv[input->index]);
    if (!input->args.build) {
        input->err = new_error("memory error.");
        return EXIT_FAILURE;
    }
    return EXIT_SUCCESS;
}