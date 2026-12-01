#include "../gamble.h"

int	calc_true_amount(t_wallet *wallet, int flag)
{
	int	i;
	int	num;

	i = 0;
	num = 0;
	while (i < 52)
	{
		if (flag == 0 && wallet->hilo->deck[i] > wallet->hilo->curr_card)
			num++;
		else if (flag == 1 && wallet->hilo->deck[i] <= wallet->hilo->curr_card)
			num++;
		i++;
	}
	return (num);
}
void calc_next_hilo(t_wallet *wallet)
{
	wallet->hilo->next_multi_h = calculate_multiplier(wallet->hilo->next_p_h);
	wallet->hilo->next_multi_l = calculate_multiplier(wallet->hilo->next_p_l);
	wallet->hilo->next_win_h = wallet->hilo->next_multi_h
		* wallet->hilo->base_bet;
	wallet->hilo->next_win_l = wallet->hilo->next_multi_l
		* wallet->hilo->base_bet;
}
void	calc_hilo(t_wallet *wallet)
{
	int	num_h;
	int	num_l;

	if (wallet->hilo->curr_card == 13)
	{
		wallet->hilo->next_p_h = (float)4 / 52;
		wallet->hilo->next_p_l = 1 - wallet->hilo->next_p_h;
		wallet->hilo->gm = 1;
	}
	else if (wallet->hilo->curr_card == 1)
	{
		wallet->hilo->next_p_l = (float)4 / 52;
		wallet->hilo->next_p_h = 1 - wallet->hilo->next_p_l;
		wallet->hilo->gm = 2;
	}
	else
	{
		num_h = calc_true_amount(wallet, 0);
		num_l = calc_true_amount(wallet, 1);
		wallet->hilo->next_p_h = (float)num_h / 52;
		wallet->hilo->next_p_l = (float)num_l / 52;
		wallet->hilo->gm = 3;
	}
	calc_next_hilo(wallet);
}
