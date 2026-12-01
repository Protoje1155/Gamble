#include "../gamble.h"

void	alloc_free_mines(int **table, int i)
{
	while (i >= 0)
		free(table[i--]);
	free(table);
}

void	reset_table_mines(int **table, int code)
{
	int	i;
	int	j;

	i = -1;
	while (++i < 5)
	{
		j = -1;
		while (++j < 5)
			table[i][j] = code;
	}
}

void	mines_reset(t_mine *mine)
{
	reset_table_mines(mine->player_table, INVISIBLE);
	reset_table_mines(mine->table, JUWEL);
	set_mines(mine);
	mine->total_to_click = 25;
	mine->juw = mine->total_to_click - mine->mines;
	mine->next_p = ((float)(mine->juw) / (float)(mine->total_to_click));
	mine->next_multi = calculate_multiplier(mine->next_p);
	mine->next_win = mine->next_multi * mine->base_bet;
	mine->curr_p = 0;
	mine->curr_win = 0;
	mine->curr_multi = 0;
}
