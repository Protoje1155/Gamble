#include "gamble.h"

void loose_limbo(t_wallet *wallet)
{
	system("clear");
	print_limbos_banner();
	display_limbos(wallet);
	display_limbos_multi(wallet);
	print_loose(wallet->limbo->base_bet);
	system(LOSE_SOUND);
	system("clear");
}
void win_limbo(t_wallet *wallet)
{
	system("clear");
	print_limbos_banner();
	display_limbos(wallet);
	display_limbos_multi(wallet);
	print_win(wallet->limbo->curr_win);
	system(WIN_SOUND);
	wallet->balance += wallet->limbo->curr_win;
	system("clear");
}

void compare_multis(t_wallet *wallet)
{
	t_limbo *limbo = wallet->limbo;

	if (limbo->base_multi <= limbo->next_multi)
		win_limbo(wallet);
	else
		loose_limbo(wallet);
}
void calc_mult_limbo(t_wallet *wallet)
{
	t_limbo *limbo = wallet->limbo;

	limbo->random = rand() % 10000;
	limbo->next_p = (float)limbo->random / 10000;
	limbo->next_multi = calculate_multiplier(limbo->next_p);
}
int handle_game_limbo(t_wallet *wallet)
{	
	if (!prompt_game_limbo(wallet))
		return (FALSE);
	else
	{
		wallet->balance -= wallet->limbo->base_bet;
		calc_mult_limbo(wallet);
		compare_multis(wallet);
	}
	return (TRUE);
}

void run_limbo(t_wallet *wallet)
{
	while (1)
	{
		if (!handle_game_limbo(wallet))
			break;
	}
}
