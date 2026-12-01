#include "../gamble.h"


void animation_dice(t_wallet *wallet)
{
	int tmp_rand = 499;
	int tmp_rand_bevor = 0;

	while (wallet->util.i < 3)
	{
		tmp_rand_bevor = tmp_rand;
		tmp_rand = rand() % 1000;
		print_new_dice(wallet, tmp_rand, tmp_rand_bevor);
		wallet->util.i++;
	}
	print_new_dice(wallet, wallet->dice->random, tmp_rand);
	wallet->util.i = 0;
}

void	print_new_dice(t_wallet *wallet, int tmp_rand, int tmp_rand_bevor)
{
	int x;
	int increment;
	int f = 0;
	int step = 5;

	if (tmp_rand < tmp_rand_bevor)
		increment  = -step;
	else
		increment = step;
	x = tmp_rand_bevor;
	while (f != tmp_rand)
	{
		f = x;
		display_whole_dice(wallet, f);
		usleep(7000);
		if ((increment > 0 && x + increment > tmp_rand) ||
            (increment < 0 && x + increment < tmp_rand))
		{
            increment = tmp_rand - x;
        }
        x += increment;
	}
}
void display_whole_dice(t_wallet *wallet, int num)
{
	printf(CLEAR_SCREEN);
	printf(MOVE_CURSOR(1, 1));
	
	print_dices_banner();
	display_dices(wallet);
	print_dice(wallet->dice);
	print_arrow_dice(num);
	fflush(stdout);
}