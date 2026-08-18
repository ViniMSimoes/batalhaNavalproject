#include "ui.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#ifdef _WIN32
#include <windows.h>
#ifndef ENABLE_VIRTUAL_TERMINAL_PROCESSING
#define ENABLE_VIRTUAL_TERMINAL_PROCESSING 0x0004
#endif
#else
#include <unistd.h>
#include <time.h>
#endif

void ui_init(void) {
#ifdef _WIN32
    // Configura o console do Windows para UTF-8 e habilita suporte a cores ANSI
    SetConsoleOutputCP(65001);
    SetConsoleCP(65001);
    
    HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
    if (hOut != INVALID_HANDLE_VALUE) {
        DWORD dwMode = 0;
        if (GetConsoleMode(hOut, &dwMode)) {
            dwMode |= ENABLE_VIRTUAL_TERMINAL_PROCESSING;
            SetConsoleMode(hOut, dwMode);
        }
    }
#endif
}

void ui_clear_screen(void) {
#ifdef _WIN32
    system("cls");
#else
    printf("\033[H\033[2J");
    fflush(stdout);
#endif
}

void ui_pause(void) {
    printf("\n" ANSI_GRAY "Pressione [ENTER] para continuar..." ANSI_RESET);
    fflush(stdout);
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

void ui_sleep_ms(int ms) {
#ifdef _WIN32
    Sleep(ms);
#else
    struct timespec ts;
    ts.tv_sec = ms / 1000;
    ts.tv_nsec = (ms % 1000) * 1000000;
    nanosleep(&ts, NULL);
#endif
}

void ui_print_banner(void) {
    printf(ANSI_CYAN ANSI_BOLD);
    printf(" =========================================================================\n");
    printf("   ____        _        _ _             _   _                  _ \n");
    printf("  |  _ \\      | |      | | |           | \\ | |                | |\n");
    printf("  | |_) | __ _| |_ __ _| | |__   __ _  |  \\| | __ ___   ____ _| |\n");
    printf("  |  _ < / _` | __/ _` | | '_ \\ / _` | | . ` |/ _` \\ \\ / / _` | |\n");
    printf("  | |_) | (_| | || (_| | | | | | (_| | | |\\  | (_| |\\ V / (_| | |\n");
    printf("  |____/ \\__,_|\\__\\__,_|_|_| |_|\\__,_| |_| \\_|\\__,_| \\_/ \\__,_|_|\n");
    printf(" =========================================================================\n");
    printf(ANSI_RESET);
}

void ui_print_menu(void) {
    ui_print_banner();
    printf("\n" ANSI_BOLD "                 --- SELECIONE UMA OPCAO ---" ANSI_RESET "\n\n");
    printf("    " ANSI_GREEN ANSI_BOLD "[1]" ANSI_RESET " Jogar vs Computador (IA Inteligente)\n");
    printf("    " ANSI_CYAN ANSI_BOLD "[2]" ANSI_RESET " Jogar vs Outro Jogador (Pass & Play)\n");
    printf("    " ANSI_YELLOW ANSI_BOLD "[3]" ANSI_RESET " Como Jogar / Regras da Batalha\n");
    printf("    " ANSI_RED ANSI_BOLD "[4]" ANSI_RESET " Sair do Jogo\n\n");
    printf(" -------------------------------------------------------------------------\n");
    printf(" Escolha uma opcao [1-4]: ");
    fflush(stdout);
}

void ui_print_rules(void) {
    ui_clear_screen();
    ui_print_banner();
    printf("\n" ANSI_YELLOW ANSI_BOLD "                     --- REGRAS E INSTRUCOES ---" ANSI_RESET "\n\n");
    printf(" " ANSI_BOLD "1. OBJETIVO:" ANSI_RESET "\n");
    printf("    Descobrir e afundar toda a frota de navios do adversario antes que ele\n");
    printf("    destrua a sua frota.\n\n");
    
    printf(" " ANSI_BOLD "2. SUA FROTA CONTEM 5 NAVIOS:" ANSI_RESET "\n");
    printf("    - " ANSI_CYAN "Porta-avioes" ANSI_RESET "   (Ocupa 5 celulas) [P P P P P]\n");
    printf("    - " ANSI_CYAN "Encouraçado" ANSI_RESET "    (Ocupa 4 celulas) [E E E E]\n");
    printf("    - " ANSI_CYAN "Cruzador" ANSI_RESET "       (Ocupa 3 celulas) [C C C]\n");
    printf("    - " ANSI_CYAN "Submarino" ANSI_RESET "      (Ocupa 3 celulas) [S S S]\n");
    printf("    - " ANSI_CYAN "Destroier" ANSI_RESET "      (Ocupa 2 celulas) [D D]\n\n");

    printf(" " ANSI_BOLD "3. SIMBOLOS NO TABULEIRO:" ANSI_RESET "\n");
    printf("    " ANSI_BLUE "~" ANSI_RESET " : Agua inexplorada\n");
    printf("    " ANSI_GREEN "S" ANSI_RESET " : Seu Navio intacto\n");
    printf("    " ANSI_RED ANSI_BOLD "X" ANSI_RESET " : TIRO CERTEIRO (Fogo / Navio danificado)\n");
    printf("    " ANSI_GRAY "O" ANSI_RESET " : TIRO NA AGUA (Tiro que errou o alvo)\n\n");

    printf(" " ANSI_BOLD "4. COORDENADAS:" ANSI_RESET "\n");
    printf("    Para atirar ou posicionar, digite a letra da linha e numero da coluna.\n");
    printf("    Exemplos: " ANSI_BOLD "A1, B5, J10, D7" ANSI_RESET " (maiúsculas ou minúsculas).\n\n");

    printf(" -------------------------------------------------------------------------\n");
    ui_pause();
}

void ui_print_divider(void) {
    printf(ANSI_GRAY "-------------------------------------------------------------------------" ANSI_RESET "\n");
}

static void print_cell_char(CellState state, bool reveal_ships) {
    switch (state) {
        case CELL_WATER:
            printf(ANSI_BLUE " ~ " ANSI_RESET);
            break;
        case CELL_SHIP:
            if (reveal_ships) {
                printf(ANSI_GREEN ANSI_BOLD " S " ANSI_RESET);
            } else {
                printf(ANSI_BLUE " ~ " ANSI_RESET);
            }
            break;
        case CELL_HIT:
            printf(ANSI_RED ANSI_BOLD " X " ANSI_RESET);
            break;
        case CELL_MISS:
            printf(ANSI_GRAY " O " ANSI_RESET);
            break;
        default:
            printf(" . ");
            break;
    }
}

void ui_render_game_screen(const Player *current_p, const Player *opponent_p, const char *status_msg) {
    ui_clear_screen();
    ui_print_banner();

    // Cabeçalho dos jogadores
    printf("\n " ANSI_BOLD "Turno Atual: " ANSI_YELLOW "%s" ANSI_RESET, current_p->name);
    if (current_p->total_shots > 0) {
        double acc = ((double)current_p->hits_count / current_p->total_shots) * 100.0;
        printf(ANSI_GRAY " (Tiros: %d | Acertos: %d | Precisao: %.1f%%)" ANSI_RESET,
               current_p->total_shots, current_p->hits_count, acc);
    }
    printf("\n");

    // Status message box se houver
    if (status_msg && strlen(status_msg) > 0) {
        printf("\n  " ANSI_YELLOW ">>> " ANSI_BOLD "%s" ANSI_RESET "\n", status_msg);
    }
    printf("\n");

    // Imprime títulos dos tabuleiros lado a lado
    printf("     " ANSI_CYAN ANSI_BOLD "[ SEUS NAVIOS & DEFESA ]" ANSI_RESET "              " ANSI_MAGENTA ANSI_BOLD "[ RADAR / ATAQUE AO INIMIGO ]" ANSI_RESET "\n");
    printf("     1  2  3  4  5  6  7  8  9  10          1  2  3  4  5  6  7  8  9  10\n");

    for (int r = 0; r < BOARD_SIZE; r++) {
        char row_letter = 'A' + r;
        
        // Tabuleiro do jogador (seus navios)
        printf("  %c ", row_letter);
        for (int c = 0; c < BOARD_SIZE; c++) {
            print_cell_char(current_p->board.grid[r][c], true);
        }

        // Espaçador central
        printf("     ");

        // Tabuleiro de tiros (radar contra o oponente)
        printf(" %c ", row_letter);
        for (int c = 0; c < BOARD_SIZE; c++) {
            print_cell_char(current_p->shots[r][c], false);
        }
        printf("\n");
    }

    printf("\n");
    // Frota restante do oponente
    printf(" " ANSI_BOLD "Frota Inimiga Restante:" ANSI_RESET " ");
    for (int i = 0; i < opponent_p->board.total_ships; i++) {
        const Ship *s = &opponent_p->board.ships[i];
        if (s->is_sunk) {
            printf(ANSI_RED "[%s: AFUNDADO] " ANSI_RESET, s->name);
        } else {
            printf(ANSI_GREEN "[%s: %d/%d] " ANSI_RESET, s->name, s->size - s->hits, s->size);
        }
    }
    printf("\n");
    ui_print_divider();
}

void ui_render_single_board(const Board *board, const char *title, bool reveal_ships) {
    printf("\n" ANSI_BOLD ANSI_CYAN " %s" ANSI_RESET "\n", title);
    printf("     1  2  3  4  5  6  7  8  9  10\n");
    for (int r = 0; r < BOARD_SIZE; r++) {
        printf("  %c ", 'A' + r);
        for (int c = 0; c < BOARD_SIZE; c++) {
            print_cell_char(board->grid[r][c], reveal_ships);
        }
        printf("\n");
    }
    printf("\n");
}

void ui_render_fleet_status(const Board *board, const char *owner_name) {
    printf("\n" ANSI_BOLD "Status da Frota de %s:" ANSI_RESET "\n", owner_name);
    for (int i = 0; i < board->total_ships; i++) {
        const Ship *s = &board->ships[i];
        if (s->is_sunk) {
            printf("  - %-15s (Tam: %d) -> " ANSI_RED ANSI_BOLD "[ AFUNDADO ]" ANSI_RESET "\n", s->name, s->size);
        } else {
            printf("  - %-15s (Tam: %d) -> " ANSI_GREEN "[ OPERACIONAL - %d dano(s) ]" ANSI_RESET "\n", s->name, s->size, s->hits);
        }
    }
}

void ui_print_hit_animation(const char *ship_name) {
    printf("\n" ANSI_RED ANSI_BOLD "  >>> FOGO! TIRO CERTEIRO NO ALVO! <<<" ANSI_RESET "\n");
    if (ship_name && strlen(ship_name) > 0) {
        printf(ANSI_YELLOW "  Navio atingido: %s!" ANSI_RESET "\n", ship_name);
    }
}

void ui_print_miss_animation(void) {
    printf("\n" ANSI_BLUE ANSI_BOLD "  >>> SPLASH! TIRO NA AGUA... <<<" ANSI_RESET "\n");
}

void ui_print_sunk_animation(const char *ship_name) {
    printf("\n" ANSI_RED ANSI_BOLD "  =================================================" ANSI_RESET "\n");
    printf(ANSI_RED ANSI_BOLD "    ALERTA: O NAVIO '%s' FOI COMPLETAMENTE AFUNDADO!" ANSI_RESET "\n", ship_name);
    printf(ANSI_RED ANSI_BOLD "  =================================================" ANSI_RESET "\n");
}

void ui_print_victory_screen(const Player *winner, const Player *loser) {
    ui_clear_screen();
    ui_print_banner();
    printf("\n");
    printf(ANSI_YELLOW ANSI_BOLD " *************************************************************************\n");
    printf("                    VITORIA NA BATALHA NAVAL!                     \n");
    printf(" *************************************************************************\n" ANSI_RESET);
    printf("\n");
    printf("   O Almirante " ANSI_GREEN ANSI_BOLD "%s" ANSI_RESET " destruiu toda a frota inimiga!\n\n", winner->name);

    printf(" " ANSI_BOLD "Estatisticas Finais:" ANSI_RESET "\n");
    printf("   - Vencedor: " ANSI_GREEN "%s" ANSI_RESET "\n", winner->name);
    printf("     * Total de disparos: %d\n", winner->total_shots);
    printf("     * Tiros certeiros:   %d\n", winner->hits_count);
    if (winner->total_shots > 0) {
        printf("     * Precisao:          %.1f%%\n", ((double)winner->hits_count / winner->total_shots) * 100.0);
    }
    printf("\n");
    printf("   - Adversario: " ANSI_RED "%s" ANSI_RESET "\n", loser->name);
    printf("     * Total de disparos: %d\n", loser->total_shots);
    printf("     * Tiros certeiros:   %d\n", loser->hits_count);
    if (loser->total_shots > 0) {
        printf("     * Precisao:          %.1f%%\n", ((double)loser->hits_count / loser->total_shots) * 100.0);
    }
    printf("\n");
    ui_print_divider();
    ui_pause();
}
