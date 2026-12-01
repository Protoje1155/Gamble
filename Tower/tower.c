#include "gamble.h"

int scan_mode_tower(t_tower *tower, char *str)
{
	if(!strcmp(str, "easy"))
			tower->gm = EASY;
	else if(!strcmp(str, "normal"))
			tower->gm = NORMAL;
	else if(!strcmp(str, "hard"))
			tower->gm = HARD;
	else if(!strcmp(str, "expert"))
			tower->gm = EXPERT;
	else if(!strcmp(str, "crazy"))
			tower->gm = CRAZY;
	else
		return 0;
	return 1;
}
void prompt_mode_tower(t_tower *tower)
{
	char input[100];
	while (1)
	{
		printf(YELLOW"\tGamemode (easy, normal, hard, expert, crazy): "RESET);
		scanf("%s", input);
		if (scan_mode_tower(tower, input))
			break;
		printf("\t");
		print_error("Wrong Gamemode");
	}
}
void prompt_tower(t_wallet *wallet)
{
	printf(YELLOW"\t================================================\n"RESET);
	printf(" \n");
	printf(" \n");
	printf(YELLOW"\t================================================\n"RESET);
	printf(SAVE_CURSOR);
	printf(MOVE_CURSOR_UP(3));
	prompt_base_bet(wallet);
	printf(MOVE_CURSOR_UP(-1));
	prompt_mode_tower(wallet->tower);
	printf(RESTORE_CURSOR);
	system("clear");
}
void game_tower(t_wallet *wallet)
{
	t_tower tower;

	system("clear");
	print_towers_banner();
	wallet->tower = &tower;
	wallet->gm = GM_TOWER;
	prompt_tower(wallet);
	init_tower(&tower);
	set_mines_tower(&tower);
	run_tower(wallet);
	free_towers(wallet->tower);
	system("clear");
}


