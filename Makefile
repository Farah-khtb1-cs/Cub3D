# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: fel-khat <fel-khat@student.42.fr>          +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2025/12/29 14:44:25 by fel-khat          #+#    #+#              #
#    Updated: 2025/12/29 14:44:27 by fel-khat         ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

NAME		= cub3D

CC			= gcc
CFLAGS		= -Wall -Wextra -Werror -g
INCLUDES	= -I.
LIBS		= -lm

SRC_DIR		= src
OBJ_DIR		= obj
MLX_DIR		= minilibx-linux
MLX_LIB		= $(MLX_DIR)/libmlx.a

SRCS		= $(SRC_DIR)/main.c \
			  $(SRC_DIR)/map_parser.c \
			  $(SRC_DIR)/map_utils.c \
			  $(SRC_DIR)/map_reader.c \
			  $(SRC_DIR)/map_config.c \
			  $(SRC_DIR)/map_validate.c \
			  $(SRC_DIR)/map_validate1.c \
			  $(SRC_DIR)/raycasting.c \
			  $(SRC_DIR)/raycasting_init.c \
			  $(SRC_DIR)/raycasting_color.c \
			  $(SRC_DIR)/player.c \
			  $(SRC_DIR)/player_move.c \
			  $(SRC_DIR)/player_init.c \
			  $(SRC_DIR)/graphics.c \
			  $(SRC_DIR)/drawing.c \
			  $(SRC_DIR)/game_init.c \
			  $(SRC_DIR)/input.c \
			  $(SRC_DIR)/utils.c \
			  $(SRC_DIR)/texture_loader.c

OBJS		= $(SRCS:$(SRC_DIR)/%.c=$(OBJ_DIR)/%.o)

# Colors for output
GREEN		= \033[0;32m
YELLOW		= \033[0;33m
RED			= \033[0;31m
NC			= \033[0m

# Bonus files
BONUS_DIR		= src_bonus
BONUS_OBJS_DIR	= obj_bonus
BONUS_INCLUDES	= -I./include_bonus

BONUS_SRCS		= $(BONUS_DIR)/main.c \
				  $(BONUS_DIR)/map_parser.c \
				  $(BONUS_DIR)/map_utils.c \
				  $(BONUS_DIR)/map_reader.c \
				  $(BONUS_DIR)/map_config.c \
				  $(BONUS_DIR)/map_validate.c \
				  $(BONUS_DIR)/raycasting.c \
				  $(BONUS_DIR)/raycasting_init.c \
				  $(BONUS_DIR)/raycasting_color.c \
				  $(BONUS_DIR)/player.c \
				  $(BONUS_DIR)/player_move_bonus.c \
				  $(BONUS_DIR)/player_move_utils_bonus.c \
				  $(BONUS_DIR)/player_rotate_bonus.c \
				  $(BONUS_DIR)/player_init.c \
				  $(BONUS_DIR)/graphics.c \
				  $(BONUS_DIR)/drawing.c \
				  $(BONUS_DIR)/game_init.c \
				  $(BONUS_DIR)/input.c \
				  $(BONUS_DIR)/utils.c \
				  $(BONUS_DIR)/texture_loader.c

# Bonus additions
BONUS_SRCS		+= $(BONUS_DIR)/minimap_bonus.c \
				   $(BONUS_DIR)/enemy_bonus.c \
				   $(BONUS_DIR)/sprite_utils_bonus.c \
				   $(BONUS_DIR)/sprite_draw_bonus.c \
				   $(BONUS_DIR)/combat_bonus.c \
				   $(BONUS_DIR)/hud_bonus.c \
				   $(BONUS_DIR)/hud_main_bonus.c \
				   $(BONUS_DIR)/game_utils_bonus.c \
				   $(BONUS_DIR)/game_init_data_bonus.c \
				   $(BONUS_DIR)/raycasting_main_bonus.c

BONUS_OBJS		= $(BONUS_SRCS:$(BONUS_DIR)/%.c=$(BONUS_OBJS_DIR)/%.o)

.PHONY: all clean fclean re bonus

all: $(MLX_LIB) $(NAME)

$(MLX_LIB):
	@echo "$(YELLOW)Compiling MiniLibX...$(NC)"
	@make -C $(MLX_DIR) -s
	@echo "$(GREEN)✓ MiniLibX compiled!$(NC)"

$(NAME): $(OBJS)
	@echo "$(YELLOW)Linking $(NAME)...$(NC)"
	@$(CC) $(CFLAGS) $(OBJS) -L$(MLX_DIR) -lmlx -lXext -lX11 $(LIBS) -o $(NAME)
	@echo "$(GREEN)✓ $(NAME) compiled successfully!$(NC)"

$(OBJ_DIR)/%.o: $(SRC_DIR)/%.c
	@mkdir -p $(OBJ_DIR)
	@echo "$(YELLOW)Compiling $<...$(NC)"
	@$(CC) $(CFLAGS) $(INCLUDES) -c $< -o $@

# Bonus Rules
bonus: $(MLX_LIB) $(BONUS_OBJS)
	@echo "$(YELLOW)Linking $(NAME) (Bonus)...$(NC)"
	@$(CC) $(CFLAGS) $(BONUS_OBJS) -L$(MLX_DIR) -lmlx -lXext -lX11 $(LIBS) -o $(NAME)
	@echo "$(GREEN)✓ $(NAME) Bonus compiled successfully!$(NC)"

$(BONUS_OBJS_DIR)/%.o: $(BONUS_DIR)/%.c
	@mkdir -p $(BONUS_OBJS_DIR)
	@echo "$(YELLOW)Compiling Bonus $<...$(NC)"
	@$(CC) $(CFLAGS) $(BONUS_INCLUDES) -c $< -o $@

clean:
	@echo "$(RED)Removing object files...$(NC)"
	@rm -rf $(OBJ_DIR) $(BONUS_OBJS_DIR)
	@make -C $(MLX_DIR) clean -s
	@echo "$(GREEN)✓ Clean complete!$(NC)"

fclean: clean
	@echo "$(RED)Removing $(NAME)...$(NC)"
	@rm -f $(NAME)
	@echo "$(GREEN)✓ Full clean complete!$(NC)"

re: fclean all
