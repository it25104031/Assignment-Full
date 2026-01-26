

#include "spynet.h"

int main() {
    Game game;
    int size = 10;
    int mode_input = 1;
    char input;

    srand(time(NULL));

    /* clear old log (start new one) */
    FILE *fp = fopen("spynet_log.txt", "w");
    if (fp) {
        fprintf(fp, "=== SPYNET LOG START ===\n");
        fclose(fp);
    }

    printf("==========================================\n");
    printf("     SPYNET: THE CODEBREAKER PROTOCOL     \n");
    printf("==========================================\n");
    printf("Select Game Mode:\n");
    printf("1. Single Player (Part 1)\n");
    printf("2. Two Player: Human vs Human (Part 2)\n");
    printf("3. Two Player: Human vs Computer (Part 2)\n");
    printf("4. Three Player: All Humans (Part 3)\n");
    printf("5. Three Player: Human vs 2 Computers (Part 3)\n");
    printf("Choice: ");

    /* if user type wrong, just go default */
    if (scanf("%d", &mode_input) != 1) {
        mode_input = 1;
    }
    if (mode_input < 1 || mode_input > 5) {
        mode_input = 1;
    }

    printf("Enter Grid Size (5-15): ");
    if (scanf("%d", &size) != 1) {
        size = 10;
    }

    if (size < 5 || size > 15) {
        printf("Invalid size! Defaulting to 10.\n");
        size = 10;
    }

    /* start game */
    init_game(&game, size, mode_input);

    /* main loop */
    while (game.game_over == 0) {
        Player *current_p = &game.players[game.current_turn];

        /* if player already dead, skip (only for multi) */
        if (!current_p->active) {
            game.current_turn = (game.current_turn + 1) % game.num_players;
            continue;
        }

        #ifdef _WIN32
            system("cls");
        #else
            system("clear");
        #endif

        display_map(&game);

        if (game.mode == MODE_SINGLE) {
            printf("\n>> Agent %c Turn <<\n", current_p->symbol);
        } else {
            printf("\n>> Player %d Turn (%c) <<\n",
                   game.current_turn + 1, current_p->symbol);
        }

        if (current_p->is_human) {
            printf("Move (w/a/s/d) or q to quit: ");
            scanf(" %c", &input);

            if (input == 'q' || input == 'Q') {
                printf("Player %d Aborted Mission.\n", game.current_turn + 1);

                current_p->active = 0;
                log_move(&game, game.current_turn, 'Q', "Quit Game");
                check_game_status(&game);
            } else {
                process_move(&game, game.current_turn, input);
            }
        } else {
            /* computer move (random valid) */
            printf("Thinking...\n");
            computer_move(&game, game.current_turn);
            /* can pause here using getchar if want but not needed */
        }

        /* next turn if game not finished */
        if (game.game_over == 0 && game.mode != MODE_SINGLE) {
            game.current_turn = (game.current_turn + 1) % game.num_players;
        }
    }

    /* final screen */
    display_map(&game);
    printf("\n***********************************\n");

    if (game.game_over >= 1 && game.game_over <= 3) {
        printf("       PLAYER %d WINS!             \n", game.game_over);
    } else if (game.game_over == 4) {
        printf("       GAME OVER (All Failed)      \n");
    }

    printf("***********************************\n");

    free_memory(&game);
    return 0;
}

