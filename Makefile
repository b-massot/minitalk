# **************************************************************************** #
#                                                                              #
#                                                          ::::::::            #
#    Makefile                                            :+:    :+:            #
#                                                       +:+                    #
#    By: bmassot <marvin@42.fr>                        +#+                     #
#                                                     +#+                      #
#    Created: 2026/01/15 13:56:56 by bmassot        #+#    #+#                 #
#    Updated: 2026/01/15 13:56:58 by bmassot        ########   odam.nl         #
#                                                                              #
# **************************************************************************** #

CC = cc
CFLAGS = -Wall -Wextra -Werror

LIBFT = libft/libft.a

NAME = server client

all: $(NAME)

bonus: server_bonus client_bonus

$(LIBFT):
	make -C libft

server: server.c $(LIBFT)
	$(CC) $(CFLAGS) server.c -Llibft -lft -o server

client: client.c $(LIBFT)
	$(CC) $(CFLAGS) client.c -Llibft -lft -o client

server_bonus: server_bonus.c $(LIBFT)
	$(CC) $(CFLAGS) server_bonus.c -Llibft -lft -o server_bonus

client_bonus: client_bonus.c $(LIBFT)
	$(CC) $(CFLAGS) client_bonus.c -Llibft -lft -o client_bonus

clean:
	make clean -C libft

fclean: clean
	make fclean -C libft
	rm -f server client server_bonus client_bonus

re: fclean all

.PHONY: all clean fclean re bonus
