#include "../gamble.h"

void	print_table_mines(int **table)
{
	int row = 0;
	static int i = 0;


	while (row < 5)
	{
		if (i == 0)
			print_index_mines(&i);
		print_chars(34, ' ');
		print_mines(table, row);
		if (row == 4)
			printf("\n");
		else
		{
			printf("\n");
			print_index_mines(&i);
		}
		row++;
	}
	i = 0;
}
void print_index_mines(int *i)
{
	int count = -1;
	int spaces = 2;
	int j = -1;

	if (*i > 9)
		spaces--;
	
	print_chars(34, ' ');
	while (++count < 5)
	{
		j = -1;
		while (++j < spaces)
			printf(" ");
		printf(ORANGE"%d"RESET, (*i)++);
		if (spaces == 2 && *i < 10)
			spaces += 3;
		if (spaces == 1 && *i > 9)
			spaces += 3;
		
	}
		
	printf("\n");
}
char *calc_color_mines(int **table, int row, int col)
{
	char *color;

	if (table[row][(col / 4)] == 0)
		color = GREEN;
	else if (table[row][(col / 4)] == 1)
		color = RED;
	else if (table[row][(col / 4)] == 2)
		color = GRAY;
	return color;
}
void print_mines(int **table, int row)
{
	int col = 0;
	int count = 0;
	char *color;

	while (col < 20)
	{
		if (count == 4)
		{
			printf("  ");
			count = 0;
		}
		color = calc_color_mines(table, row, col);
		printf("%s█%s", color, RESET);
		count += 1;
		col++;
	}
}

void	display_mines(t_wallet *wallet)
{
	printf(BLUE"\n==============================================MINES============================================\n"RESET);
	printf(BLUE"|"RESET" Balance: %10.2f | Bet Amount: %10.2f | Probability to Win: %10.4f%% | Mines: %3d "BLUE"|"RESET"\n",
			wallet->balance, wallet->mine->base_bet, wallet->mine->next_p * 100, wallet->mine->mines);
	printf(BLUE"==============================================MINES============================================\n\n"RESET);
}

void	display_mines_stats(t_mine *mine)
{
	printf(PURPLE"\n   ===========================================STATS=========================================\n"RESET);
	printf("   | "MAGENTA"Current Stats\t\t\t\t"RESET"| "MAGENTA"Upcoming Stats"RESET"\t\t\t   |\n"RESET);
	printf("   | Current Win: %28.2f  | Next Win: %29.2f  |\n",  mine->curr_win, mine->next_win);
	printf("   | Current Multiplier: %21.2fx | Next Multiplier: %22.2fx |\n", mine->curr_multi, mine->next_multi);
	printf(PURPLE"   ===========================================STATS=========================================\n"RESET);
}

void	print_mines_banner(void)
{
	printf(GREEN "\n\t================================================\n"RESET);
    printf(GREEN"         .        :   ::::::.    :::..,:::::: .::::::. \n"
           "         ;;,.    ;;;  ;;;`;;;;,  `;;;;;;;'''';;;`    `\n"
           "         [[[[, ,[[[[, [[[  [[[[[. '[[ [[cccc '[==/[[[[,\n"
           "         $$$$$$$$\"$$$ $$$  $$$ \"Y$c$$ $$\"\"\"\"   '''    $\n"
           "         888 Y88\" 888o888  888    Y88 888oo,__88b    dP\n"
           "         MMM  M'  \"MMMMMM  MMM     YM \"\"\"\"YUMMM\"YMmMY\"\n"RESET);
	printf(GREEN "\t================================================\n"RESET);
}