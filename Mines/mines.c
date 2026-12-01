#include "../gamble.h"

void	prompt_amount_mines(t_wallet *wallet)
{
	while (1)
	{
		printf(YELLOW "\tNumber of Mines (1-25): " RESET);
		scanf("%d", &wallet->mine->mines);
		if (wallet->mine->mines <= 25 && wallet->mine->mines >= 1)
			break ;
		print_error("Number should be between 1 and 25");
	}
}

void	prompt_begin_mines(t_wallet *wallet)
{
	printf(YELLOW "\t================================================\n" RESET);
	printf(" \n");
    printf(" \n");
	printf(YELLOW "\t================================================\n" RESET);
	printf(SAVE_CURSOR);
    printf(MOVE_CURSOR_UP(3));
	prompt_base_bet(wallet);
	printf(MOVE_CURSOR_UP(-1));
	prompt_amount_mines(wallet);
	printf(RESTORE_CURSOR);
	printf(CLEAR_SCREEN);
}
void free_mines(t_wallet *wallet)
{
	alloc_free_mines(wallet->mine->table, 4);
	alloc_free_mines(wallet->mine->player_table, 4);
}
void	game_mines(t_wallet *wallet)
{
	t_mine mine;

	system("clear");
	print_mines_banner();
	wallet->mine = &mine;
	wallet->gm = GM_MINES;
	prompt_begin_mines(wallet);
	init_mines(&mine);
	run_mines(wallet);
	free_mines(wallet);
	system("clear");
}