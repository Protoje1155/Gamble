#include "gamble.h"

void print_limbos_banner(void)
{
	printf(GREEN"\n\t================================================\n"RESET);
	printf(GREEN"\t __                       __                \n");
	printf(GREEN"\t/\\ \\       __            /\\ \\               \n");
	printf(GREEN"\t\\ \\ \\     /\\_\\    ___ ___\\ \\ \\____    ___   \n");
	printf(GREEN"\t \\ \\ \\  __\\/\\ \\ /' __` __`\\ \\ '__`\\  / __`\\ \n");
	printf(GREEN"\t  \\ \\ \\L\\ \\ \\ \\/\\ \\/\\ \\/\\ \\ \\ \\L\\ \\/\\ \\L\\ \\\n");
	printf(GREEN"\t   \\ \\____/ \\ \\_\\ \\_\\ \\_\\ \\_\\ \\_,__/\\ \\____/\n");
	printf(GREEN"\t    \\/___/   \\/_/\\/_/\\/_/\\/_/\\/___/  \\\\/___/ \n");
	printf(GREEN"\t================================================\n"RESET);
}

void display_stats_limbo(t_wallet *wallet)
{
	printf(PURPLE"\t=========================================STATS=========================================\n"RESET);
	printf("\t| Your Multiplier: %22.2fx |\tNext Win: %27.2f |\n", wallet->limbo->base_multi, wallet->limbo->curr_win);
	printf(PURPLE"\t=========================================STATS=========================================\n"RESET);
}

void display_limbos(t_wallet *wallet)
{
	printf(BLUE"\n==============================================LIMBO============================================\n"RESET);
	printf(BLUE"|"RESET" Balance: %10.2f | Bet Amount: %10.2f | Probability to Win: %22.5f%% "BLUE"|"RESET"\n",
			wallet->balance, wallet->limbo->base_bet, wallet->limbo->curr_p * 100);
	printf(BLUE"==============================================LIMBO============================================\n\n"RESET);
}