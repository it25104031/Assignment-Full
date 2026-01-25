
#include "spynet.h"

int main() {
    Game game;
    int size = 10;
    int mode_input = 1;
    char input;

    srand(time(NULL));

    // Reset log file
    FILE *fp = fopen("spynet_log.txt", "w");
    if(fp) { fprintf(fp, "SPYNET LOG START \n"); fclose(fp); }

    printf("==========================================\n");
    printf("     SPYNET: THE CODEBREAKER PROTOCOL     \n");
    printf("==========================================\n");
    printf("Select Game Mode:\n");
    printf("1. Single Player \n");
    printf("2. Two Player: Human vs Human \n");
    printf("3. Two Player: Human vs Computer\n");
    printf("Choice: ");
   
    if (scanf("%d", &mode_input) != 1) mode_input = 1;
    if (mode_input < 1 || mode_input > 3) mode_input = 1;

    printf("Enter Grid Size (5-15): ");
    if (scanf("%d", &size) != 1) size = 10;
    if(size < 5 || size > 15) {
        printf("Invalid size! Defaulting to 10.\n");
        size = 10;
    }

    init_game(&game, size, mode_input);

    // Game Loop
    while (game.game_over == 0) {
        Player *current_p = &game.players[game.current_turn];

        // Skip turn if player is eliminated 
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
       
        if (game.mode == MODE_SINGLE) {
            printf("\n>> Agent %c's Turn <<\n", current_p->symbol);
        } else {
            printf("\n>> Player %d's Turn (%c) <<\n", game.current_turn + 1, current_p->symbol);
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
            // Computer Logic
            printf("Computer thinking...\n");
            computer_move(&game, game.current_turn);
        }

    
        if (game.game_over == 0 && game.mode != MODE_SINGLE) {
            game.current_turn = (game.current_turn + 1) % 2;
        }
    }

    // Final Result Display
    display_map(&game);
    printf("\n***********************************\n");
    if (game.game_over == 1) {
        printf("       PLAYER 1 WINS!              \n");
    } else if (game.game_over == 2) {
        printf("       PLAYER 2 WINS!              \n");
    } else if (game.game_over == 4) {
        printf("       MISSION FAILED (Game Over)  \n");
    } else {
        printf("       Draw/both elminated      \n");
    }
    printf("***********************************\n");

    free_memory(&game);
    return 0;
}

