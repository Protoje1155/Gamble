#include "gamble.h"

t_bool is_enough_balance_for_bet_limbo(t_wallet *wallet)
{
	if (wallet->balance < wallet->limbo->base_bet)
		return (FALSE);
	return (TRUE);
}

t_bool is_enough_balance_for_bet_mines(t_wallet *wallet)
{
	if (wallet->balance < wallet->mine->base_bet)
		return (FALSE);
	return (TRUE);
}
t_bool is_enough_balance_for_bet_dice(t_wallet *wallet)
{
	if (wallet->balance < wallet->dice->base_bet)
		return (FALSE);
	return (TRUE);
}
t_bool is_enough_balance_for_bet_tower(t_wallet *wallet)
{
	if (wallet->balance < wallet->tower->base_bet)
		return (FALSE);
	return (TRUE);
}

t_bool is_enough_balance_for_bet_hilo(t_wallet *wallet)
{
	if (wallet->balance < wallet->hilo->base_bet)
		return (FALSE);
	return (TRUE);
}
t_bool is_enough_balance_for_bet(t_wallet *wallet, char *input)
{
	if (!strcmp(input, "mines"))
	{
		if (is_enough_balance_for_bet_mines(wallet))
			return (TRUE);
	}
	else if (!strcmp(input, "dice"))
	{
		if (is_enough_balance_for_bet_dice(wallet))
			return (TRUE);
	}
	else if (!strcmp(input, "tower"))
	{
		if (is_enough_balance_for_bet_tower(wallet))
			return (TRUE);
	}
	else if (!strcmp(input, "hilo"))
	{
		if (is_enough_balance_for_bet_hilo(wallet))
			return (TRUE);
	}
	else if (!strcmp(input, "limbo"))
	{
		if (is_enough_balance_for_bet_limbo(wallet))
			return (TRUE);
	}
	print_error("Not enough balance");
	return (FALSE);
}