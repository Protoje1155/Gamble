#include "../gamble.h"

int	handle_pos_tower(t_wallet *wallet, int *flag, int *pos, char *input)
{
	int num, i = -1;

	while (input[++i])
	{
		if (!isdigit(input[i]))
			return WRONG_INPUT;
	}
	num = atoi(input);
	if (num < 0 || num > wallet->tower->x - 1)
		return WRONG_INPUT;
	else
	{
		*pos = num;
		if (*flag == TRUE)
			wallet->balance -= wallet->tower->base_bet;
		*flag = FALSE;
		return (RDY_TO_PLACE);
	}
}
int  prompt_game_tower(t_wallet *wallet, int *pos, int *flag)
{
	char input[100];
	int op;
	int err = 0;

	while (1)
	{
		if (err == 0)
		{
			system("clear");
			print_towers_banner();
			display_towers(wallet);
			print_table_tower(wallet, wallet->tower->player_table);
			display_tower_stats(wallet->tower);
		}
		printf("Type "GREEN"(0-%d)"RESET" to Bet or "GREEN"cash"RESET" for Cashout or "RED"quit"RESET" to Exit: ", wallet->tower->x - 1);
		scanf("%s", input);
		if (!strcmp(input, "quit"))
			return EXIT;
		else if (!strcmp(input, "cash") && wallet->tower->curr_win == 0)
		{
			err = 1;
			print_error("Game has not started");
		}
		else if (!strcmp(input, "cash"))
			return CASHOUT;
		op = handle_pos_tower(wallet, flag, pos, input);
		if (op == RDY_TO_PLACE && wallet->tower->base_bet > wallet->balance)
			return (EXIT);
		else if (op == RDY_TO_PLACE)
			return (RDY_TO_PLACE);
		else if (op == WRONG_INPUT)
		{
			err = 1;
			print_error("Wrong Input");
		}
		else if (op == EXIT)
			return (EXIT);
	}
	
}
void	handle_op_tower(t_wallet *wallet, int op, int *flag, int pos)
{
	if (op == RDY_TO_PLACE)
	{
		op = bet_tower(wallet->tower, pos);
		if (op == WIN)
			win_tower(wallet, pos, flag);
		else if (op == LOOSE)
			loose_tower(wallet, flag, pos);
	}
	else if (op == CASHOUT)
		cashout_towers(wallet, flag);
}
void run_tower(t_wallet *wallet)
{
	int op;
	int pos;
	int is_first_bet = TRUE;

	while (1)
	{
		op = prompt_game_tower(wallet, &pos, &is_first_bet);
		if (op == EXIT && !is_first_bet)
			wallet->balance += wallet->tower->curr_win;
		if (op == EXIT)
			break;
		handle_op_tower(wallet, op, &is_first_bet, pos);
	}
}