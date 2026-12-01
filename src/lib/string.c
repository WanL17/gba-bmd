#include "sdk.h"

char lowercase_to_uppercase(char c) {
    if (c >= 'a' && c <= 'z')
        c -= 32;
    return c;
}

int str_is_file(string str) {
    if (!str) return EXIT_FAILURE;
    int fd = open(str, O_RDONLY);
    if (fd < 0) return EXIT_FAILURE;
    print("oui");
    close(fd);
    struct stat infos;
    if (stat(str, &infos) == -1) return EXIT_FAILURE;
    if (!S_ISREG(infos.st_mode)) return EXIT_FAILURE;
    return EXIT_SUCCESS;
}