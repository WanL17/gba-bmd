CC      = gcc

CFLAGS 	= -Iinclude -g3

NAME    = sdk

SRC    	= src/sdk.c \
		  src/input/input.c \
		  src/input/error.c \
		  src/input/build.c \
		  src/input/emu.c \
		  src/input/header.c \
		  src/header/dump/dump.c \
		  src/header/dump/infos.c \
		  src/header/dump/display.c \
		  src/header/generator/gen.c \
		  src/header/generator/file.c \
		  src/build/build.c \
		  src/build/file.c \
		  src/emu/emulator.c \
		  src/lib/array.c \
		  src/lib/error.c \
		  src/lib/display.c \
		  src/lib/hexa.c \
		  src/lib/bits.c \
		  src/lib/string.c

OBJ     = $(SRC:.c=.o)

all: $(NAME)

$(NAME): $(OBJ)
	$(CC) $(OBJ) -o $(NAME)

clean:
	$(RM) $(OBJ)

fclean: clean
	$(RM) $(NAME)

re:	fclean all

main:
	arm-none-eabi-gcc -mcpu=arm7tdmi -c gba_main.c
	arm-none-eabi-objdump -j .text -D gba_main.o

.PHONY: all clean fclean re main