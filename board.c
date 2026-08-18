#include "board.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

static const struct {
    const char *name;
    int size;
} DEFAULT_SHIPS[NUM_SHIPS] = {
    {"Porta-avioes", 5},
    {"Encouracado",  4},
    {"Cruzador",     3},
    {"Submarino",    3},
    {"Destroier",    2}
};

void board_init(Board *board) {
    memset(board->grid, CELL_WATER, sizeof(board->grid));
    board->total_ships = NUM_SHIPS;
    board->sunk_ships = 0;
    board->total_ship_cells = 0;
    board->hit_ship_cells = 0;

    for (int i = 0; i < NUM_SHIPS; i++) {
        strncpy(board->ships[i].name, DEFAULT_SHIPS[i].name, sizeof(board->ships[i].name) - 1);
        board->ships[i].name[sizeof(board->ships[i].name) - 1] = '\0';
        board->ships[i].size = DEFAULT_SHIPS[i].size;
        board->ships[i].hits = 0;
        board->ships[i].is_sunk = false;
        board->total_ship_cells += DEFAULT_SHIPS[i].size;
    }
}

bool board_can_place_ship(const Board *board, int row, int col, int size, Orientation orient) {
    if (orient == ORIENT_HORIZONTAL) {
        if (col + size > BOARD_SIZE) return false;
        for (int i = 0; i < size; i++) {
            if (board->grid[row][col + i] != CELL_WATER) {
                return false;
            }
        }
    } else { // ORIENT_VERTICAL
        if (row + size > BOARD_SIZE) return false;
        for (int i = 0; i < size; i++) {
            if (board->grid[row + i][col] != CELL_WATER) {
                return false;
            }
        }
    }
    return true;
}

bool board_place_ship(Board *board, int ship_index, int row, int col, Orientation orient) {
    if (ship_index < 0 || ship_index >= board->total_ships) return false;

    Ship *ship = &board->ships[ship_index];
    if (!board_can_place_ship(board, row, col, ship->size, orient)) {
        return false;
    }

    for (int i = 0; i < ship->size; i++) {
        int r = (orient == ORIENT_VERTICAL) ? row + i : row;
        int c = (orient == ORIENT_HORIZONTAL) ? col + i : col;
        
        board->grid[r][c] = CELL_SHIP;
        ship->coords[i].row = r;
        ship->coords[i].col = c;
    }
    return true;
}

void board_place_ships_randomly(Board *board) {
    for (int i = 0; i < board->total_ships; i++) {
        bool placed = false;
        int attempts = 0;
        while (!placed && attempts < 1000) {
            attempts++;
            Orientation orient = (rand() % 2 == 0) ? ORIENT_HORIZONTAL : ORIENT_VERTICAL;
            int row = rand() % BOARD_SIZE;
            int col = rand() % BOARD_SIZE;

            if (board_place_ship(board, i, row, col, orient)) {
                placed = true;
            }
        }
    }
}

bool board_parse_coord(const char *input, Coord *out_coord) {
    if (!input || !out_coord) return false;

    // Remove espaços no início
    while (*input && isspace((unsigned char)*input)) input++;
    if (*input == '\0') return false;

    char row_char = (char)toupper((unsigned char)*input);
    if (row_char < 'A' || row_char > 'J') return false;

    input++;
    while (*input && isspace((unsigned char)*input)) input++;

    char *endptr;
    long col_num = strtol(input, &endptr, 10);
    if (col_num < 1 || col_num > 10) return false;

    out_coord->row = row_char - 'A';
    out_coord->col = (int)col_num - 1;
    return true;
}

ShotResult board_process_shot(Board *target_board, Coord target, const char **hit_ship_name) {
    if (hit_ship_name) *hit_ship_name = NULL;

    if (target.row < 0 || target.row >= BOARD_SIZE || target.col < 0 || target.col >= BOARD_SIZE) {
        return SHOT_INVALID;
    }

    CellState current = target_board->grid[target.row][target.col];
    if (current == CELL_HIT || current == CELL_MISS) {
        return SHOT_ALREADY_FIRED;
    }

    if (current == CELL_WATER) {
        target_board->grid[target.row][target.col] = CELL_MISS;
        return SHOT_WATER;
    }

    if (current == CELL_SHIP) {
        target_board->grid[target.row][target.col] = CELL_HIT;
        target_board->hit_ship_cells++;

        // Encontra qual navio foi atingido
        for (int i = 0; i < target_board->total_ships; i++) {
            Ship *ship = &target_board->ships[i];
            for (int k = 0; k < ship->size; k++) {
                if (ship->coords[k].row == target.row && ship->coords[k].col == target.col) {
                    ship->hits++;
                    if (hit_ship_name) *hit_ship_name = ship->name;
                    
                    if (ship->hits >= ship->size) {
                        ship->is_sunk = true;
                        target_board->sunk_ships++;
                        return SHOT_SUNK;
                    }
                    return SHOT_HIT;
                }
            }
        }
        return SHOT_HIT;
    }

    return SHOT_INVALID;
}

bool board_all_ships_sunk(const Board *board) {
    return (board->sunk_ships >= board->total_ships);
}
