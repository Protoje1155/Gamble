#include "../gamble.h"
#include "gamble.h"

void print_towers_banner(void)
{
	printf(GREEN "\n\t=====================================================\n"RESET);
    printf(GREEN"\t___________________  __      _______________________\n"
           "\t\\__    ___/\\_____  \\/  \\    /  \\_   _____/\\______   \\\n"
           "\t  |    |    /   |   \\   \\/\\/   /|    __)_  |       _/\n"
           "\t  |    |   /    |    \\        / |        \\ |    |   \\\n"
           "\t  |____|   \\_______  /\\__/\\  / /_______  / |____|_  /\n"
           "\t                   \\/      \\/          \\/         \\/\n"RESET);
	printf(GREEN "\t=====================================================\n\n"RESET);
}

void display_tower_stats(t_tower *tower)
{
	printf(PURPLE"   ===========================================STATS=========================================\n"RESET);
	printf("   | "MAGENTA"Current Stats\t\t\t\t"RESET"| "MAGENTA"Upcoming Stats"RESET"\t\t\t   |\n"RESET);
	printf("   | Current Win: %28.2f  | Next Win: %29.2f  |\n",  tower->curr_win, tower->next_win);
	printf("   | Current Multiplier: %21.2fx | Next Multiplier: %22.2fx |\n", tower->curr_multi, tower->next_multi);
	printf(PURPLE"   ===========================================STATS=========================================\n"RESET);
}

void display_towers(t_wallet *wallet)
{
	printf(BLUE"==============================================TOWER============================================\n"RESET);
	printf(BLUE"|"RESET" Balance: %10.2f | Bet Amount: %10.2f | Probability to Win: %10.4f%% | "PURPLE"Level: %3d "RESET""BLUE"|"RESET"\n", 
			wallet->balance, wallet->tower->base_bet, wallet->tower->next_p * 100, wallet->tower->level + 1);
	printf(BLUE"==============================================TOWER============================================\n"RESET);
}

void	print_table_tower(t_wallet *wallet, int **table)
{
	int row = 0;

	while (row < 8)
	{
		printf("\t\t\t\t        ");
		print_tower(wallet, table, row);
		if (row == 7)
			printf("\n");
		else
			printf("\n\n");
		row++;
	}
}

void print_tower(t_wallet *wallet, int **table, int row)
{
	int col = 0;
	int count = 0;
	char *color;

	while (col < 4 * wallet->tower->x)
	{
		if (count == 4)
		{
			printf(" ");
			count = 0;
		}
		color = calc_color_mines(table, row, col);
		printf("%s█%s", color, RESET);
		count += 1;
		col++;
	}
}