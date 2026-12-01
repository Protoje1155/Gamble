#include "../gamble.h"

void init_dice(t_dice *dice)
{
	dice->curr_p = ((float)dice->max - (float)dice->min + 1) / 1000;
	dice->curr_multi = calculate_multiplier(dice->curr_p);
	dice->curr_win = dice->curr_multi * dice->base_bet;
	dice->random = 499;
}