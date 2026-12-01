#include "../gamble.h"

int is_winner_dice(t_dice *dice)
{
	dice->random = rand() % 1000;
	if (dice->random >= dice->min && dice->random <= dice->max)
		return (WIN);
	else
		return (LOOSE);
}


void bet_dice(t_wallet *wallet)
{
	int op;
	t_dice *dice = wallet->dice;
	
	wallet->balance -= dice->base_bet;
	op = is_winner_dice(dice);
	animation_dice(wallet);
	display_whole_dice(wallet, dice->random);
	if (op == WIN)
	{
		print_win(dice->curr_win);
		wallet->balance += dice->curr_win;
		system(WIN_SOUND);
	}
	else if (op == LOOSE)
	{
		print_loose(dice->base_bet);
		system(LOSE_SOUND);
	}	
	system("clear");
}

t_bool prompt_game_dice(t_wallet *wallet)
{
	char input[100];

	t_bool err = FALSE;
	while (1)
	{
		if (err == FALSE)
		{
			print_dices_banner();
			display_dices(wallet);
			print_dice(wallet->dice);
			print_arrow_dice(wallet->dice->random);
			display_stats_dice(wallet);
		}
		printf("Type "GREEN"b"RESET" to Bet or "RED"quit"RESET" to Quit: ");
		scanf("%s", input);
		if (!strcmp(input, "quit"))
			return FALSE;
		else if (!strcmp(input, "b") && !is_enough_balance_for_bet(wallet, "dice"))
				return FALSE;
		else if (!strcmp(input, "b"))
			return TRUE;
		else
		{
			err = TRUE;
			print_error("Wrong Input");
		}
	}
}
void run_dice(t_wallet *wallet)
{
	while (TRUE)
	{
		if (!prompt_game_dice(wallet))
			break;
		else
			bet_dice(wallet);
	}
}
