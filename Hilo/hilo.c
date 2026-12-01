#include "gamble.h"

void reset_game_hilo(t_wallet *wallet, int *is_first_bet)
{
	*is_first_bet = 1;
	wallet->hilo->streak = 0;
	wallet->hilo->curr_p = 0;
	wallet->hilo->curr_multi = 0;
	wallet->hilo->curr_win = 0;
	memset(wallet->hilo->placed_cards, 0, 1000);
	wallet->hilo->curr_card = wallet->hilo->deck[rand() % 52];
	print_hilos_banner();
}

void free_hilo(t_hilo *hilo)
{
	free(hilo->deck);
	free(hilo->placed_cards);
	free_fonts(hilo->fonts);
}

void game_hilo(t_wallet *wallet)
{
	t_hilo hilo;

	system("clear");
	print_hilos_banner();
	init_hilo(wallet, &hilo);
	prompt_hilo(wallet);
	run_hilo(wallet);
	free_hilo(&hilo);
	system("clear");
}
