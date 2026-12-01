#include "gamble.h"

void	display_cards_hilo(t_wallet *wallet, int flag)
{
	int	streak;
	int	i;
	int	row;

	streak = wallet->hilo->streak + 1;
	i = 0;
	row = 0;
	while (row < 5)
	{
		i = 0;
		if (flag == 1)
			printf("\t\t\t\t\t    ");
		while (i < streak)
		{
			handle_display_cards_hilo(wallet, i, row);
			i++;
		}
		row++;
		printf("\n");
	}
}

char	*substring(char *str, int start, int end)
{
	char	*substr;
	int		length;
	int		substr_length;

	length = strlen(str);
	if (start < 0 || end >= length || start > end)
		return (NULL);
	substr_length = end - start + 1;
	substr = malloc(substr_length + 1);
	if (substr == NULL)
		return (NULL);
	strncpy(substr, str + start, substr_length);
	substr[substr_length] = '\0';
	return (substr);
}

void	handle_display_cards_hilo(t_wallet *wallet, int i, int row)
{
	int		start;
	int		end;
	char	*color;
	int		card;
	int		positions[13][2] = {{0, 8}, {10, 16}, {18, 24}, {26, 33}, {35, 41},
								{43, 49}, {51, 57}, {59, 65}, {67, 73}, 
								{75, 83}, {85, 91}, {93, 99}, {101, 106}};

	color = calc_color(wallet, i);
	card = wallet->hilo->placed_cards[i];
	start = positions[card - 1][0];
	end = positions[card - 1][1];
	print_card(wallet, start, end, row, color);
}

char	*calc_color(t_wallet *wallet, int i)
{
	char	*color;

	(void)wallet;
	if (i == 0)
		color = GRAY;
	else if (wallet->hilo->flag == TRUE && i == wallet->hilo->streak)
		color = RED;
	else
		color = GREEN;
	return (color);
}

void	print_card(t_wallet *wallet, int start, int end, int row, char *color)
{
	char	*to_print;

	to_print = substring(wallet->hilo->fonts[row], start, end);
	printf("%s%s%s ", color, to_print, RESET);
	free(to_print);
}
