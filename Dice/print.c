#include "../gamble.h"
void print_arrow_dice(int num)
{
	int spaces = 0;
	int cpy;
	spaces = num / 10;
	cpy = spaces;
	printf("   ");
	while (spaces > 1)
	{
		printf(" ");
		spaces--;
	}
	printf(YELLOW"^\n   "RESET);
	while (cpy > 1)
	{
		printf(" ");
		cpy--;
	}
	printf(YELLOW"%d\n"RESET, num);
}
void print_dice(t_dice *dice)
{
    int i = 0;
    int min_scaled = (dice->min / 10);
    int max_scaled = (dice->max / 10);
    printf("   ");
	while (i < 100)
    {
		if (min_scaled == 0 && max_scaled == 0 && i == 0)
            printf(GREEN "|" RESET);
		else if (i >= min_scaled && i <= max_scaled)
            printf(GREEN "|" RESET);
		else
        	printf(RED "|"RESET);
		i++;
    }
    printf("\n");
}

void print_dices_banner(void)
{
	printf(GREEN "\n\t==========================\n"RESET);
	printf(GREEN"\t ___    ____   __    ___ \n"
			"\t|   \\  |    | /  ]  /  _]\n"
			"\t|    \\  |  | /  /  /  [_ \n"
			"\t|  D  | |  |/  /  |    _]\n"
			"\t|     | |  /   \\_ |   [_ \n"
			"\t|     | |  \\     ||     |\n"
			"\t|_____||____\\____||_____|\n"RESET);
	printf(GREEN "\t==========================\n"RESET);
}

void display_stats_dice(t_wallet *wallet)
{
	printf(PURPLE"\t=========================================STATS=========================================\n"RESET);
	printf("\t| Next Multiplier: %22.2fx |\tNext Win: %27.2f |\n", wallet->dice->curr_multi, wallet->dice->curr_win);
	printf(PURPLE"\t=========================================STATS=========================================\n"RESET);
}

void display_dices(t_wallet *wallet)
{
	printf(BLUE"\n==============================================DICE============================================\n"RESET);
	printf(BLUE"|"RESET" Balance: %10.2f | Bet Amount: %10.2f | Probability to Win: %22.4f%% "BLUE"|"RESET"\n",
			wallet->balance, wallet->dice->base_bet, wallet->dice->curr_p * 100);
	printf(BLUE"==============================================DICE============================================\n\n"RESET);
}
