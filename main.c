

#include "spynet.h"

int main()
{
    Game game;
    int size;
    char input;
    FILE *fp;

    srand(time(NULL));

    fp = fopen("spynet_log.txt", "w");
    if (fp != NULL) {
        fprintf(fp, "=== NEW SESSION ===\n");
        fclose(fp);
    }

    printf("=== SPYNET: PART 1 (SINGLE PLAYER) ===\n");
    printf("Enter Grid Size (5-15): ");
    scanf("%d", &size);

    if (size < 5 || size > 15) {
        printf("Invalid size! Defaulting to 10.\n");
        size = 10;
    }

    init_game(&game, size);

    while (game.game_over == 0) {

        system("clear");   /* if you are on Windows change to system("cls"); */

        display_map(&game);

        printf("Move (w/a/s/d) or q to quit: ");
        scanf(" %c", &input);

        if (input == 'q' || input == 'Q') {
            printf("Agent aborted mission.\n");
            log_move(&game, 'Q', "Player Quit");
            break;
        }

        process_move(&game, input);
    }

    if (game.game_over == 1) {
        printf("\nCONGRATULATIONS! YOU WON!\n");
    } else if (game.game_over == 2) {
        printf("\nGAME OVER. BETTER LUCK NEXT TIME.\n");
    }

    free_memory(&game);
    return 0;
}

