#include "gamble.h"

void init_limbo(t_wallet *wallet)
{
	t_limbo *limbo = wallet->limbo;
	
	limbo->random = 0;
	limbo->curr_p = 1 / limbo->base_multi;
	limbo->curr_multi = calculate_multiplier(limbo->curr_p);
	limbo->curr_win = limbo->curr_multi * limbo->base_bet;
	limbo->next_p = 0;
	limbo->next_multi = 0;
	limbo->font = init_font_limbo();
	limbo->multi_chars = init_multi_chars_limbo(wallet);
	limbo->flag = FALSE;
}
char	**init_font_limbo(void)
{
	char	**font;
	int		i = 0;
	char	*l1 = "  ___    _   ____    _____      _     ____      __    _____    ___     ___             ";
	char	*l2 = " / _ \\  / | (___ \\  (__  /    /  |   |  __)    / /   (___  )  /   \\   / _ \\            ";
	char	*l3 = "| | | | - |   __) )   / /    / o |_  | |__    / /_     _/ /   \\ O /  ( (_) |      _  _ ";
	char	*l4 = "| | | | | |  / __/   (__ \\  /__   _) |___ \\  | '_ \\   (  _)   / _ \\   \\__, |     ( \\/ )";
	char	*l5 = "| |_| | | | | |___   ___) )    | |    ___) ) | (_) )  / /    ( (_) )    / /   _   )  ( ";
	char	*l6 = " \\___/  |_| |_____) (____/     |_|   (____/   \\___/  /_/      \\___/    /_/   (_) (_/\\_)";
	
	font = malloc(sizeof(char *) * (7));
	if (!font)
		clean_exit(-2);
	font[i++] = strdup(l1);
	font[i++] = strdup(l2);
	font[i++] = strdup(l3);
	font[i++] = strdup(l4);
	font[i++] = strdup(l5);
	font[i++] = strdup(l6);
	font[i] = NULL;
	return (font);
}

char	*init_multi_chars_limbo(t_wallet *wallet)
{
	char *multi_char;
	
	multi_char = malloc(sizeof(char) * (50));
	if (!multi_char)
	{
		free(wallet->limbo->font);
		clean_exit(-2);
	}
	memset(multi_char, '\0', 50);
	return (multi_char);
}