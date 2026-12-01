#include "gamble.h"


void print_error(char *msg)
{
	printf(RED"ERROR: %s.\n"RESET, msg);
}
void print_gamble_banner(void)
{
	printf(PURPLE"\n  /$$$$$$   /$$$$$$  /$$      /$$ /$$$$$$$  /$$       /$$$$$$$$\n"
		" /$$__  $$ /$$__  $$| $$$    /$$$| $$__  $$| $$      | $$_____/\n"
		"| $$  \\__/| $$  \\ $$| $$$$  /$$$$| $$  \\ $$| $$      | $$\n"
		"| $$ /$$$$| $$$$$$$$| $$ $$/$$ $$| $$$$$$$ | $$      | $$$$$\n"
		"| $$|_  $$| $$__  $$| $$  $$$| $$| $$__  $$| $$      | $$__/\n"
		"| $$  \\ $$| $$  | $$| $$\\  $ | $$| $$  \\ $$| $$      | $$\n"
		"|  $$$$$$/| $$  | $$| $$ \\/  | $$| $$$$$$$/| $$$$$$$$| $$$$$$$$\n"
		" \\______/ |__/  |__/|__/     |__/|_______/ |________/|________/\n"RESET);
}
void print_balance_centered(t_wallet *wallet)
{
    printf(YELLOW"\n ============================================================================\n");
    printf(YELLOW" WALLET |  Balance: %21.2f |  Vault: %23.2f |\n", wallet->balance, wallet->vault);
    printf(YELLOW" ============================================================================\n\n"RESET);
}
void print_win(float win)
{
	printf(GREEN "\t\t\t\t===============Win================\n");
	printf("\t\t\t\t\t%12.2f\n", win);
	printf(GREEN "\t\t\t\t===============Win================\n"RESET);
}

void print_loose(float base_bet)
{
	printf(RED "\t\t\t\t===============Loose================\n" RESET);
	printf(RED "\t\t\t\t\t%12.2f\n"RESET, base_bet);
	printf(RED "\t\t\t\t===============Loose================\n" RESET);
}