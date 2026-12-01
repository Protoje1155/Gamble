#include "gamble.h"

int	process_input_pos_mines(char *input, int *pos)
{
	int	i;
	int	num;

	i = -1;
	num = 0;
	while (input[++i])
	{
		if (!isdigit(input[i]))
			return (WRONG_INPUT);
	}
	num = atoi(input);
	if (num < 0 || num > 24)
		return (WRONG_INPUT);
	else
	{
		*pos = num;
		return (RDY_TO_PLACE);
	}
}

int	prompt_mines(t_wallet *wallet, int *pos)
{
	char	input[100];

	while (1)
	{
		printf("Type " GREEN "(0-24)" RESET " to Bet or " GREEN "cash" RESET " for Cashout or " GREEN "quit" RESET " to Exit: ");
		scanf("%s", input);
		if (!strcmp(input, "cash") && wallet->mine->curr_win == 0)
			print_error("Game has not started");
		else if (!strcmp(input, "cash"))
			return (CASHOUT);
		else if (!strcmp(input, "quit"))
			return (EXIT);
		if (process_input_pos_mines(input, pos) == WRONG_INPUT)
			print_error("Wrong input");
		else if (!is_mine_at_position(wallet->mine->player_table, *pos))
			print_error("You selected this position already");
		else
			return (RDY_TO_PLACE);
	}

}

int	place_juwel_mines(t_mine *mine, int pos)
{
	if (is_mine_at_position(mine->table, pos))
	{
		place_at_pos_mines(mine->player_table, pos, MINE);
		return (LOOSE);
	}
	place_at_pos_mines(mine->player_table, pos, JUWEL);
	profit_mines(mine);
	return (WIN);
}

void	start_mines_game(t_wallet *wallet, int *flag, int pos)
{
	int	op;

	if (*flag == TRUE)
		wallet->balance -= wallet->mine->base_bet;
	*flag = FALSE;
	op = place_juwel_mines(wallet->mine, pos);
	if (op == LOOSE)
		loose_mines(wallet, flag);
	else if (op == WIN)
		win_mines(wallet->mine);
}
int handle_prompt_mines(t_wallet *wallet, t_bool *is_first_bet)
{
	int op;
	int pos;

	op = prompt_mines(wallet, &pos);
	if (op == RDY_TO_PLACE && !is_enough_balance_for_bet(wallet, "mines"))
		return (EXIT);
	else if (op == RDY_TO_PLACE)
		start_mines_game(wallet, is_first_bet, pos);
	else if (op == CASHOUT)
		cashout_mines(wallet, is_first_bet);
	else if (op == WRONG_INPUT)
		print_error("Wrong input");
	else if (op == EXIT)
		return (EXIT);
	return (DO_NOTHING);
}
void	run_mines(t_wallet *wallet)
{
	int		op;
	t_bool	is_first_bet;

	is_first_bet = TRUE;
	while (1)
	{
		print_mines_banner();
		display_mines(wallet);
		print_table_mines(wallet->mine->player_table);
		display_mines_stats(wallet->mine);
		op = handle_prompt_mines(wallet, &is_first_bet);
		if (op == EXIT)
			break ;
	}
}
