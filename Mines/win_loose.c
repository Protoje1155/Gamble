#include "../gamble.h"
#include "gamble.h"

void profit_mines(t_mine *mine)
{
	mine->juw--;
	if (mine->total_to_click > mine->mines)
		mine->total_to_click--;
	mine->curr_p = mine->next_p;
	mine->next_p *= ((float)(mine->juw) / (float)mine->total_to_click);
}

void win_mines(t_mine *mine)
{
	printf(CLEAR_SCREEN);
	
	mine->curr_multi = calculate_multiplier(mine->curr_p);
	mine->curr_win = mine->base_bet * mine->curr_multi;
	mine->next_multi = calculate_multiplier(mine->next_p);
	mine->next_win = mine->base_bet * mine->next_multi;
	play_sound(LVLUP_SOUND);
}

void loose_mines(t_wallet *wallet, int *flag)
{
	printf(CLEAR_SCREEN);
	print_mines_banner();
	display_mines(wallet);
	print_table_mines(wallet->mine->table);
	print_loose(wallet->mine->base_bet);
	system(LOSE_SOUND);
	mines_reset(wallet->mine);
	*flag = TRUE;
	printf(CLEAR_SCREEN);
}
void cashout_mines(t_wallet *wallet, int *flag)
{
	wallet->balance += wallet->mine->curr_win;
	printf(CLEAR_SCREEN);
	print_mines_banner();
	display_mines(wallet);
	print_table_mines(wallet->mine->table);
	print_win(wallet->mine->curr_win);
	system(WIN_SOUND);
	mines_reset(wallet->mine);
	*flag = TRUE;
	printf(CLEAR_SCREEN);
}