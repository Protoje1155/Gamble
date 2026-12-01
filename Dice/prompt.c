#include "gamble.h"

void prompt_dice(t_wallet *wallet)
{
	printf(YELLOW"\t================================================\n"RESET);
	printf(" \n");
    printf(" \n");
	printf(" \n");
	printf(YELLOW"\t================================================\n"RESET);
	printf(SAVE_CURSOR);
    printf(MOVE_CURSOR_UP(4));
	prompt_base_bet(wallet);
	printf(MOVE_CURSOR_UP(-1));
	prompt_min_value_dice(wallet);
	printf(MOVE_CURSOR_UP(-1));
	prompt_max_value_dice(wallet);
	printf(RESTORE_CURSOR);
	system("clear");
}

void prompt_min_value_dice(t_wallet *wallet)
{
	while (1)
	{	
		printf(YELLOW"\tMin Value (0-999): "RESET);
		scanf("%d", &wallet->dice->min);
		if (wallet->dice->min <= 999 && wallet->dice->min >= 0)
			break;
		printf(RED"\tERROR: Number should be between 0 and 999.\n"RESET);
	}
}
void prompt_max_value_dice(t_wallet *wallet)
{
	while (1)
	{
		printf(YELLOW"\tMax Value (0-999): "RESET);
		scanf("%d", &wallet->dice->max);
		if (wallet->dice->max <= 999 && wallet->dice->max >= 0 && wallet->dice->max >= wallet->dice->min)
		{
			if (wallet->dice->min == 0 && wallet->dice->max == 999)
				;
			else
				break;
		}
		printf(RED"\tERROR: 1. Number should be between 0 and 999\n\t2. Max >= Min\n\t3. min != 0 && max != 999.\n"RESET);
	}
}