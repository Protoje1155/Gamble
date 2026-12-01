#include "../gamble.h"

void	set_mines(t_mine *mine)
{
	int	rand_pos;
	int	count;

	count = 0;
	while (count < mine->mines)
	{
		rand_pos = rand() % 25;
		if (!is_mine_at_position(mine->table, rand_pos))
		{
			place_at_pos_mines(mine->table, rand_pos, MINE);
			count++;
		}
	}
}
int	is_mine_at_position(int **table, int pos)
{
	int	count;
	int	i;
	int	j;

	count = 0;
	i = -1;
	while (++i < 5)
	{
		j = -1;
		while (++j < 5)
		{
			if (count == pos)
			{
				if (table[i][j] == MINE)
					return (1);
				else if (table[i][j] == JUWEL)
					return (0);
			}
			count++;
		}
	}
	return (2);
}

void	place_at_pos_mines(int **table, int pos, int code)
{
	int	count;
	int	i;
	int	j;

	count = 0;
	i = -1;
	while (++i < 5)
	{
		j = -1;
		while (++j < 5)
		{
			if (count == pos)
				table[i][j] = code;
			count++;
		}
	}
}