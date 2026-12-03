#include "sdk.h"

static void execute_emu_command(string rom, string fullscreen, string start) {
    int status = EXIT_SUCCESS;
    pid_t pid = fork();
    if (pid == FAIL) {
        return;
    } else if (pid == 0) {
        status = execl("./ayydbg", "ayydbg", "--rom", rom, fullscreen, start, NULL);
        exit(EXIT_SUCCESS);
    } else {
        waitpid(pid, &status, 0);
    }
}

int launch_emulator(emu_input_args_t *emu) {
    bool found = false;
    DIR *dir = opendir(".");
    struct dirent *folder = readdir(dir);
    struct stat infos;
    for (; folder; folder = readdir(dir)) {
        if (stat(folder->d_name, &infos) == -1) continue;
        if (strcmp(folder->d_name, "ayydbg") == 0 && S_ISREG(infos.st_mode) && access(folder->d_name, X_OK) != FAIL) {
            found = true;
            break;
        }
    }
    closedir(dir);
    if (found == false) {
        print_error(new_error("no gba emulator found."));
        return EXIT_FAILURE;
    }
    execute_emu_command(emu->rom, emu->fullscreen == true ? "--fullscreen" : NULL, emu->start == true ? "--start" : NULL);
    return EXIT_SUCCESS;
}