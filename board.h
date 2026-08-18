#ifndef BOARD_H
#define BOARD_H

#include "types.h"

// Board Management Functions
void board_init(Board *board);
bool board_can_place_ship(const Board *board, int row, int col, int size, Orientation orient);
bool board_place_ship(Board *board, int ship_index, int row, int col, Orientation orient);
void board_place_ships_randomly(Board *board);

bool board_parse_coord(const char *input, Coord *out_coord);
ShotResult board_process_shot(Board *target_board, Coord target, const char **hit_ship_name);
bool board_all_ships_sunk(const Board *board);

#endif // BOARD_H
