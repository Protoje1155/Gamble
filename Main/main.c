#include "gamble.h"

void init_wallet(t_wallet *wallet)
{
	t_util *util = &wallet->util;
	srand((unsigned int)clock());
	wallet->balance = 100;
	wallet->vault = 0;
	wallet->gm = 0;
	util->i = 0;
	util->j = 0;
}

int pick_gamemode(t_wallet *wallet)
{
	char input[100];
	int i = 0;
	while (1)
	{
		if (i == 0)
		{
			print_gamble_banner();
			print_balance_centered(wallet);
			printf(AVBLE_GMODES);
		}
		printf(ORANGE"Gamemode: "RESET);
		scanf("%s", input);
		if (!strcmp(input, "mines"))
			return (GM_MINES);
		else if (!strcmp(input, "dice"))
			return (GM_DICE);
		else if (!strcmp(input, "tower"))
			return (GM_TOWER);
		else if (!strcmp(input, "hilo"))
			return (GM_HILO);
		else if (!strcmp(input, "limbo"))
			return (GM_LIMBO);
		else if (!strcmp(input, "blackjack") || !strcmp(input, "bj"))
			return (GM_BLACKJACK);
		else if (!strcmp(input, "quit"))
			return (FALSE);
		else
		{
			print_error("Gamemode not available");
			i = 1;
		}
	}
}

void start_gamemode(t_wallet *wallet)
{
	int gamemode;

	while (1)
	{
		gamemode = pick_gamemode(wallet);
		if (gamemode == GM_MINES)
			game_mines(wallet);
		else if (gamemode == GM_DICE)
			game_dice(wallet);
		else if (gamemode == GM_TOWER)
			game_tower(wallet);
		else if (gamemode == GM_HILO)
			game_hilo(wallet);
		else if (gamemode == GM_LIMBO)
			game_limbo(wallet);
		else if (gamemode == GM_BLACKJACK)
			game_bj(wallet);
		else if (gamemode == FALSE)
			break ;
		else
			print_error("Invalid game mode selected");
	}
}

int main(int argc, char **argv)
{
	t_wallet wallet;

	(void)argv;
	system("clear");
	if (argc != 1)
		clean_exit(-1);
	init_wallet(&wallet);
	start_gamemode(&wallet);
	//system("clear");
	return 0;
}
