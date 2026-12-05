CC = cc

CFLAGS = -Wall -Werror -Wextra

NAME = codexion

SRC = #file to compile gaoe here

OBJ = $(SRC:.c=.o)

RM = rm -f

all: $(NAME)

%.o : %.c
	$(CC) $(CFLAGS) -c $< -o $@
	
$(NAME): $(OBJ)
	ar src $(NAME) $(OBJ)

clean:
	$(RM) $(OBJ)

fclean: clean
	$(RM) $(NAME)

re: fclean all

.PHONY : re all fclean clean