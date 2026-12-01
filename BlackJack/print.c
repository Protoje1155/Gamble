#include "../gamble.h"

void print_bjs_banner(void)
{
	printf(" ______    _____         ____       ____    __   ___    ________     ____       ____    __   ___  \n");
	printf("(_   _ \\  (_   _)       (    )     / ___)  () ) / __)  (___  ___)   (    )     / ___)  () ) / __) \n");
	printf("  ) (_) )   | |         / /\\ \\    / /      ( (_/ /         ) )      / /\\ \\    / /      ( (_/ /    \n");
	printf("  \\   _/    | |        ( (__) )  ( (       ()   (         ( (      ( (__) )  ( (       ()   (     \n");
	printf("  /  _ \\    | |   __    )    (   ( (       () /\\ \\     __  ) )      )    (   ( (       () /\\ \\    \n");
	printf(" _) (_) ) __| |___) )  /  /\\  \\   \\ \\___   ( (  \\ \\   ( (_/ /      /  /\\  \\   \\ \\___   ( (  \\ \\   \n");
	printf("(______/  \\________/  /__(  )__\\   \\____)  ()_)  \\_\\   \\___/      /__(  )__\\   \\____)  ()_)  \\_\\ \n");
}
void display_bjs(t_wallet *wallet)
{
	printf(BLUE"\n==============================================BLACKJACK============================================\n"RESET);
	printf(BLUE"|"RESET" Balance: %20.2f | Bet Amount: %20.2f "BLUE"|"RESET"\n",
			wallet->balance, wallet->bj->base_bet);
	printf(BLUE"==============================================BLACKJACK============================================\n\n"RESET);
}

void print_all_bj(t_wallet *wallet)
{
	t_bj *bj = wallet->bj;
	system("clear");
	print_bjs_banner();
	display_bjs(wallet);
	display_cards_bj(wallet, bj->deck_dealer, bj->len_dealer_deck);
	printf("Dealer Sum: %d\n", bj->curr_dealer_sum);
	print_chars(1, '\n');
	display_cards_bj(wallet, bj->deck_player, bj->len_player_deck);
	if (bj->player_ace_count > 0)
		printf("Player Sum: %d or %d\n", bj->curr_player_sum, bj->curr_player_sum - 10);
	else
		printf("Player Sum: %d\n", bj->curr_player_sum);
}