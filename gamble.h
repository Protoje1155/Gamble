#ifndef GAMBLE_H
#define GAMBLE_H

//libraries
#include <time.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>
#include <math.h>
#include "unistd.h"
#include <fcntl.h>
#include <sys/wait.h> 

//colors
#define RESET "\033[0m"					// Reset to default color

#define RED "\033[31m"					// Red
#define GREEN "\033[32m"				// Green
#define YELLOW "\033[33m"				// Yellow
#define BLUE "\033[34m"					// Blue
#define MAGENTA "\033[35m"				// Magenta
#define CYAN "\033[36m"					// Cyan
#define WHITE "\033[37m"				// White

#define BRIGHT_RED "\033[91m"			// Bright Red
#define BRIGHT_GREEN "\033[92m"			// Bright Green
#define BRIGHT_YELLOW "\033[93m"		// Bright Yellow
#define BRIGHT_BLUE "\033[94m"			// Bright Blue
#define BRIGHT_MAGENTA "\033[95m"		// Bright Magenta
#define BRIGHT_CYAN "\033[96m"			// Bright Cyan
#define BRIGHT_WHITE "\033[97m"			// Bright White

#define BLACK "\033[30m"				// Black
#define GRAY "\033[90m"					// Gray

#define BROWN "\033[38;5;94m"			// Brown
#define ORANGE "\033[38;5;214m"			// Orange
#define PINK "\033[38;5;218m"			// Pink
#define PURPLE "\033[38;5;141m"			// Purple
#define TEAL "\033[38;5;44m"			// Teal
#define LIME "\033[38;5;154m"			// Lime

#define BRIGHT_ORANGE "\033[38;5;208m"	// Bright Orange
#define BRIGHT_PINK "\033[38;5;219m"	// Bright Pink
#define BRIGHT_PURPLE "\033[38;5;183m"	// Bright Purple

//define TEXT
#define ERROR_ARGC RED "ERROR. Usage: ./gamble" RESET"\nGame Modes Available:\n\tmines\n\tdice\n"
#define ERROR_MALLOC RED "ERROR: Memory allocation failed!\n" RESET
#define AVBLE_GMODES "Available Games:\n----------------\n\t"GREEN"| mines\t\t| dice\t\t| limbo\t\t|\n\t| tower\t\t| hilo\t\t| blackjack\t|"RESET"\n\nor type "RED"quit"RESET" to stop\n"
#define PROMPT_COMMAND_GM1 "Type: "GREEN"h"RESET" = SAME card | "GREEN"l"RESET" = LOWER card | "GREEN"cash"RESET" = Cashout: "
#define PROMPT_COMMAND_GM2 "Type: "GREEN"h"RESET" = HIGHER card | "GREEN"l"RESET" = SAME card | "GREEN"cash"RESET" = Cashout: "
#define PROMPT_COMMAND_GM3 "Type: "GREEN"h"RESET" = HIGHER-SAME card | "GREEN"l"RESET" = LOWER-SAME card | "GREEN"cash"RESET" = Cashout: "
#define PROMPT_START_CARD "Type: "GREEN"b"RESET" = start game | "ORANGE"c"RESET" = new card | "RED"q"RESET" = exit: "

#define LOSE_SOUND "aplay Sounds/lose_sound.wav > /dev/null 2>&1"
#define WIN_SOUND "aplay Sounds/cashout_sound.wav > /dev/null 2>&1"
#define LVLUP_SOUND "Sounds/levelup_sound.wav"

//Cursor
#define SAVE_CURSOR "\033[s"
#define RESTORE_CURSOR "\033[s"
#define MOVE_CURSOR_UP(x) "\033[" #x "A"
#define MOVE_CURSOR_DOWN(x) "\033[" #x "B"
#define MOVE_CURSOR(x, y) "\033[" #y ";" #x "H"
#define CLEAR_LINE "\033[K"
#define CLEAR_SCREEN "\033[2J"

//define INT
#define JUWEL 0
#define MINE 1
#define INVISIBLE 2
#define RDY_TO_PLACE 4
#define CASHOUT 5
#define SAMEPOS 6
#define WRONG_INPUT 7
#define LOWER 8
#define HIGHER 9
#define NOT_ENOUGH_BALANCE 10
#define DO_NOTHING 11
#define CHANGE 12
#define HIT 13
#define DOUBLE 14
#define STAND 15
#define DRAW 16

