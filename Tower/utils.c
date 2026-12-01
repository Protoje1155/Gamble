#include "gamble.h"


void	free_towers(t_tower *tower)
{
	alloc_free_mines(tower->table, 7);
	alloc_free_mines(tower->player_table, 7);
}

void place_mine_tower(int *row, int pos)
{
	row[pos] = MINE;
}

int mine_exists(int *row, int pos)
{
	if (row[pos] == MINE)
		return 1;
	else
		return 0;
}

void reset_tower(t_tower *tower, int **table, int code)
{
	int i = 0, j = 0;

	while (i < 8)
	{
		j = 0;
		while (j < tower->x)
		{
			table[i][j] = code;
			j++;
		}
		i++;
	}
}