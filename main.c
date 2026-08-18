#include "types.h"
#include "ui.h"
#include "game.h"
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

static void safe_read_line(char *buffer, int size) {
    if (!fgets(buffer, size, stdin)) {
        buffer[0] = '\0';
        return;
    }
    size_t len = strlen(buffer);
    while (len > 0 && (buffer[len - 1] == '\n' || buffer[len - 1] == '\r')) {
        buffer[len - 1] = '\0';
        len--;
    }
}

int main(void) {
    // Inicialização da interface (ANSI, UTF-8 no Windows) e semente aleatória
    ui_init();
    srand((unsigned int)time(NULL));

    char input[32];
    bool running = true;

    while (running) {
        ui_clear_screen();
        ui_print_menu();

        safe_read_line(input, sizeof(input));
        if (strlen(input) == 0) continue;

        switch (input[0]) {
            case '1':
                game_start(MODE_PVE);
                break;
            case '2':
                game_start(MODE_PVP);
                break;
            case '3':
                ui_print_rules();
                break;
            case '4':
                ui_clear_screen();
                printf("\n" ANSI_CYAN " Obrigado por jogar Batalha Naval! Ate a proxima batalha, Almirante.\n\n" ANSI_RESET);
                running = false;
                break;
            default:
                printf(ANSI_RED "\n Opcao invalida! Pressione 1, 2, 3 ou 4.\n" ANSI_RESET);
                ui_sleep_ms(1200);
                break;
        }
    }

    return 0;
}
