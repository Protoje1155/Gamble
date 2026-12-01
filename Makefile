SRC = Main/main.c Main/print.c Main/close.c Main/balance_check.c Main/utils.c Main/base_bet.c \
	Mines/mines.c Mines/utils.c Mines/game.c Mines/init.c Mines/table_setup.c Mines/print.c Mines/win_loose.c Mines/error.c \
	Dice/dice.c Dice/init.c Dice/print.c Dice/game.c Dice/prompt.c Dice/display_dice.c \
	Tower/init.c Tower/tower.c Tower/print.c Tower/game.c Tower/utils.c Tower/run_utils.c \
	Hilo/hilo.c Hilo/multiplier.c Hilo/init.c Hilo/handle_bets.c Hilo/print.c Hilo/display_cards.c Hilo/game.c \
	Limbo/limbo.c Limbo/game.c Limbo/init.c Limbo/prompt.c Limbo/print.c Limbo/display_multi.c Limbo/utils.c \
	BlackJack/blackjack.c BlackJack/display_cards.c BlackJack/game.c BlackJack/init.c BlackJack/print.c
NAME = gamble
OBJ = $(SRC:.c=.o)
RM = rm -rf
CC = cc
CFLAGS = -Wall -Wextra -Werror -I.

YELLOW := "\033[0;33m"
GREEN := "\033[0;32m"
BLUE := "\033[0;34m"
RED := "\033[0;31m"
NC := "\033[0m"

all: $(NAME)

$(NAME): $(OBJ)
	@echo $(GREEN)"Compiling $(NAME)..."$(NC)
	@$(CC) $(CFLAGS) -o $(NAME) $(OBJ) -lm

%.o: %.c
	@echo $(YELLOW)"Compiling $<"$(NC)
	@$(CC) $(CFLAGS) -c $< -o $@
clean:
	@echo $(RED)"Cleaning objects..."$(NC)
	@rm -rf $(OBJ)

fclean: clean
	@echo $(BLUE)"Cleaning $(NAME)..."$(NC)
	@rm -rf $(NAME)

re: fclean all

.PHONY: all gamble clean fclean re
