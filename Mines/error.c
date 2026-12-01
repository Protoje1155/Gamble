#include "gamble.h"

void	error_alloc_table(t_mine *mine, int **table, int i, int flag)
{
	if (flag == 0)
	{
		(void)i;
		(void)table;
	}
	else if (flag == 1)
		alloc_free_mines(table, i);
	if (mine->player_table != NULL)
		alloc_free_mines(mine->player_table, 4);
	clean_exit(-2);
}