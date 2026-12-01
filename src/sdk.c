#include "sdk.h"

static int sdk_header(header_input_args_t *header)
{
    switch (header->option) {
        case DUMP :
            for (int i = 0; header->filenames[i]; i++) {
                if (header_dump(header->filenames[i]) != EXIT_SUCCESS)
                    return EXIT_FAILURE;
            }
            return EXIT_SUCCESS;
        case GEN :
            if (header_gen(header->gen_args) != EXIT_SUCCESS)
                return EXIT_FAILURE;
            return EXIT_SUCCESS;
        default :
            break;
    }
    return EXIT_FAILURE;
}

static int sdk_emulator(input_t *input) {
    printf("emulator\n");
    return EXIT_SUCCESS;
}

int sdk(input_t *input)
{
    if (input->help == true) {
        display_helper(input);
        empty_input(input);
        return EXIT_SUCCESS;
    }
    int ret = EXIT_FAILURE;
    switch (input->cmd) {
        case HEADER :
            ret = sdk_header(&input->args.header);
            break;
        case BUILD :
            ret = build_rom(input->args.build);
            break;
        case EMU :
            ret = launch_emulator(&input->args.emu);
    }
    empty_input(input);
    return ret;
}

int main(int argc, char **argv)
{
    input_t input = {{0}, NO_CMD, {0}, argv, 0, false};
    if (parse_input(&input) != EXIT_SUCCESS || input.err.er == true) {
        printf("%s: "RED_COLOR"input error"WHITE_COLOR": %s\n", PROGRAM_NAME, input.err.output);
        empty_input(&input);
        return EXIT_FAILURE;
    }
    return sdk(&input);
}