#include "../gamble.h"

void game_dice(t_wallet *wallet)
{
	t_dice dice;

	wallet->dice = &dice;
	wallet->gm = GM_DICE;

	system("clear");
	print_dices_banner();
	prompt_dice(wallet);
	init_dice(&dice);
	run_dice(wallet);
	system("clear");
    return ;
	
}