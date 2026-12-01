#include "../gamble.h"

void	display_cards_bj(t_wallet *wallet, int *deck, int len)
{
	int	i;
	int	row;

	i = 0;
	row = 0;
	while (row < 5)
	{
		i = 0;
		printf("\t\t");
		while (i < len)
		{
			handle_display_cards_bj(wallet, deck, i, row);
			i++;
		}
		row++;
		printf("\n");
	}
}

void	handle_display_cards_bj(t_wallet *wallet, int *deck, int i, int row)
{
	int		start;
	int		end;
	int		card;
	int		positions[13][2] = {{0, 8}, {10, 16}, {18, 24}, {26, 33}, {35, 41},
								{43, 49}, {51, 57}, {59, 65}, {67, 73}, 
								{75, 83}, {85, 91}, {93, 99}, {101, 106}};

	card = deck[i];
	start = positions[card - 1][0];
	end = positions[card - 1][1];
	print_card_bj(wallet, start, end, row);
}

void	print_card_bj(t_wallet *wallet, int start, int end, int row)
{
	char	*to_print;

	to_print = substring(wallet->bj->font[row], start, end);
	printf("%s  ", to_print);
	free(to_print);
}