#define EXIT 420

#define GM_MINES 1
#define GM_DICE 2
#define GM_TOWER 3
#define GM_HILO 4
#define GM_LIMBO 5
#define GM_BLACKJACK 6

#define WIN 1
#define LOOSE -1

#define EASY 1
#define NORMAL 2
#define HARD 3
#define EXPERT 4
#define CRAZY 5

#define TRUE 1
#define FALSE 0

//structs
typedef int t_bool;
typedef struct s_mine
{
	int		**table;
	int		**player_table;
	int		mines;
	int		juw;
	int		total_to_click;
	float	base_bet;
	float	curr_p;
	float	next_p;
	float	curr_multi;
	float	next_multi;
	float	curr_win;
	float	next_win;
} t_mine;

typedef struct s_dice
{
	float	base_bet;
	int	min;
	int	max;
	int random;
	float	curr_p;
	float	curr_multi;
	float	curr_win;
} t_dice;

typedef struct s_tower
{
	int		**table;
	int		**player_table;
	float	base_bet;
	int		gm;
	int x;
	int juw;
	int mines;
	int level;
	float	curr_p;
	float	next_p;
	float	curr_multi;
	float	next_multi;
	float	curr_win;
	float	next_win;
} t_tower;

typedef struct s_hilo
{
	int		*deck;
	int		streak;
	int		*placed_cards;
	char	**fonts;
	int		curr_card;
	int		next_card;
	int		gm;
	float	base_bet;
	float	curr_p;
	float	next_p_h;
	float	next_p_l;
	float	curr_multi;
	float	next_multi_h;
	float	next_multi_l;
	float	curr_win;
	float	next_win_h;
	float	next_win_l;
	int flag;
} t_hilo;

typedef struct s_limbo
{
	char	*multi_chars;
	char	**font;
	int		random;
	float	base_bet;
	float	base_multi;
	float	next_p;
	float	next_multi;
	float	curr_p;
	float	curr_multi;
	float	curr_win;
	int		flag;
} t_limbo;


typedef struct s_bj
{
	float	base_bet;
	char	**font;
	int		*deck;
	int		deck_idx;
	int		*deck_dealer;
	int		len_dealer_deck;
	int		*deck_player;
	int		len_player_deck;
	int		curr_player_sum;
	int	curr_dealer_sum;
	int player_ace_count;
	int dealer_ace_count;
	t_bool is_double;
} t_bj;

typedef struct s_util
{
	int i;
	int j;
} t_util;

typedef struct s_wallet
{
	float	balance;
	float	vault;
	int		gm;
	t_util	util;
	t_dice	*dice;
	t_mine	*mine;
	t_tower	*tower;
	t_hilo	*hilo;
	t_limbo	*limbo;
	t_bj	*bj;
} t_wallet;


/*FUNCTION PROTOTYPES*/

//===========================MAIN===========================
int		pick_gamemode(t_wallet *wallet);
void	init_wallet(t_wallet *wallet);
void	start_gamemode(t_wallet *wallet);

//print
void	print_error(char *msg);
void	print_gamble_banner(void);
void	print_balance_centered(t_wallet *wallet);
void	print_win(float win);
void	print_loose(float base_bet);

//close
void	clean_close(int err);
void	clean_exit(int err);


// balance checker
t_bool	is_enough_balance_for_bet(t_wallet *wallet, char *input);
t_bool is_enough_balance_for_bet_limbo(t_wallet *wallet);
t_bool is_enough_balance_for_bet_mines(t_wallet *wallet);
t_bool	is_enough_balance_for_bet_dice(t_wallet *wallet);
t_bool	is_enough_balance_for_bet_tower(t_wallet *wallet);
t_bool is_enough_balance_for_bet_hilo(t_wallet *wallet);

//base_bet
t_bool	handle_base_bet(t_wallet *wallet);
void	scan_base_bet(t_wallet *wallet);
void	prompt_base_bet(t_wallet *wallet);

//utils
float	calculate_multiplier(float prob);
void	print_chars(int num, char c);
void	play_sound(char *file_path);
void	free_fonts(char **fonts);

//===========================MINES===========================

void	game_mines(t_wallet *wallet);
void free_mines(t_wallet *wallet);
void	prompt_amount_mines(t_wallet *wallet);
void	prompt_begin_mines(t_wallet *wallet);


