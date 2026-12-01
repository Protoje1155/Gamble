#include "gamble.h"

int check_win_hilo(t_wallet *wallet, int flag)
{
	int	gm;
	int	curr_card;
	int	next_card;
	int	win;

	gm = wallet->hilo->gm;
	curr_card = wallet->hilo->curr_card;
	next_card = wallet->hilo->deck[rand() % 52];
	wallet->hilo->next_card = next_card;
	if (flag == LOWER)
	{
		win = (gm == 1 && curr_card > next_card) || 
			(gm == 2 && curr_card == next_card) || 
			(gm == 3 && curr_card >= next_card);
	}
	else if (flag == HIGHER)
	{
		win = (gm == 1 && curr_card == next_card) ||
			(gm == 2 && curr_card < next_card) ||
			(gm == 3 && curr_card <= next_card);
	}
	return (win ? WIN : LOOSE);
}

void	handle_bet_hilo(t_wallet *wallet, int *is_first_bet, int flag)
{
	int	op;

	op = (flag == HIGHER) ? check_win_hilo(wallet, HIGHER) : check_win_hilo(wallet, LOWER);
	if (op == WIN)
		win_hilo(wallet, is_first_bet, flag);
	else if (op == LOOSE)
		loose_hilo(wallet, is_first_bet);
}

void	loose_hilo(t_wallet *wallet, int *is_first_bet)
{
	system("clear");
	print_hilos_banner();
	display_hilo(wallet);
	wallet->hilo->placed_cards[wallet->hilo->streak + 1] = wallet->hilo->next_card;
	wallet->hilo->streak++;
	wallet->hilo->flag = TRUE;
	display_cards_hilo(wallet, 0);
	wallet->hilo->flag = FALSE;
	print_loose(wallet->hilo->base_bet);
	system(LOSE_SOUND);
	reset_game_hilo(wallet, is_first_bet);
	system("clear");
}

void	win_hilo(t_wallet *wallet, int *is_first_bet, int flag)
{
	system("clear");
	print_hilos_banner();
	wallet->hilo->curr_card = wallet->hilo->next_card;
	if (*is_first_bet && flag == HIGHER)
		wallet->hilo->curr_p = wallet->hilo->next_p_h;
	else if (*is_first_bet && flag == LOWER)
		wallet->hilo->curr_p = wallet->hilo->next_p_l;
	else if (!(*is_first_bet) && flag == HIGHER)
		wallet->hilo->curr_p *= wallet->hilo->next_p_h;
	else if (!(*is_first_bet) && flag == LOWER)
		wallet->hilo->curr_p *= wallet->hilo->next_p_l;	
	*is_first_bet = 0;
	wallet->hilo->placed_cards[wallet->hilo->streak + 1] = wallet->hilo->curr_card;
	wallet->hilo->curr_multi = calculate_multiplier(wallet->hilo->curr_p);
	wallet->hilo->curr_win = wallet->hilo->base_bet * wallet->hilo->curr_multi;
	wallet->hilo->streak++;
}
