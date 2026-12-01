#include "gamble.h"

int	*init_deck(void)
{
	int	i;
	int	num;
	int	count;
	int	*deck;

	i = 0;
	num = 1;
	count = 0;
	deck = malloc(sizeof(int) * 52);
	if (!deck)
		clean_exit(-2);
	while (i < 52)
	{
		if (count == 4)
		{
			num++;
			count = 0;
		}
		deck[i] = num;
		i++;
		count++;
	}
	return (deck);
}
int	*alloc_placed_cards(t_wallet *wallet)
{
	int	*played_cards;

	played_cards = malloc(sizeof(int) * 1000);
	if (!played_cards)
	{
		free(wallet->hilo->deck);
		clean_exit(-2);
	}
	return (played_cards);
}

void	init_hilo(t_wallet *wallet, t_hilo *hilo)
{
	wallet->hilo = hilo;
	wallet->gm = GM_HILO;
	hilo->deck = init_deck();
	hilo->placed_cards = alloc_placed_cards(wallet);
	hilo->fonts = init_fonts_hilo(wallet);
	wallet->hilo->curr_card = wallet->hilo->deck[rand() % 52];
	wallet->hilo->curr_p = 0;
	wallet->hilo->curr_multi = 0;
	wallet->hilo->curr_win = 0;
	wallet->hilo->streak = 0;
	wallet->hilo->next_card = 0;
	wallet->hilo->next_p_h = 0;
	wallet->hilo->next_p_l = 0;
	wallet->hilo->next_win_h = 0;
	wallet->hilo->next_win_l = 0;
	wallet->hilo->flag = FALSE;
	memset(wallet->hilo->placed_cards, 0, 1000);
}

char	**init_fonts_hilo(t_wallet *wallet)
{
	char	**fonts;
	int		i;
	char	*l1 = "    _      ____    _____   _  _     ____     __     _____    ___     ___    _  ___        _    ___    _  __";
	char	*l2 = "   / \\    |___ \\  |___ /  | || |   | ___|   / /_   |___  |  ( _ )   / _ \\  / |/ _ \\      | |  / _ \\  | |/ /";  
	char	*l3 = "  / _ \\     __) |   |_ \\  | || |_  |___ \\  | '_ \\     / /   / _ \\  | (_) | | | | | |  _  | | | | | | | ' / "; 
	char	*l4 = " / ___ \\   / __/   ___) | |__   _|  ___) | | (_) |   / /   | (_) |  \\__, | | | |_| | | |_| | | |_| | | . \\ "; 
	char	*l5 = "/_/   \\_\\ |_____| |____/     |_|   |____/   \\___/   /_/     \\___/     /_/  |_|\\___/   \\___/   \\__\\_\\ |_|\\_\\";

	i = 0;
	fonts = malloc(sizeof(char *) * 6);
	if (!fonts)
	{
		free(wallet->hilo->deck);
		free(wallet->hilo->placed_cards);
		clean_exit(-2);
	}
	fonts[i++] = strdup(l1);
	fonts[i++] = strdup(l2);
	fonts[i++] = strdup(l3);
	fonts[i++] = strdup(l4);
	fonts[i++] = strdup(l5);
	fonts[i] = NULL;
	return (fonts);
}

