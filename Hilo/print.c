#include "../gamble.h"
#include "gamble.h"

void print_hilos_banner(void)
{
	printf(GREEN"\n\t=============================\n"RESET);
	printf(GREEN"\t ██░ ██  ██▓ ██▓     ▒█████  \n"RESET);
	printf(GREEN"\t▓██░ ██▒▓██▒▓██▒    ▒██▒  ██▒\n"RESET);
	printf(GREEN"\t▒██▀▀██░▒██▒▒██░    ▒██░  ██▒\n"RESET);
	printf(GREEN"\t░▓█ ░██ ░██░▒██░    ▒██   ██░\n"RESET);
	printf(GREEN"\t░▓█▒░██▓░██░░██████▒░ ████▓▒░\n"RESET);
	printf(GREEN"\t ▒ ░░▒░▒░▓  ░ ▒░▓  ░░ ▒░▒░▒░ \n"RESET);
	printf(GREEN"\t ▒ ░▒░ ░ ▒ ░░ ░ ▒  ░  ░ ▒ ▒░ \n"RESET);
	printf(GREEN"\t ░  ░░ ░ ▒ ░  ░ ░   ░ ░ ░ ▒  \n"RESET);
	printf(GREEN"\t ░  ░  ░ ░      ░  ░    ░ ░  \n"RESET);
	printf(GREEN"\t=============================\n"RESET);            
}

void display_hilo(t_wallet *wallet)
{
	printf(BLUE"\n==============================================HILO============================================\n"RESET);
	printf(BLUE"|"RESET" Balance: %20.2f | Bet Amount: %20.2f | Streak: %15d "BLUE"|"RESET"\n",
			wallet->balance, wallet->hilo->base_bet, wallet->hilo->streak);
	printf(BLUE"==============================================HILO============================================\n"RESET);
}

void display_hilos_stats(t_hilo *hilo)
{
	printf(PURPLE"\n   ===========================================STATS==================================\n"RESET);
	printf("   | "MAGENTA"     \t\t\tWin\t\t Multiplier\t      Probabiltity "RESET"|\n");
	printf("   | "MAGENTA"Current: "RESET" %20.2f | %20.2fx | %20.2f |\n", hilo->curr_win, hilo->curr_multi, hilo->curr_p);
	printf("   | "MAGENTA"Higher: "RESET"  %20.2f | %20.2fx | %20.2f |\n", hilo->next_win_h, hilo->next_multi_h, hilo->next_p_h);
	printf("   | "MAGENTA"Lower: "RESET"   %20.2f | %20.2fx | %20.2f |\n", hilo->next_win_l, hilo->next_multi_l, hilo->next_p_l);
	printf(PURPLE"   ===========================================STATS==================================\n"RESET);
}

void display_win_hilo(t_wallet *wallet)
{
	system("clear");
	print_hilos_banner();
	display_hilo(wallet);
	display_cards_hilo(wallet, 0);
	wallet->balance += wallet->hilo->curr_win;
	print_win(wallet->hilo->curr_win);
	system(WIN_SOUND);
	system("clear");
}

void prompt_hilo(t_wallet *wallet)
{
	printf(YELLOW"\t================================================\n"RESET);
	printf(" \n");
	printf(YELLOW"\t================================================\n"RESET);
	printf(SAVE_CURSOR);
	printf(MOVE_CURSOR_UP(2));
	prompt_base_bet(wallet);
	printf(RESTORE_CURSOR);
	system("clear");
}

void display_start_card(t_wallet *wallet)
{
	system("clear");
	print_hilos_banner();
	calc_hilo(wallet);
	display_hilo(wallet);
	display_cards_hilo(wallet, 1);
	display_hilos_stats(wallet->hilo);

}