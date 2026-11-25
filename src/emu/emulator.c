#include "sdk.h"

int launch_emulator(emu_input_args_t *emu) {
    if (execl("ls", NULL) == FAIL) return EXIT_FAILURE;
    printf("hello\n");
    return EXIT_SUCCESS;
}