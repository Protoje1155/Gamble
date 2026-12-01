#include "gamble.h"

void	prompt_multi_limbo(t_wallet *wallet)
{
	while (1)
	{
		printf(YELLOW "\tMultiplier (1-10`000): " RESET);
		scanf("%f", &wallet->limbo->base_multi);
		if (wallet->limbo->base_multi <= 10000 && wallet->limbo->base_multi >= 1)
			break ;
		print_error("Number should be between 1 and 10`000");
	}
}
void prompt_begin_limbo(t_wallet *wallet)
{
	printf(YELLOW "\n\t================================================\n" RESET);
	printf(" \n");
    printf(" \n");
	printf(YELLOW "\t================================================\n" RESET);
	printf(SAVE_CURSOR);
    printf(MOVE_CURSOR_UP(3));
	prompt_base_bet(wallet);
	printf(MOVE_CURSOR_UP(-1));
	prompt_multi_limbo(wallet);
	printf(RESTORE_CURSOR);
	system("clear");
}

int prompt_game_limbo(t_wallet *wallet)
{
	char input[100];
	int err = 0;

	while (1)
	{
		
		if (err == 0)
		{
			system("clear");
			print_limbos_banner();
			display_limbos(wallet);
			display_limbos_multi(wallet);
			display_stats_limbo(wallet);
		}
		printf("Type: "GREEN"b"RESET" to Bet or "RED"quit"RESET" to quit: ");
		scanf("%s", input);
		if (!strcmp(input, "b") && !is_enough_balance_for_bet(wallet, "limbo"))
			return FALSE;
		else if (!strcmp(input, "b"))
			return (RDY_TO_PLACE);
		else if (!strcmp(input, "quit"))
			return (FALSE);
		else
		{
			err = 1;
			print_error("Wrong Input");
		}
	}
}