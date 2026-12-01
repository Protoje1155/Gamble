#include "../gamble.h"
void init_juw_mines_tower(t_tower *tower)
{
	if (tower->gm == EASY)
	{
		tower->juw = 3;
		tower->mines = 1;
	}
	else if (tower->gm == NORMAL)
	{
		tower->juw = 2;
		tower->mines = 1;
	}
	else if (tower->gm == HARD)
	{
		tower->juw = 1;
		tower->mines = 1;
	}
	else if (tower->gm == EXPERT)
	{
		tower->juw = 1;
		tower->mines = 2;
	}
	else if (tower->gm == CRAZY)
	{
		tower->juw = 1;
		tower->mines = 3;
	}
}
void init_tower(t_tower *tower)
{
	tower->curr_multi = 0;
	tower->curr_win = 0;
	tower->curr_p = 0;
	tower->level = 0;
	tower->table = init_table_tower(tower, JUWEL);
	tower->player_table = init_table_tower(tower, INVISIBLE);
	init_juw_mines_tower(tower);
	tower->next_p = (float) tower->juw/ (float)tower->x;
	tower->next_multi = calculate_multiplier(tower->next_p);
	tower->next_win = tower->next_multi * tower->base_bet;
}
int **alloc_table_tower(t_tower *tower, int x, int code)
{
	int **res;
	int i = 0;
	int j = 0;

	res = malloc(sizeof(int *) * 8);
	if (!res)
	{
		if (tower->player_table != NULL)
			alloc_free_mines(tower->player_table, 7);
		clean_exit(-2);
	}
	while (i < 8)
	{
		j = 0;
		res[i] = malloc(sizeof(int) * x);
		if (!res[i])
		{
			alloc_free_mines(res, i);
			if (tower->player_table != NULL)
				alloc_free_mines(tower->player_table, 7);
			clean_exit(-2);
		}
		while (j < x)
		{
			res[i][j] = code;
			j++;
		}
		i++;
	}
	return res;
}
int **init_table_tower(t_tower *tower, int code)
{
	int **res;

	if (tower->gm == EASY)
		tower->x = 4;
	if (tower->gm == NORMAL)
		tower->x = 3;
	if (tower->gm == HARD)
		tower->x = 2;
	if (tower->gm == EXPERT)
		tower->x = 3;
	if (tower->gm == CRAZY)
		tower->x = 4;
	res = alloc_table_tower(tower, tower->x, code);
	return res;
}