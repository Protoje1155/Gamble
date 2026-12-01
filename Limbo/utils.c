#include "gamble.h"

char *int_to_str(int convert)
{
	int i = 0;
	int j = 0;
	char tmp;
	char *s = malloc(sizeof(char) * 30);
	if (!s)
		return NULL;
	while (convert != 0)
	{
		s[i++] = (convert % 10) + '0';
		convert /= 10;
	}
	s[i] = '\0';
	while (j < i / 2)
	{
		tmp = s[j];
		s[j] = s[i - j - 1];
		s[i - j - 1] = tmp;
		j++;
	}
	return (s);
}

int calc_pos_font_limbo(t_wallet *wallet, int i)
{
	t_limbo *limbo = wallet->limbo;
	char c = limbo->multi_chars[i];
	char *str = malloc(2);
	int pos = 0;
	if (!str)
	{
		free_limbo(wallet);
		clean_exit(-2);
	}
	str[0] = c;
	str[1] = '\0';
	if (isdigit(c))
		pos = atoi(str);
	else if (c == 'x')
		pos = 11;
	else if (c == '.')
		pos = 10;
	free(str);
	return (pos);
}

void convert_str(t_wallet *wallet, int convert)
{
	char *str = int_to_str(convert);
	int last = 0;
	int i = 0;
	int j = 0;
	t_limbo *limbo = wallet->limbo;

	while (str[last])
		last++;
	last -= 2;
	while (str[i])
	{
		if (i == last)
			limbo->multi_chars[j++] = '.';
		limbo->multi_chars[j++] = str[i++];
	}
	limbo->multi_chars[j++] = 'x';
	limbo->multi_chars[j] = '\0';
	free(str);
}


void animation_limbo(t_wallet *wallet, float num)
{
	t_limbo *limbo = wallet->limbo;
	limbo->next_multi = num;
	convert_multi_limbo(wallet);
	system("clear");
	print_limbos_banner();
	display_limbos(wallet);
	display_multi(wallet);
}
