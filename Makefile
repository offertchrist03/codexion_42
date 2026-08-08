# **************************************************************************** #
#                                                                              #
#                                                          :::      ::::::::   #
#   Makefile                                             :+:      :+:    :+:   #
#                                                      +:+ +:+         +:+     #
#   By: christoffert <christoffert@student.42antanana+#+  +:+       +#+        #
#                                                  +#+#+#+#+#+   +#+           #
#   Created: 0026/06/04 16:18:14 by #                   #+#    #+#             #
#   Updated: 2026/08/08 12:31:11 by christoffert       ###   ########.fr       #
#                                                                              #
# **************************************************************************** #

NAME=	codexion

CC=		cc -pthread -fsanitize=thread
FLAGS=	-Wall -Wextra -Werror
RM=		rm -rf

SRCS= \
./main.c \
./heap/deadlock.c \
./heap/heap.c \
./init_cleanup/cleanup.c \
./init_cleanup/init.c \
./log/log_test.c \
./log/log.c \
./sim/thread.c \
./sim/monitor.c \
./sim/setter_getter.c \
./coder/action.c \
./coder/coder_helper.c \
./coder/routine.c \
./dongle/dongle_helper.c \
./dongle/lock_dongles.c \
./parser/parser.c \
./parser/parser_utils.c \
./utils/utils.c \
./utils/time.c

OBJS=	$(SRCS:.c=.o)

%.o:	%.c
	$(CC) $(FLAGS) -c $< -o $@

all:	$(NAME)

$(NAME):	$(OBJS)
	$(CC) $(FLAGS) $(OBJS) -o $(NAME)

clean:
	$(RM) $(OBJS)

fclean:	clean
	$(RM) $(NAME)

re :	fclean all

.PHONY:	all clean fclean re
