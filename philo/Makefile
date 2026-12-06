# ✨ Project Settings
NAME        = philo
CC          = cc
CFLAGS      = -Wall -Wextra -Werror -pthread -I includes
RM          = rm -rf

# 🌌 Directories
OBJ_DIR     = obj/

# 🌌 Source Files
SRCS        =   philo.c      \
                parsing.c   \
                init.c      \
                routine.c   \
                monitor.c   \
                utils.c     \
                cleanup.c	\
				actions.c	\
				time.c

OBJS        = $(SRCS:%.c=$(OBJ_DIR)%.o)

# 🎀 Aesthetic Palette
PINK_BABY   = \033[38;2;255;192;203m
PINK_PASTEL = \033[38;2;255;182;193m
PINK_HOT    = \033[38;2;255;105;180m
PINK_DEEP   = \033[38;2;255;20;147m
PINK_MEDIUM = \033[38;2;255;140;170m
RESET       = \033[0m

# 🧱 Rules
all: $(NAME)

$(NAME): $(OBJS)
	@$(CC) $(CFLAGS) $(OBJS) -o $(NAME)
	@echo "$(PINK_HOT) ✨ $(NAME) is compiled and ready! ✨$(RESET)"

$(OBJ_DIR)%.o: %.c
	@mkdir -p $(dir $@)
	@echo "$(PINK_BABY)👩🏻‍🔬 Compiling:$(RESET) $(PINK_HOT)[✓]$(RESET) $(PINK_PASTEL)$<$(RESET)"
	@$(CC) $(CFLAGS) -c $< -o $@

clean:
	@$(RM) $(OBJ_DIR)
	@echo "$(PINK_MEDIUM)🧹 Objects and directory cleaned!$(RESET)"

fclean: clean
	@$(RM) $(NAME)
	@echo "$(PINK_DEEP)💥 Everything deleted!$(RESET)"

re: fclean all

.PHONY: all clean fclean re