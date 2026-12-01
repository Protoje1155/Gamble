#include "gamble.h"

int handle_start_card(t_wallet *wallet, char *input, int *err)
{
	if (!strcmp(input, "b") && !is_enough_balance_for_bet(wallet, "hilo"))
		return (EXIT);
	else if (!strcmp(input, "b"))
		return (RDY_TO_PLACE);
	else if (!strcmp(input, "c"))
	{
		*err = 0;
		wallet->hilo->curr_card = wallet->hilo->deck[rand() % 52];
		return (CHANGE);
	}
	else if (!strcmp(input, "q"))
		return (EXIT);
	else
	{
		*err = 1;
		print_error("Uncorrect command");
		return (DO_NOTHING);
	}
}
int prompt_start_card(t_wallet *wallet)
{
	char input[100];
	int err;
	int op;
	
	err = 0;
	while (1)
	{
		wallet->hilo->placed_cards[wallet->hilo->streak] = wallet->hilo->curr_card;
		if (err == 0)
			display_start_card(wallet);
		printf(PROMPT_START_CARD);
		scanf("%s", input);
		op = handle_start_card(wallet, input, &err);
		if (op == RDY_TO_PLACE || op == CHANGE)
		{
			system("clear");
			print_hilos_banner();
		}
		if (op == RDY_TO_PLACE)
			break;
		else if (op == EXIT)
			return (EXIT);
	}
	wallet->balance -= wallet->hilo->base_bet;
	return RDY_TO_PLACE;
}

int prompt_higher_lower(t_wallet *wallet)
{
	char input[100];

	while (1)
	{
		if (wallet->hilo->gm == 1)
			printf(PROMPT_COMMAND_GM1);
		else if (wallet->hilo->gm == 2)
			printf(PROMPT_COMMAND_GM2);
		else if (wallet->hilo->gm == 3)
			printf(PROMPT_COMMAND_GM3);
		scanf("%s", input);
		if (!strcmp(input, "h"))
			return (HIGHER);
		else if (!strcmp(input, "l"))
			return (LOWER);
		else if (!strcmp(input, "cash") && wallet->hilo->curr_win == 0)
			print_error("No Win to Cashout");
		else if (!strcmp(input, "cash") && wallet->hilo->curr_win != 0)
				return (CASHOUT);
		else
			print_error("Wrong Input");
	}
}

void handle_prompt_hilo(t_wallet *wallet, int *is_first_bet)
{
	int op;
	
	op = prompt_higher_lower(wallet);
	if (op == HIGHER || op == LOWER)
		handle_bet_hilo(wallet, is_first_bet, op);
	else if (op == CASHOUT)
	{
		display_win_hilo(wallet);
		reset_game_hilo(wallet, is_first_bet);
	}
}
void run_hilo(t_wallet *wallet)
{
	int is_first_bet = 1;

	while (1)
	{
		if (!is_first_bet)
			display_hilo(wallet);
		if (is_first_bet == 1)
		{
			if (prompt_start_card(wallet) == EXIT)
				break;
			display_hilo(wallet);
		}
		calc_hilo(wallet);
		display_cards_hilo(wallet, 0);
		display_hilos_stats(wallet->hilo);
		handle_prompt_hilo(wallet, &is_first_bet);
	}
}