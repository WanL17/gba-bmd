#include "sdk.h"

int strlength(string str) {
    if (!str) return 0;
    int len = 0;
    while (str[len]) len++;
    return len;
}

char lowercase_to_uppercase(char c) {
    if (c >= 'a' && c <= 'z')
        c -= 32;
    return c;
}

int str_is_file(string str) {
    if (!str) return EXIT_FAILURE;
    int fd = open(str, O_RDONLY);
    if (fd < 0) return EXIT_FAILURE;
    close(fd);
    struct stat infos;
    if (stat(str, &infos) == -1) return EXIT_FAILURE;
    if (!S_ISREG(infos.st_mode)) return EXIT_FAILURE;
    return EXIT_SUCCESS;
}

string strmerge(string str1, string str2) {
    if (!str1 && !str2) return NULL;
    int len = strlength(str1) + strlength(str2);
    if (len == 0) return NULL;
    string dest = malloc(sizeof(char) * (len + 1));
    if (!dest) return NULL;
    int i = 0;
    for (; str1[i]; i++) dest[i] = str1[i];
    for (int j = 0; str2[j]; j++) {
        dest[i] = str2[j];
        i++;
    }
    dest[i] = 0;
    return dest;
}