#include "game.h"
#include "board.h"
#include "ui.h"
#include "ai.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

static void safe_read_line(char *buffer, int size) {
    if (!fgets(buffer, size, stdin)) {
        buffer[0] = '\0';
        return;
    }
    // Remove newline
    size_t len = strlen(buffer);
    while (len > 0 && (buffer[len - 1] == '\n' || buffer[len - 1] == '\r')) {
        buffer[len - 1] = '\0';
        len--;
    }
}

static void setup_player_ships_manual(Player *p) {
    for (int i = 0; i < p->board.total_ships; i++) {
        Ship *s = &p->board.ships[i];
        bool placed = false;

        while (!placed) {
            ui_clear_screen();
            ui_print_banner();
            printf("\n" ANSI_BOLD "--- POSICIONAMENTO DA FROTA: %s ---" ANSI_RESET "\n\n", p->name);
            ui_render_single_board(&p->board, "Seu Tabuleiro Atual:", true);

            printf(" Posicionando: " ANSI_CYAN ANSI_BOLD "%s" ANSI_RESET " (Tamanho: %d celulas)\n\n", s->name, s->size);
            
            char coord_input[32];
            printf(" Digite a coordenada inicial (ex: A1, B5, J10): ");
            safe_read_line(coord_input, sizeof(coord_input));

            Coord start;
            if (!board_parse_coord(coord_input, &start)) {
                printf(ANSI_RED " >> Coordenada invalida! Use letras de A a J e numeros de 1 a 10.\n" ANSI_RESET);
                ui_sleep_ms(1400);
                continue;
            }

            char orient_input[32];
            printf(" Escolha a orientacao [H para Horizontal, V para Vertical]: ");
            safe_read_line(orient_input, sizeof(orient_input));
            
            Orientation orient = ORIENT_HORIZONTAL;
            if (toupper((unsigned char)orient_input[0]) == 'V') {
                orient = ORIENT_VERTICAL;
            } else if (toupper((unsigned char)orient_input[0]) == 'H') {
                orient = ORIENT_HORIZONTAL;
            } else {
                printf(ANSI_RED " >> Orientacao invalida! Digite H ou V.\n" ANSI_RESET);
                ui_sleep_ms(1400);
                continue;
            }

            if (!board_place_ship(&p->board, i, start.row, start.col, orient)) {
                printf(ANSI_RED " >> Nao e possivel posicionar aqui! (Ultrapassa limites ou colide com outro navio).\n" ANSI_RESET);
                ui_sleep_ms(1500);
            } else {
                placed = true;
                printf(ANSI_GREEN " >> %s posicionado com sucesso!\n" ANSI_RESET, s->name);
                ui_sleep_ms(800);
            }
        }
    }
}

static void setup_player(Player *p, const char *default_name, bool is_ai) {
    p->is_ai = is_ai;
    p->total_shots = 0;
    p->hits_count = 0;
    board_init(&p->board);
    memset(p->shots, CELL_WATER, sizeof(p->shots));

    if (is_ai) {
        strncpy(p->name, "Computador (IA)", sizeof(p->name) - 1);
        p->name[sizeof(p->name) - 1] = '\0';
        board_place_ships_randomly(&p->board);
    } else {
        ui_clear_screen();
        ui_print_banner();
        printf("\n" ANSI_BOLD "--- CONFIGURACAO DO JOGADOR ---" ANSI_RESET "\n\n");
        printf(" Digite o nome do jogador (padrao: %s): ", default_name);
        
        char input_name[48];
        safe_read_line(input_name, sizeof(input_name));
        if (strlen(input_name) == 0) {
            strncpy(p->name, default_name, sizeof(p->name) - 1);
        } else {
            strncpy(p->name, input_name, sizeof(p->name) - 1);
        }
        p->name[sizeof(p->name) - 1] = '\0';

        printf("\n Como deseja posicionar seus navios, %s?\n", p->name);
        printf("   " ANSI_GREEN "[1]" ANSI_RESET " Posicionamento Manual (Escolher cada celula)\n");
        printf("   " ANSI_CYAN "[2]" ANSI_RESET " Posicionamento Automatico (Aleatorio)\n\n");
        printf(" Escolha [1 ou 2]: ");

        char choice[16];
        safe_read_line(choice, sizeof(choice));
        if (choice[0] == '1') {
            setup_player_ships_manual(p);
        } else {
            board_place_ships_randomly(&p->board);
            ui_clear_screen();
            ui_print_banner();
            printf("\n" ANSI_GREEN " >> Navios posicionados automaticamente com sucesso para %s!\n\n" ANSI_RESET, p->name);
            ui_render_single_board(&p->board, "Seu Tabuleiro:", true);
            ui_pause();
        }
    }
}

