#include "../gamble.h"


void init_bj(t_wallet *wallet)
{
	t_bj *bj = wallet->bj;

	bj->curr_dealer_sum = 0;
	bj->curr_player_sum = 0;
	bj->deck = init_deck();
	bj->font = init_fonts_bj(wallet);
	bj->deck_idx = 0;
	bj->is_double = FALSE;
	
	bj->len_dealer_deck = 0;
	bj->len_player_deck = 0;
	bj->player_ace_count = 0;
	bj->dealer_ace_count = 0;
	bj->deck_dealer = alloc_deck();
	bj->deck_player = alloc_deck();
	memset(bj->deck_dealer, 0, 15 * 4);
	memset(bj->deck_player, 0, 15 * 4);
}

char	**init_fonts_bj(t_wallet *wallet)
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
		free(wallet->bj->deck);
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

int *alloc_deck(void)
{
	int *deck;

	deck = malloc(sizeof(int) * 15);
	if (!deck)
		return NULL;
	return (deck);
}

