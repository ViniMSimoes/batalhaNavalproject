#include "ai.h"
#include <stdlib.h>
#include <string.h>

void ai_init(AIState *ai) {
    ai->mode = AI_MODE_HUNT;
    ai->target_count = 0;
    ai->line_known = false;
    ai->line_dir = 0;
    memset(ai->fired_map, 0, sizeof(ai->fired_map));
}

static bool is_valid_coord(int r, int c) {
    return (r >= 0 && r < BOARD_SIZE && c >= 0 && c < BOARD_SIZE);
}

static void push_target(AIState *ai, int r, int c) {
    if (is_valid_coord(r, c) && !ai->fired_map[r][c]) {
        // Evita duplicatas na pilha
        for (int i = 0; i < ai->target_count; i++) {
            if (ai->target_stack[i].row == r && ai->target_stack[i].col == c) {
                return;
            }
        }
        if (ai->target_count < 100) {
            ai->target_stack[ai->target_count].row = r;
            ai->target_stack[ai->target_count].col = c;
            ai->target_count++;
        }
    }
}

static void add_adjacent_targets(AIState *ai, Coord c) {
    // Adiciona as 4 direções em ordem aleatória ou padrão
    int dirs[4][2] = {{-1, 0}, {1, 0}, {0, -1}, {0, 1}};
    for (int i = 0; i < 4; i++) {
        int r = c.row + dirs[i][0];
        int col = c.col + dirs[i][1];
        push_target(ai, r, col);
    }
}

Coord ai_choose_shot(AIState *ai) {
    Coord chosen = {0, 0};

    // Modo TARGET: se há alvos prioritários na pilha
    while (ai->target_count > 0) {
        ai->target_count--;
        Coord candidate = ai->target_stack[ai->target_count];
        if (!ai->fired_map[candidate.row][candidate.col]) {
            chosen = candidate;
            ai->fired_map[chosen.row][chosen.col] = true;
            return chosen;
        }
    }

    // Modo HUNT: Prioriza células com paridade (tabuleiro de xadrez)
    ai->mode = AI_MODE_HUNT;
    ai->line_known = false;
    ai->line_dir = 0;

    Coord parity_candidates[BOARD_SIZE * BOARD_SIZE];
    int parity_count = 0;

    Coord fallback_candidates[BOARD_SIZE * BOARD_SIZE];
    int fallback_count = 0;

    for (int r = 0; r < BOARD_SIZE; r++) {
        for (int c = 0; c < BOARD_SIZE; c++) {
            if (!ai->fired_map[r][c]) {
                if ((r + c) % 2 == 0) {
                    parity_candidates[parity_count++] = (Coord){r, c};
                } else {
                    fallback_candidates[fallback_count++] = (Coord){r, c};
                }
            }
        }
    }

    if (parity_count > 0) {
        int idx = rand() % parity_count;
        chosen = parity_candidates[idx];
    } else if (fallback_count > 0) {
        int idx = rand() % fallback_count;
        chosen = fallback_candidates[idx];
    }

    ai->fired_map[chosen.row][chosen.col] = true;
    return chosen;
}

void ai_record_result(AIState *ai, Coord shot, ShotResult result) {
    ai->fired_map[shot.row][shot.col] = true;

    if (result == SHOT_HIT) {
        if (ai->mode == AI_MODE_HUNT) {
            ai->mode = AI_MODE_TARGET;
            ai->initial_hit = shot;
            ai->last_hit = shot;
            add_adjacent_targets(ai, shot);
        } else { // Já estava em TARGET
            // Identifica alinhamento
            if (shot.row == ai->initial_hit.row) {
                // Alinhamento Horizontal
                ai->line_known = true;
                ai->line_dir = 1;
                push_target(ai, shot.row, shot.col - 1);
                push_target(ai, shot.row, shot.col + 1);
                push_target(ai, ai->initial_hit.row, ai->initial_hit.col - 1);
                push_target(ai, ai->initial_hit.row, ai->initial_hit.col + 1);
            } else if (shot.col == ai->initial_hit.col) {
                // Alinhamento Vertical
                ai->line_known = true;
                ai->line_dir = 2;
                push_target(ai, shot.row - 1, shot.col);
                push_target(ai, shot.row + 1, shot.col);
                push_target(ai, ai->initial_hit.row - 1, ai->initial_hit.col);
                push_target(ai, ai->initial_hit.row + 1, ai->initial_hit.col);
            } else {
                add_adjacent_targets(ai, shot);
            }
            ai->last_hit = shot;
        }
    } else if (result == SHOT_SUNK) {
        // Navio foi afundado!
        // Se ainda restam alvos na pilha, continua disparando neles
        if (ai->target_count == 0) {
            ai->mode = AI_MODE_HUNT;
            ai->line_known = false;
            ai->line_dir = 0;
        }
    }
}
