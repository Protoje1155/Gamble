#include "gamble.h"

t_bool	handle_base_bet(t_wallet *wallet)
{
	if (wallet->gm == GM_MINES)
	{
		if (wallet->mine->base_bet > 0 && wallet->mine->base_bet <= wallet->balance)
			return TRUE;
	}
	else if (wallet->gm == GM_DICE)
	{
		if (wallet->dice->base_bet > 0 && wallet->dice->base_bet <= wallet->balance)
			return TRUE;
	}
	else if (wallet->gm == GM_TOWER)
	{
		if (wallet->tower->base_bet > 0 && wallet->tower->base_bet <= wallet->balance)
			return TRUE;
	}
	else if (wallet->gm == GM_HILO)
	{
		if (wallet->hilo->base_bet > 0 && wallet->hilo->base_bet <= wallet->balance)
			return TRUE;
	}
	else if (wallet->gm == GM_LIMBO)
	{
		if (wallet->limbo->base_bet > 0 && wallet->limbo->base_bet <= wallet->balance)
			return TRUE;
	}
	else if (wallet->gm == GM_BLACKJACK)
	{
		if (wallet->bj->base_bet > 0 && wallet->bj->base_bet <= wallet->balance)
			return TRUE;
	}
	return (FALSE);
}
void	scan_base_bet(t_wallet *wallet)
{
	if (wallet->gm == GM_MINES)
		scanf("%f", &wallet->mine->base_bet);
	else if (wallet->gm == GM_DICE)
		scanf("%f", &wallet->dice->base_bet);
	else if (wallet->gm == GM_TOWER)
		scanf("%f", &wallet->tower->base_bet);
	else if (wallet->gm == GM_HILO)
		scanf("%f", &wallet->hilo->base_bet);
	else if (wallet->gm == GM_LIMBO)
		scanf("%f", &wallet->limbo->base_bet);
	else if (wallet->gm == GM_BLACKJACK)
		scanf("%f", &wallet->bj->base_bet);
}

void prompt_base_bet(t_wallet *wallet)
{
	while (1)
	{
		printf(YELLOW"\tBet Amount: "RESET);
		scan_base_bet(wallet);
		if (handle_base_bet(wallet))
			break;
		printf(RED"\tERROR: Number should be between 0 and balance.\n"RESET);
	}
}