// game
int		place_juwel_mines(t_mine *mine, int pos);
int		prompt_mines(t_wallet *wallet, int *pos);
int		process_input_pos_mines(char *input, int *pos);
void	run_mines(t_wallet *wallet);
void	start_mines_game(t_wallet *wallet, int *flag, int pos);
int		handle_prompt_mines(t_wallet *wallet, t_bool *is_first_bet);

// utils
void	alloc_free_mines(int **table, int i);
void	reset_table_mines(int **table, int code);
void	mines_reset(t_mine *mine);

//table_setup
int		is_mine_at_position(int **table, int pos);
void	place_at_pos_mines(int **table, int pos, int code);
void	set_mines(t_mine *mine);

//init
int		**init_table_mines(t_mine *mine, int code);
void	init_mines(t_mine *mine);

//win_loose
void	profit_mines(t_mine *mine);
void	win_mines(t_mine *mine);
void loose_mines(t_wallet *wallet, int *flag);
void cashout_mines(t_wallet *wallet, int *flag);

//print
void	display_mines(t_wallet *wallet);
void	display_mines_stats(t_mine *mine);
void	print_table_mines(int **table);
void	print_mines_banner(void);
char	*calc_color_mines(int **table, int row, int col);
void	print_mines(int **table, int row);
void print_index_mines(int *i);

//error
void	error_alloc_table(t_mine *mine, int **table, int i, int flag);

//===========================DICE===========================

//dice
void	game_dice(t_wallet *wallet);

//init
void	init_dice(t_dice *dice);

//print
void	print_dice(t_dice *dice);
void	print_dices_banner(void);
void	print_arrow_dice(int num);
void	display_stats_dice(t_wallet *wallet);
void	display_dices(t_wallet *wallet);

//prompt
void	prompt_dice(t_wallet *wallet);
void	prompt_min_value_dice(t_wallet *wallet);
void	prompt_max_value_dice(t_wallet *wallet);

//game
int		is_winner_dice(t_dice *dice);
void	run_dice(t_wallet *wallet);
void	bet_dice(t_wallet *wallet);
t_bool prompt_game_dice(t_wallet *wallet);

//display dice
void animation_dice(t_wallet *wallet);
void	print_new_dice(t_wallet *wallet, int tmp_rand, int tmp_rand_bevor);
void display_whole_dice(t_wallet *wallet, int num);



//===========================TOWER===========================

//tower
int		scan_mode_tower(t_tower *tower, char *str);
void	prompt_tower(t_wallet *wallet);
void	game_tower(t_wallet *wallet);
void	prompt_mode_tower(t_tower *tower);


//init
int		**alloc_table_tower(t_tower *tower, int x, int code);
int		**init_table_tower(t_tower *tower, int code);
void	init_tower(t_tower *tower);
void	init_juw_mines_tower(t_tower *tower);

//print
void	print_table_tower(t_wallet *wallet, int **table);
void	print_towers_banner(void);
void	display_tower_stats(t_tower *tower);
void	display_towers(t_wallet *wallet);
void print_tower(t_wallet *wallet, int **table, int row);

//game
void	run_tower(t_wallet *wallet);
int		prompt_game_tower(t_wallet *wallet, int *pos, int *flag);
void	handle_op_tower(t_wallet *wallet, int op, int *flag, int pos);
int		handle_pos_tower(t_wallet *wallet, int *flag, int *pos, char *input);

//utils
void	free_towers(t_tower *tower);
int		mine_exists(int *row, int pos);
void	place_mine_tower(int *row, int pos);
void	reset_tower(t_tower *tower, int **table, int code);

//run_utils
void	win_tower(t_wallet *wallet, int pos, int *flag);
int		bet_tower(t_tower *tower, int pos);
void	set_mines_tower(t_tower *tower);
void	cashout_towers(t_wallet *wallet, int *flag);
void	reset_game_tower(t_wallet *wallet);
void	loose_tower(t_wallet *wallet, int *flag, int pos);



//===========================HILO===========================

void	game_hilo(t_wallet *wallet);
void	reset_game_hilo(t_wallet *wallet, int *is_first_bet);
void	free_hilo(t_hilo *hilo);



//game
int		handle_start_card(t_wallet *wallet, char *input, int *err);
int		prompt_start_card(t_wallet *wallet);
int		prompt_higher_lower(t_wallet *wallet);
void	run_hilo(t_wallet *wallet);
void	handle_prompt_hilo(t_wallet *wallet, int *is_first_bet);