void game_start(GameMode mode) {
    Player p1, p2;
    AIState ai_state;
    
    setup_player(&p1, "Jogador 1", false);

    if (mode == MODE_PVE) {
        setup_player(&p2, "Computador", true);
        ai_init(&ai_state);
    } else {
        // PvP: Pass & Play
        ui_clear_screen();
        printf("\n" ANSI_YELLOW ANSI_BOLD "=========================================================================\n");
        printf("   ATENCAO: Passe a vez para o JOGADOR 2 configurar sua frota!\n");
        printf("=========================================================================\n" ANSI_RESET);
        ui_pause();
        setup_player(&p2, "Jogador 2", false);
    }

    int current_idx = 0; // 0 = p1, 1 = p2
    char last_action_msg[256] = "";

    while (true) {
        Player *attacker = (current_idx == 0) ? &p1 : &p2;
        Player *defender = (current_idx == 0) ? &p2 : &p1;

        if (!attacker->is_ai) {
            // Turno do Jogador Humano
            Coord target;
            bool valid_shot = false;

            while (!valid_shot) {
                ui_render_game_screen(attacker, defender, last_action_msg);
                
                printf(" " ANSI_BOLD "%s, escolha onde disparar (ex: A1, D7, J10): " ANSI_RESET, attacker->name);
                char input[32];
                safe_read_line(input, sizeof(input));

                if (!board_parse_coord(input, &target)) {
                    snprintf(last_action_msg, sizeof(last_action_msg), ANSI_RED "Coordenada invalida! Digite letras A-J e numeros 1-10." ANSI_RESET);
                    continue;
                }

                if (attacker->shots[target.row][target.col] != CELL_WATER) {
                    snprintf(last_action_msg, sizeof(last_action_msg), ANSI_YELLOW "Voce ja atirou na coordenada %c%d! Escolha outra." ANSI_RESET, 'A' + target.row, target.col + 1);
                    continue;
                }

                valid_shot = true;
            }

            const char *hit_ship = NULL;
            ShotResult res = board_process_shot(&defender->board, target, &hit_ship);

            attacker->total_shots++;
            if (res == SHOT_HIT || res == SHOT_SUNK) {
                attacker->hits_count++;
                attacker->shots[target.row][target.col] = CELL_HIT;
                
                if (res == SHOT_SUNK) {
                    snprintf(last_action_msg, sizeof(last_action_msg), ANSI_RED ANSI_BOLD "💥 TIRO CERTEIRO em %c%d! Voce AFUNDOU o %s inimigo!" ANSI_RESET, 'A' + target.row, target.col + 1, hit_ship);
                    ui_render_game_screen(attacker, defender, last_action_msg);
                    ui_print_sunk_animation(hit_ship);
                    ui_sleep_ms(1500);
                } else {
                    snprintf(last_action_msg, sizeof(last_action_msg), ANSI_RED ANSI_BOLD "💥 FOGO! Tiro certeiro em %c%d! (%s atingido)" ANSI_RESET, 'A' + target.row, target.col + 1, hit_ship ? hit_ship : "Navio");
                    ui_render_game_screen(attacker, defender, last_action_msg);
                    ui_print_hit_animation(hit_ship);
                    ui_sleep_ms(1100);
                }
            } else { // SHOT_WATER
                attacker->shots[target.row][target.col] = CELL_MISS;
                snprintf(last_action_msg, sizeof(last_action_msg), ANSI_BLUE "🌊 SPLASH! Tiro em %c%d foi na agua." ANSI_RESET, 'A' + target.row, target.col + 1);
                ui_render_game_screen(attacker, defender, last_action_msg);
                ui_print_miss_animation();
                ui_sleep_ms(1100);
            }

            // Verifica vitória
            if (board_all_ships_sunk(&defender->board)) {
                ui_print_victory_screen(attacker, defender);
                break;
            }

            // Se PvP, esconde a tela antes da vez do próximo jogador
            if (mode == MODE_PVP) {
                printf("\n" ANSI_YELLOW " Fim do turno de %s. Pressione ENTER e passe para %s...\n" ANSI_RESET, attacker->name, defender->name);
                ui_pause();
                last_action_msg[0] = '\0';
            }

        } else {
            // Turno da IA
            ui_render_game_screen(defender, attacker, "Aguarde... Computador esta calculando a mira do disparo...");
            ui_sleep_ms(700);

            Coord shot = ai_choose_shot(&ai_state);
            const char *hit_ship = NULL;
            ShotResult res = board_process_shot(&defender->board, shot, &hit_ship);
            ai_record_result(&ai_state, shot, res);

            attacker->total_shots++;
            if (res == SHOT_HIT || res == SHOT_SUNK) {
                attacker->hits_count++;
                attacker->shots[shot.row][shot.col] = CELL_HIT;
                
                if (res == SHOT_SUNK) {
                    snprintf(last_action_msg, sizeof(last_action_msg), ANSI_RED ANSI_BOLD "⚠️ O COMPUTADOR ATIROU em %c%d e AFUNDOU seu %s!" ANSI_RESET, 'A' + shot.row, shot.col + 1, hit_ship);
                } else {
                    snprintf(last_action_msg, sizeof(last_action_msg), ANSI_RED "⚠️ O COMPUTADOR ACERTOU um tiro em %c%d! (Seu %s foi atingido)" ANSI_RESET, 'A' + shot.row, shot.col + 1, hit_ship ? hit_ship : "Navio");
                }
            } else {
                attacker->shots[shot.row][shot.col] = CELL_MISS;
                snprintf(last_action_msg, sizeof(last_action_msg), ANSI_CYAN "O Computador atirou em %c%d e errou (Água)." ANSI_RESET, 'A' + shot.row, shot.col + 1);
            }

            // Verifica vitória da IA
            if (board_all_ships_sunk(&defender->board)) {
                ui_print_victory_screen(attacker, defender);
                break;
            }
        }

        current_idx = 1 - current_idx;
    }
}
