

#include "spynet.h"

int main() {
    Game game;
    int size = 10;
    int mode = 1; 
    char input;

    srand(time(NULL));

    FILE *fp = fopen("spynet_log.txt", "w");
    if(fp) { fprintf(fp, "=== SPYNET PART 2 LOG ===\n"); fclose(fp); }

    printf("=== SPYNET: PART 2 (TWO PLAYER) ===\n");
    printf("Select Mode:\n");
    printf("1. Human vs Human\n");
    printf("2. Human vs Computer\n");
    printf("Choice: ");
    if (scanf("%d", &mode) != 1) mode = 1; 
    if (mode != 1 && mode != 2) mode = 1;

    printf("Enter Grid Size (5-15): ");
    if (scanf("%d", &size) != 1) size = 10;
    
    if(size < 5 || size > 15) {
        printf("Invalid size! Defaulting to 10.\n");
        size = 10;
    }

    init_game(&game, size, mode);

    while (game.game_over == 0) {
        Player *current_p = &game.players[game.current_turn];

        if (!current_p->active) {
            game.current_turn = (game.current_turn + 1) % 2;
            continue; 
        }

        #ifdef _WIN32
            system("cls");
        #else
            system("clear");
        #endif

        display_map(&game);
        printf("\n>> Player %d's Turn (%c) <<\n", game.current_turn + 1, current_p->symbol);

        if (current_p->is_human) {
            printf("Move (w/a/s/d) or q to quit: ");
            scanf(" %c", &input);

            if (input == 'q' || input == 'Q') {
                printf("Player %d Quit the mission.\n", game.current_turn + 1);
                current_p->active = 0;
                log_move(&game, game.current_turn, 'Q', "Quit Game");
                check_game_status(&game); 
            } else {
                process_move(&game, game.current_turn, input);
            }
        } else {
            printf("Computer thinking...\n");
            computer_move(&game, game.current_turn);
        }

        if (game.game_over == 0) {
            game.current_turn = (game.current_turn + 1) % 2;
        }
    }

    display_map(&game);
    if (game.game_over == 1) {
        printf("\n***********************************\n");
        printf("       PLAYER 1 WINS!              \n");
        printf("***********************************\n");
    } else if (game.game_over == 2) {
        printf("\n***********************************\n");
        printf("       PLAYER 2 WINS!              \n");
        printf("***********************************\n");
    } else {
        printf("\n*** DRAW / GAME OVER ***\n");
    }

    free_memory(&game);
    return 0;
}

