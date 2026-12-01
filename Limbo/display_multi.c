#include "gamble.h"

void display_limbos_multi(t_wallet *wallet)
{
	t_limbo *limbo = wallet->limbo;

	if (limbo->flag == FALSE)
	{
		print_multi_static(wallet);
		limbo->flag = TRUE;
	}
	else if (limbo->flag == TRUE)
	{
		print_multi_animation(wallet);
		limbo->flag = FALSE;
	}
	memset(limbo->multi_chars, '\0', 50);
}

void print_multi_static(t_wallet *wallet)
{
	char *s = "1.00x";
	t_limbo *limbo = wallet->limbo;

	ft_store_string(limbo->multi_chars, s);
	display_multi(wallet);
}

void print_multi_animation(t_wallet *wallet)
{
	t_limbo *limbo = wallet->limbo;
    float start = 1.0;
    float current;
    float increment;
    float exponent = 0;
	float target = limbo->next_multi;
    increment = 0.1;

	animation_limbo(wallet, start);
    while (1)
    {
        current = start * exp(exponent);
        if (current >= target)
            break;
        animation_limbo(wallet, current);
        exponent += increment;
		usleep(30000);
    }
	animation_limbo(wallet, target);
	usleep(100000);
}

void convert_multi_limbo(t_wallet *wallet)
{
	t_limbo *limbo = wallet->limbo;
	int convert = floor(limbo->next_multi * 100);
	convert_str(wallet, convert);
}

void display_multi(t_wallet *wallet)
{
	int i = 0;
	int row = 0;
	t_limbo *limbo = wallet->limbo;
	while (row < 6)
	{
		i = 0;
		printf("\t\t\t\t\t");
		while (limbo->multi_chars[i])
		{
			handle_display_multi_limbo(wallet, i, row);
			i++;
		}
		row++;
		printf("\n");
	}
}


void	handle_display_multi_limbo(t_wallet *wallet, int i, int row)
{
	int		start;
	int		end;
	int		multi_pos;
	int		positions[12][2] = {{0, 6}, {8, 10}, {12, 18}, {20, 26}, {28, 35},
								{37, 43}, {45, 51}, {53, 59}, {61, 67}, 
								{69, 75}, {77, 79}, {81, 86}};

	multi_pos = calc_pos_font_limbo(wallet, i);
	start = positions[multi_pos][0];
	end = positions[multi_pos][1];
	print_multi(wallet, start, end, row);
}

void	print_multi(t_wallet *wallet, int start, int end, int row)
{
	char	*to_print;

	to_print = substring(wallet->limbo->font[row], start, end);
	printf("%s ", to_print);
	free(to_print);
}