#include "sdk.h"

static void execute_build_command(char **command, int *status) {
    pid_t pid = fork();
    if (pid == FAIL) {
        return;
    } else if (pid == 0) {
        (*status) = execv(command[0], command);
        exit(EXIT_SUCCESS);
    } else {
        waitpid(pid, status, 0);
    }
}

int build_rom(string build) {
    string elf = strmerge(build, ".elf");
    if (!elf) {
        print_error(new_error("failed to build."));
        return EXIT_FAILURE;
    }
    int status = EXIT_SUCCESS;
    execute_build_command((char*[]){"/usr/bin/arm-none-eabi-gcc", "-mcpu=arm7tdmi", "-mlittle-endian", "-nostdlib", "-T", "gba.ld", "-o", elf, "bootstrap.S", NULL}, &status);
    if (status != EXIT_SUCCESS) {
        print_error(new_error("build failed."));
        return EXIT_FAILURE;
    }
    printf("%s file has been created.\n", elf);
    string bin = strmerge(build, ".bin");
    if (!bin) {
        print_error(new_error("failed to build."));
        return EXIT_FAILURE;
    }
    execute_build_command((char*[]){"/usr/bin/arm-none-eabi-objcopy", "-O", "binary", elf, bin, NULL}, &status);
    if (status != EXIT_SUCCESS) {
        print_error(new_error("build failed."));
        return EXIT_FAILURE;
    }
    printf("%s file has been created.\n", bin);
    string output = strmerge(build, ".gba");
    if (!output) {
        print_error(new_error("failed to build."));
        return EXIT_FAILURE;
    }
    string gen[3] = {bin, output, build};
    if (header_gen(gen) != EXIT_SUCCESS) return EXIT_FAILURE;
    printf("build successful, %s has been created.\n", output);
    if (remove_file(bin) == EXIT_FAILURE) EXIT_FAILURE;
    if (remove_file(elf) == EXIT_FAILURE) EXIT_FAILURE;
    free(elf);
    free(bin);
    free(output);
    return EXIT_SUCCESS;
}