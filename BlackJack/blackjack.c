#include "../gamble.h"

void prompt_bj(t_wallet *wallet)
{
	printf(YELLOW "\t================================================\n" RESET);
	printf(" \n");
	printf(YELLOW "\t================================================\n" RESET);
	printf(MOVE_CURSOR_UP(2));
	prompt_base_bet(wallet);
	printf(RESTORE_CURSOR);
	system("clear");
}

void free_bj(t_wallet *wallet)
{
	free(wallet->bj->deck);
	free(wallet->bj->deck_player);
	free(wallet->bj->deck_dealer);
	free_fonts(wallet->bj->font);
}

void shuffle_cards(t_wallet *wallet)
{
	t_bj *bj = wallet->bj;
	int i = 0;
	int rand_i;
	int temp;

	while (i < 52)
	{
		rand_i = rand() % 52;
		temp = bj->deck[i];
		bj->deck[i] = bj->deck[rand_i];
		bj->deck[rand_i] = temp;
		i++;
	} 
}

void game_bj(t_wallet *wallet)
{
	t_bj	bj;

	system("clear");
	print_bjs_banner();
	wallet->gm = GM_BLACKJACK;
	wallet->bj = &bj;
	prompt_bj(wallet);
	init_bj(wallet);
	run_bj(wallet);
	free_bj(wallet);
	system("clear");
}