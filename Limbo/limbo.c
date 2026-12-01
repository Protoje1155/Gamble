#include "gamble.h"
void ft_store_string(char *dst, char *src)
{
	int i = 0;
	while (src[i])
	{
		dst[i] = src[i];
		i++;
	}
}
void free_limbo(t_wallet *wallet)
{
	free_fonts(wallet->limbo->font);
	free(wallet->limbo->multi_chars);
}
void game_limbo(t_wallet *wallet)
{
	t_limbo limbo;

	system("clear");
	print_limbos_banner();
	wallet->gm = GM_LIMBO;
	wallet->limbo = &limbo;
	prompt_begin_limbo(wallet);
	init_limbo(wallet);
	run_limbo(wallet);
	free_limbo(wallet);
	system("clear");
}