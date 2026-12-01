#include "../gamble.h"

t_bool	prompt_begin_bj(t_wallet *wallet)
{
	int err = FALSE;
	char input[100];

	while (1)
	{
		if (err == FALSE)
		{
			print_bjs_banner();
			display_bjs(wallet);
		}
		printf("Type: "GREEN"b"RESET" to Bet or "RED"quit"RESET" to Quit: ");
		scanf("%s", input);
		if (!strcmp(input, "b") && wallet->balance >= wallet->bj->base_bet)
		{
			wallet->balance -= wallet->bj->base_bet;
			return (TRUE);
		}
		else if (!strcmp(input, "b"))
		{
			print_error("Not enough Balance");
			return (FALSE);
		}
		else if (!strcmp(input, "quit"))
			return (FALSE);
		else
		{
			err = 1;
			print_error("Wrong Input");
		}
	}
}

int	prompt_game_bj(t_wallet *wallet)
{
	int err = FALSE;
	int loose = FALSE;
	char input[100];
	t_bj *bj = wallet->bj;

	while (1)
	{
		if (err == FALSE)
		{
			print_all_bj(wallet);
			if (loose)
				return (LOOSE);
		}
		printf("Type: "GREEN"hit"RESET" or "GREEN"double"RESET" or "GREEN"stand"RESET": ");
		scanf("%s", input);
		if (!strcmp(input, "hit"))
		{
			calc_and_add_card(wallet, bj->deck_player, &bj->len_player_deck , &bj->player_ace_count, &bj->curr_player_sum);
			loose = bj->curr_player_sum > 21;
			err = FALSE;
		}
		else if (!strcmp(input, "stand"))
			return (STAND);
		else if (!strcmp(input, "double") && !bj->is_double)
		{
			wallet->balance -= bj->base_bet;
			bj->base_bet *= 2;
			bj->is_double = TRUE;
			calc_and_add_card(wallet, bj->deck_player, &bj->len_player_deck ,&bj->player_ace_count, &bj->curr_player_sum);
			loose = bj->curr_player_sum > 21;
			err = FALSE;
		}
		else
		{
			err = TRUE;
			print_error("Wrong Input");
		}
	}
}

void add_card_to_deck(t_wallet *wallet, int *deck, int *len)
{
	t_bj *bj = wallet->bj;

	deck[(*len)++] = bj->deck[bj->deck_idx++];
}
void begin_game_bj(t_wallet *wallet)
{
	t_bj *bj = wallet->bj;

	shuffle_cards(wallet);
	display_bjs(wallet);
	calc_and_add_card(wallet, bj->deck_dealer, &bj->len_dealer_deck ,&bj->dealer_ace_count, &bj->curr_dealer_sum);
	calc_and_add_card(wallet, bj->deck_player, &bj->len_player_deck ,&bj->player_ace_count, &bj->curr_player_sum);
	calc_and_add_card(wallet, bj->deck_player, &bj->len_player_deck ,&bj->player_ace_count, &bj->curr_player_sum);
}
int calc_bj_sum(int *deck, int idx)
{
	if (deck[idx] > 10)
		return (10);
	if (deck[idx] == 1)
		return 11;
	return (deck[idx]);
}

void calc_and_add_card(t_wallet *wallet, int *deck, int *len, int *ace, int *sum)
{
	add_card_to_deck(wallet, deck, len);
	*sum += calc_bj_sum(deck, *len - 1);
	if (deck[*len - 1] == 1)
		(*ace)++;
	if (*sum > 21 && *ace > 0)
	{
		*sum -= 10;
		(*ace)--;
	}
}
void dealer_draws(t_wallet *wallet)
{
	t_bj *bj = wallet->bj;
	
	while (bj->curr_dealer_sum < 17)
	{
		calc_and_add_card(wallet, bj->deck_dealer, &bj->len_dealer_deck ,&bj->dealer_ace_count, &bj->curr_dealer_sum);
		print_all_bj(wallet);
		fflush(stdout);
		sleep(3);
	}
}
int check_win_bj(t_wallet *wallet)
{
	t_bj *bj = wallet->bj;

	if (bj->curr_dealer_sum > 21)
		return (WIN);
	else if (bj->curr_dealer_sum > bj->curr_player_sum)
		return (LOOSE);
	else if (bj->curr_dealer_sum == bj->curr_player_sum)
		return (DRAW);
	else if (bj->curr_dealer_sum < bj->curr_player_sum)
		return (WIN);
	return (EXIT);
}
void reset_bj(t_wallet *wallet)
{
	t_bj *bj = wallet->bj;

	if (bj->is_double)
		bj->base_bet /= 2;
	memset(bj->deck_dealer, 0, 15 * 4);
	memset(bj->deck_player, 0, 15 * 4);
	bj->curr_dealer_sum = 0;
	bj->curr_player_sum = 0;
	bj->len_dealer_deck = 0;
	bj->len_player_deck = 0;
	bj->deck_idx = 0;
	bj->player_ace_count = 0;
	bj->dealer_ace_count = 0;
	bj->is_double = FALSE;
}
void handle_prompt_bj(t_wallet *wallet)
{
	int op;
	t_bj *bj = wallet->bj;

	op = prompt_game_bj(wallet);
	if (op == STAND)
	{
		dealer_draws(wallet);
	}
	if (op != LOOSE)
		op = check_win_bj(wallet);
	if (op == WIN)
	{
		wallet->balance += bj->base_bet * 2;
		print_win(bj->base_bet * 2);
	}
	else if (op == LOOSE)
		print_loose(bj->base_bet);
	else if (op == DRAW)
	{
		wallet->balance += bj->base_bet;
		printf("draw\n");
	}
	sleep(2);
}
void run_bj(t_wallet *wallet)
{
	while (1)
	{
		system("clear");
		if (!prompt_begin_bj(wallet))
			break;
		begin_game_bj(wallet);
		handle_prompt_bj(wallet);
		reset_bj(wallet);
	}
}

