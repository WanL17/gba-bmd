#ifndef INPUT_H
    #define INPUT_H

    #define EXIT_CRITIC 84
    #define TAB "   "

typedef enum cmd_enum_s {
    NO_CMD,
    HEADER,
    BUILD,
    EMU
} cmd_enum_t;

typedef enum options_enum_s {
    NO_OPT,
    DUMP,
    GEN
} options_enum_t;

#define HEADER_GEN_BINARY 0
#define HEADER_GEN_OUTPUT 1
#define HEADER_GEN_NAME 2
#define BUILD_ROM 3
#define BUILD_START 4
#define BUILD_FULLSCREEN 5

typedef struct header_input_args_s {
    char **filenames;
    int files_index;
    string gen_args[3];
    options_enum_t option;
} header_input_args_t;

typedef struct emu_input_args_s {
    string rom;
    bool fullscreen;
    bool start;
} emu_input_args_t;

typedef struct input_args_s {
    string build;
    emu_input_args_t emu;
    header_input_args_t header;
} input_args_t;

typedef struct input_s {
    error_t err;
    cmd_enum_t cmd;
    input_args_t args;
    char **argv;
    int index;
    bool help;
} input_t;

error_t new_error(char *output);
int get_input_build(input_t *input);
int parse_input(input_t *input);
void display_helper(input_t *input);
int input_error_handling(input_t *input, int ret);
void empty_input(input_t *input);
int get_options_header(input_t *input);
int get_input_emu(input_t *input);

#endif