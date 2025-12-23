# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: fgarnier <fgarnier@student.42.fr>          +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2025/12/23 16:30:00 by fgarnier          #+#    #+#              #
#    Updated: 2025/12/23 16:31:57 by fgarnier         ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

NAME        = philo

CC          = cc
CFLAGS      = -Wall -Wextra -Werror -pthread -g3

SRCS        = philosophers.c \
              routine.c \
              initialisation.c \
              reaper.c \
              utils.c \
              clear.c \
              print.c

OBJ_DIR     = obj
OBJS        = $(addprefix $(OBJ_DIR)/, $(SRCS:.c=.o))

RESET       = \033[0m
BOLD        = \033[1m
DIM         = \033[2m
ITALIC      = \033[3m
UNDERLINE   = \033[4m

RED         = \033[38;2;255;89;94m
GREEN       = \033[38;2;138;201;38m
YELLOW      = \033[38;2;255;202;58m
BLUE        = \033[38;2;25;130;196m
PURPLE      = \033[38;2;106;76;147m
CYAN        = \033[38;2;98;255;255m
PINK        = \033[38;2;255;153;200m

CHECK       = ✓
CLEAN       = 🧹
TRASH       = 🗑️
BUILD       = 🔨
ROCKET      = 🚀


all: logo $(NAME)

$(NAME): $(OBJS)
	@echo "\n$(BOLD)$(PURPLE)➤  Linking objects...$(RESET)"
	@$(CC) $(CFLAGS) $(OBJS) -o $(NAME)
	@echo "$(BOLD)$(GREEN)-------------------------------------------$(RESET)"
	@echo "$(BOLD)$(GREEN) $(ROCKET)  $(NAME) SUCCESSFULLY COMPILED! $(RESET)"
	@echo "$(BOLD)$(GREEN)-------------------------------------------$(RESET)"

$(OBJ_DIR)/%.o: %.c
	@mkdir -p $(dir $@)
	@printf "$(CYAN)$(BUILD)  Compiling: $(RESET)$(ITALIC)$<$(RESET)\n"
	@$(CC) $(CFLAGS) -I. -c $< -o $@

clean:
	@echo "$(YELLOW)$(CLEAN)  Cleaning object files...$(RESET)"
	@rm -rf $(OBJ_DIR)
	@echo "$(DIM)Objects directory removed.$(RESET)"

fclean: clean
	@echo "$(RED)$(TRASH)  Removing executable...$(RESET)"
	@rm -f $(NAME)
	@echo "$(DIM)Executable removed.$(RESET)"

re: fclean all


logo:
	@echo "$(BOLD)$(CYAN)"
	@echo "   ___  _     _  _     ___  "
	@echo "  / _ \| |__ (_)| |   / _ \ "
	@echo " / /_)/| '_ \| || |  | | | |"
	@echo "/ ___/ | | | | || |  | |_| |"
	@echo "\/     |_| |_|_||_ _\ \___/ "
	@echo "                            "
	@echo "$(RESET)"

.PHONY: all clean fclean re debug logo