NAME = philo

SRC_DIR	= src/
OBJ_DIR	= obj/
INC_DIR	= includes/

SRCS = $(wildcard $(SRC_DIR)*.c)

OBJS	= $(SRCS:$(SRC_DIR)%.c=$(OBJ_DIR)%.o)

CC = cc
CFLAGS = -Wall -Wextra -Werror -pthread
INCLUDES = -I $(INC_DIR)

all: $(NAME)

$(NAME): $(OBJS)
		$(CC) $(CFLAGS) $(OBJS) -o $(NAME)

$(OBJ_DIR)%.o: $(SRC_DIR)%.c
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) $(INCLUDES) -c $< -o $@

clean:
	@rm -rf $(OBJ_DIR)

fclean: clean
	@rm -f $(NAME)

re: fclean all

.PHONY: all re clean fclean
