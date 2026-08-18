#ifndef UI_H
#define UI_H

#include "types.h"

// ANSI Color Codes
#define ANSI_RESET       "\033[0m"
#define ANSI_BOLD        "\033[1m"
#define ANSI_DIM         "\033[2m"
#define ANSI_RED         "\033[31m"
#define ANSI_GREEN       "\033[32m"
#define ANSI_YELLOW      "\033[33m"
#define ANSI_BLUE        "\033[34m"
#define ANSI_MAGENTA     "\033[35m"
#define ANSI_CYAN        "\033[36m"
#define ANSI_WHITE       "\033[37m"
#define ANSI_GRAY        "\033[90m"

#define ANSI_BG_BLUE     "\033[44m"
#define ANSI_BG_RED      "\033[41m"
#define ANSI_BG_GREEN    "\033[42m"

// UI Functions
void ui_init(void);
void ui_clear_screen(void);
void ui_pause(void);
void ui_sleep_ms(int ms);

void ui_print_banner(void);
void ui_print_menu(void);
void ui_print_rules(void);
void ui_print_divider(void);

void ui_render_game_screen(const Player *current_p, const Player *opponent_p, const char *status_msg);
void ui_render_single_board(const Board *board, const char *title, bool reveal_ships);
void ui_render_fleet_status(const Board *board, const char *owner_name);

void ui_print_hit_animation(const char *ship_name);
void ui_print_miss_animation(void);
void ui_print_sunk_animation(const char *ship_name);
void ui_print_victory_screen(const Player *winner, const Player *loser);

#endif // UI_H
