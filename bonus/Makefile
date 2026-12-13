CC = gcc
CFLAGS = -Wall -Wextra -Werror

SERVER_SRC = server_bonus.c
CLIENT_SRC = client_bonus.c

SERVER_OBJ = $(SERVER_SRC:.c=.o)
CLIENT_OBJ = $(CLIENT_SRC:.c=.o)

LIBFT = printf/libftprintf.a

NAME_SERVER = server
NAME_CLIENT = client

all: $(NAME_SERVER) $(NAME_CLIENT)

$(NAME_SERVER): $(SERVER_OBJ) $(LIBFT)
	$(CC) $(CFLAGS) -o $(NAME_SERVER) $(SERVER_OBJ) -Lprintf -lftprintf $(LDFLAGS)

$(NAME_CLIENT): $(CLIENT_OBJ) $(LIBFT)
	$(CC) $(CFLAGS) -o $(NAME_CLIENT) $(CLIENT_OBJ) -Lprintf -lftprintf $(LDFLAGS)

$(LIBFT):
	make -C printf

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(SERVER_OBJ) $(CLIENT_OBJ)
fclean: clean
	rm -f $(NAME_SERVER) $(NAME_CLIENT)
re: fclean all

.PHONY: all clean fclean re
