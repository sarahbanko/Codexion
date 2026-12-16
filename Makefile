NAME = codexion

CC = cc
CFLAGS = -Wall -Wextra -Werror -pthread
CPPFLAGS = -Iinclude

SRCS = main.c \
	src/parser.c \
	src/codexion.c \
	src/init.c \
	src/cleanup.c \
	src/dongle.c \
	src/time.c \
	src/heap.c

OBJS = $(SRCS:.c=.o)
HEADERS = include/parser.h include/codexion.h

all: $(NAME)

$(NAME): $(OBJS)
	$(CC) $(CFLAGS) $(OBJS) -o $(NAME)

%.o: %.c $(HEADERS)
	$(CC) $(CFLAGS) $(CPPFLAGS) -c $< -o $@

clean:
	rm -f $(OBJS)

fclean: clean
	rm -f $(NAME)

re: fclean all

.PHONY: all clean fclean re