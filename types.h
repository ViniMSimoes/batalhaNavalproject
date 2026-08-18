#ifndef TYPES_H
#define TYPES_H

#include <stdbool.h>

#define BOARD_SIZE 10
#define NUM_SHIPS 5

// Cell states on the board
typedef enum {
    CELL_WATER = 0,     // '~' - Água não atingida
    CELL_SHIP = 1,      // 'S' - Navio (visível no tabuleiro do próprio jogador)
    CELL_HIT = 2,       // 'X' - Tiro certeiro em navio
    CELL_MISS = 3       // 'O' - Tiro na água (erro)
} CellState;

// Ship orientation for placement
typedef enum {
    ORIENT_HORIZONTAL = 0,
    ORIENT_VERTICAL = 1
} Orientation;

// Game modes
typedef enum {
    MODE_PVE = 1,  // Jogador vs Computador
    MODE_PVP = 2   // Jogador 1 vs Jogador 2
} GameMode;

// Coordinate structure
typedef struct {
    int row; // 0..9 (A..J)
    int col; // 0..9 (1..10)
} Coord;

// Ship structure
typedef struct {
    char name[32];
    int size;
    int hits;
    Coord coords[5];
    bool is_sunk;
} Ship;

// Board structure
typedef struct {
    CellState grid[BOARD_SIZE][BOARD_SIZE];
    Ship ships[NUM_SHIPS];
    int total_ships;
    int sunk_ships;
    int total_ship_cells;
    int hit_ship_cells;
} Board;

// Player structure
typedef struct {
    char name[48];
    bool is_ai;
    Board board;          // Próprio tabuleiro com os navios
    CellState shots[BOARD_SIZE][BOARD_SIZE]; // Registro dos tiros dados no adversário (CELL_WATER, CELL_HIT, CELL_MISS)
    int total_shots;
    int hits_count;
} Player;

// Shot result enumeration
typedef enum {
    SHOT_INVALID = 0,
    SHOT_ALREADY_FIRED,
    SHOT_WATER,
    SHOT_HIT,
    SHOT_SUNK
} ShotResult;

#endif // TYPES_H
