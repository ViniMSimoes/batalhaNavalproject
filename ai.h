#ifndef AI_H
#define AI_H

#include "types.h"

// AI modes
typedef enum {
    AI_MODE_HUNT = 0,
    AI_MODE_TARGET = 1
} AIMode;

// AI State tracker
typedef struct {
    AIMode mode;
    Coord target_stack[100];
    int target_count;
    Coord initial_hit;
    Coord last_hit;
    bool line_known;
    int line_dir; // 0: None, 1: Horizontal, 2: Vertical
    bool fired_map[BOARD_SIZE][BOARD_SIZE];
} AIState;

void ai_init(AIState *ai);
Coord ai_choose_shot(AIState *ai);
void ai_record_result(AIState *ai, Coord shot, ShotResult result);

#endif // AI_H
