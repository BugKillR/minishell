NAME		= minishell

CC			= cc
CFLAGS		= -Wall -Wextra -Werror
LDFLAGS		= -lreadline

INCLUDES	= -I./ -I./include/Libft
LIBFT_DIR	= include/Libft
LIBFT		= $(LIBFT_DIR)/libft.a

SRCS		= main.c \
			  src/built_in/built_in.c \
			  src/executer/executer.c \
			  src/parser/parser.c \
			  src/signal/signal_handler.c \
			  src/tokenizer/tokenizer.c \
			  prompt.c

OBJS		= $(SRCS:.c=.o)

all: $(NAME)

$(LIBFT):
	$(MAKE) -C $(LIBFT_DIR)

$(NAME): $(LIBFT) $(OBJS)
	$(CC) $(CFLAGS) $(OBJS) $(LIBFT) $(LDFLAGS) -o $(NAME)

%.o: %.c
	$(CC) $(CFLAGS) $(INCLUDES) -c $< -o $@

clean:
	$(RM) $(OBJS)
	$(MAKE) -C $(LIBFT_DIR) clean

fclean: clean
	$(RM) $(NAME)
	$(MAKE) -C $(LIBFT_DIR) fclean

re: fclean all

.PHONY: all clean fclean re