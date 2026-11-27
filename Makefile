NAME    = arborescence

CC      = gcc
CFLAGS  = -Wall -Wextra -Werror

SRCS    = main.c \
          parser_arborescence.c \
          compter_fichiers.c \
          profondeur_max.c \
          taille_totale.c \
          afficher_arbre.c \
          liberer_arbre.c

OBJS    = $(SRCS:.c=.o)

all: $(NAME)

$(NAME): $(OBJS)
	$(CC) $(CFLAGS) -o $(NAME) $(OBJS)

%.o: %.c arborescence.h
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJS)

fclean: clean
	rm -f $(NAME)

re: fclean all

.PHONY: all clean fclean re
