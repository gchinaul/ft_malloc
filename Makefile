ifeq ($(HOSTTYPE),)
HOSTTYPE := $(shell uname -m)_$(shell uname -s)
endif

NAME = libft_malloc_$(HOSTTYPE).so
SYMLINK = libft_malloc.so

CC = gcc
CFLAGS = -Wall -Wextra -Werror -fPIC

SRC = \
	malloc.c \
	free.c \
	memory_size.c \
	calloc.c \
	realloc.c \
	show_memory.c

OBJ = $(SRC:.c=.o)

all: $(NAME)

$(NAME): $(OBJ)
	$(CC) -shared -o $(NAME) $(OBJ)
	ln -sf $(NAME) $(SYMLINK)

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

.PHONY: clean
clean:
	rm -f $(OBJ)

.PHONY: fclean
fclean: clean
	rm -f $(NAME) $(SYMLINK)

.PHONY: re
re: fclean all