CC = cc

CFLAGS = -Wall -Werror -Wextra -pthread

NAME = codexion

SRC = main.c parsing.c utils.c init.c coder.c

OBJ = $(SRC:.c=.o)

RM = rm -f

all: $(NAME)

%.o: %.c codexion.h
	$(CC) $(CFLAGS) -c $< -o $@

$(NAME): $(OBJ)
	$(CC) $(CFLAGS) $(OBJ) -o $(NAME)

clean:
	$(RM) $(OBJ)

fclean: clean
	$(RM) $(NAME)

re: fclean all

.PHONY: re all fclean clean
