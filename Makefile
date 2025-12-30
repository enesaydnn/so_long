NAME = so_long
SRC = string_utils.c \
	   split_utils.c \
	   map_utils.c \
	   map_init.c \
	   flood_fill.c \
	   main.c \
	   graphics.c \
	   move.c

OBJ = $(SRC:.c=.o)
CC = cc
CFLAGS = -Wall -Wextra -Werror -I./minilibx-linux
RM = rm -f
MLX_DIR     = ./minilibx-linux
MLX_LNK     = -L$(MLX_DIR) -lmlx -lXext -lX11 -lm -lbsd

all: $(NAME)

$(NAME): $(OBJ)
	@make -C $(MLX_DIR)
	$(CC) $(OBJ) $(MLX_LNK) -o $(NAME)

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	$(RM) $(OBJ)
	@make -C $(MLX_DIR) clean

fclean: clean
	$(RM) $(NAME)

re: fclean all

.PHONY: all clean fclean re