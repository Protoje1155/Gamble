#include "gamble.h"

void set_mines_tower(t_tower *tower)
{
	int i = 0;
	int tmp_mines;
	int pos;

	while (i < 8)
	{
		tmp_mines = tower->mines;
		while (tmp_mines > 0)
		{
			pos = rand() % (tower->x);
			if (!mine_exists(tower->table[i], pos))
			{
				place_mine_tower(tower->table[i], pos);
				tmp_mines--;
			}		
		}
		i++;
	}
}
void	win_tower(t_wallet *wallet, int pos, int *flag)
{
	wallet->tower->player_table[7 - wallet->tower->level][pos] = JUWEL;
	wallet->tower->curr_p = wallet->tower->next_p;
	wallet->tower->next_p *= (float) wallet->tower->juw / (float) wallet->tower->x;
	wallet->tower->curr_multi = calculate_multiplier(wallet->tower->curr_p);
	wallet->tower->next_multi = calculate_multiplier(wallet->tower->next_p);
	wallet->tower->curr_win = wallet->tower->base_bet * wallet->tower->curr_multi;
	wallet->tower->next_win = wallet->tower->base_bet * wallet->tower->next_multi;
	if (wallet->tower->level == 7)
	{
		cashout_towers(wallet, flag);
		reset_game_tower(wallet);
	}
	else
	{
		wallet->tower->level++;
		*flag = FALSE;
	}
}

void	loose_tower(t_wallet *wallet, int *flag, int pos)
{
	wallet->tower->player_table[7 - wallet->tower->level][pos] = MINE;
	system("clear");
	print_towers_banner();
	display_towers(wallet);
	print_table_tower(wallet, wallet->tower->table);
	print_loose(wallet->tower->base_bet);
	system(LOSE_SOUND);
	reset_game_tower(wallet);
	*flag = TRUE;
}

int bet_tower(t_tower *tower, int pos)
{
	if (mine_exists(tower->table[7 - tower->level], pos))
		return (LOOSE);
	else
		return (WIN);
	return (WIN);
}

void cashout_towers(t_wallet *wallet, int *flag)
{
	system("clear");
	print_towers_banner();
	display_towers(wallet);
	print_table_tower(wallet, wallet->tower->table);
	wallet->balance += wallet->tower->curr_win;
	print_win(wallet->tower->curr_win);
	system(WIN_SOUND);
	reset_game_tower(wallet);
	*flag = TRUE;
}

void reset_game_tower(t_wallet *wallet)
{
	system("clear");
	print_table_tower(wallet, wallet->tower->table);
	wallet->tower->level = 0;
	wallet->tower->curr_multi = 0;
	wallet->tower->curr_win = 0;
	wallet->tower->curr_p = 0;
	wallet->tower->next_p = (float) wallet->tower->juw/ (float)wallet->tower->x;
	wallet->tower->next_multi = calculate_multiplier(wallet->tower->next_p);
	wallet->tower->next_win = wallet->tower->next_multi * wallet->tower->base_bet;
	reset_tower(wallet->tower, wallet->tower->table, JUWEL);
	reset_tower(wallet->tower, wallet->tower->player_table, INVISIBLE);
	set_mines_tower(wallet->tower);
}