// init
int		*init_deck(void);
int		*alloc_placed_cards(t_wallet *wallet);
char	**init_fonts_hilo(t_wallet *wallet);
void	init_hilo(t_wallet *wallet, t_hilo *hilo);


//handle_bets
int		check_win_hilo(t_wallet *wallet, int flag);
void	loose_hilo(t_wallet *wallet, int *is_first_bet);
void	win_hilo(t_wallet *wallet, int *is_first_bet, int flag);
void	handle_bet_hilo(t_wallet *wallet, int *is_first_bet, int flag);

//calc
int		calc_true_amount(t_wallet *wallet, int flag);
void	calc_hilo(t_wallet *wallet);
void	calc_next_hilo(t_wallet *wallet);

//print
void	print_hilos_banner(void);
void	display_hilo(t_wallet *wallet);
void	display_hilos_stats(t_hilo *hilo);
void	display_win_hilo(t_wallet *wallet);
void	display_start_card(t_wallet *wallet);
void	prompt_hilo(t_wallet *wallet);

//display cards
char	*calc_color(t_wallet *wallet, int i);
char	*substring(char *str, int start, int end);
void	display_cards_hilo(t_wallet *wallet, int flag);
void	handle_display_cards_hilo(t_wallet *wallet, int i, int row);
void	print_card(t_wallet *wallet, int  start, int end, int row, char *color);

//===========================LIMBO===========================
void	game_limbo(t_wallet *wallet);
void	free_limbo(t_wallet *wallet);
void	ft_store_string(char *dst, char *src);

//print
void	print_limbos_banner(void);
void	display_stats_limbo(t_wallet *wallet);
void	display_limbos(t_wallet *wallet);


//game
void	run_limbo(t_wallet *wallet);
void	loose_limbo(t_wallet *wallet);
void	win_limbo(t_wallet *wallet);
void	compare_multis(t_wallet *wallet);
void	calc_mult_limbo(t_wallet *wallet);
int		handle_game_limbo(t_wallet *wallet);

//init
void	init_limbo(t_wallet *wallet);
char	*init_multi_chars_limbo(t_wallet *wallet);
char	**init_font_limbo(void);
//prompt
void	prompt_multi_limbo(t_wallet *wallet);
void	prompt_begin_limbo(t_wallet *wallet);
int		prompt_game_limbo(t_wallet *wallet);

//display multi
void	display_limbos_multi(t_wallet *wallet);
void	print_multi_static(t_wallet *wallet);
void	handle_display_multi_limbo(t_wallet *wallet, int i, int row);
int		calc_pos_font_limbo(t_wallet *wallet, int i);
void	print_multi(t_wallet *wallet, int start, int end, int row);
void	convert_multi_limbo(t_wallet *wallet);
void	print_multi_animation(t_wallet *wallet);
void	convert_str(t_wallet *wallet, int convert);
char	*int_to_str(int convert);
void	display_multi(t_wallet *wallet);
void	animation_limbo(t_wallet *wallet, float num);

//===========================BLACKJACK===========================
void	game_bj(t_wallet *wallet);
void	shuffle_cards(t_wallet *wallet);
void	free_bj(t_wallet *wallet);
void	prompt_bj(t_wallet *wallet);

//display cards
void	display_cards_bj(t_wallet *wallet, int *deck, int len);
void	handle_display_cards_bj(t_wallet *wallet, int *deck, int i, int row);
void	print_card_bj(t_wallet *wallet, int start, int end, int row);

//init
void	init_bj(t_wallet *wallet);
char	**init_fonts_bj(t_wallet *wallet);
int		*alloc_deck(void);

//game
void	run_bj(t_wallet *wallet);
void	begin_game_bj(t_wallet *wallet);
void add_card_to_deck(t_wallet *wallet, int *deck, int *len);
t_bool	prompt_game_bj(t_wallet *wallet);
t_bool	prompt_begin_bj(t_wallet *wallet);
int calc_bj_sum(int *deck, int idx);
void calc_and_add_card(t_wallet *wallet, int *deck, int *len, int *ace, int *sum);

//print
void	display_bj_stats(t_wallet *wallet);
void	display_bjs(t_wallet *wallet);
void	print_bjs_banner(void);
void print_all_bj(t_wallet *wallet);


#endif
