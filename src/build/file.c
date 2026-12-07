#include "sdk.h"

int remove_file(string filename) {
    if (remove(filename) == FAIL) {
        print_error(new_error("failed to remove file build files."));
        return EXIT_FAILURE;
    }
    return EXIT_SUCCESS;
}