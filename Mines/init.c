#include "../gamble.h"

void	init_mines(t_mine *mine)
{
	mine->juw = 25 - mine->mines;
	mine->total_to_click = 25;
	mine->next_p = ((float)(mine->juw) / (float)(mine->total_to_click));
	mine->next_multi = calculate_multiplier(mine->next_p);
	mine->next_win = mine->next_multi * mine->base_bet;
	mine->curr_p = mine->next_p;
	mine->curr_win = 0;
	mine->curr_multi = 0;
	mine->player_table = NULL;
	mine->table = NULL;
	mine->table = init_table_mines(mine, JUWEL);
	mine->player_table = init_table_mines(mine, INVISIBLE);
	set_mines(mine);
}

int	**init_table_mines(t_mine *mine, int code)
{
	int	i;
	int	**table;
	int	j;

	i = -1;
	j = 0;
	table = malloc(sizeof(int *) * 5);
	if (!table)
		error_alloc_table(mine, table, i, 0);
	while (++i < 5)
	{
		table[i] = malloc(sizeof(int) * 5);
		if (!(table[i]))
			error_alloc_table(mine, table, i, 1);
		j = -1;
		while (++j < 5)
			table[i][j] = code;
	}
	return (table);
}

