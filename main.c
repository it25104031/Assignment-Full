
#include "spynet.h"

int main() {
    Game game;
    int size = 10;
    char input;

    srand(time(NULL));

    printf("=== SPYNET: PART 1 (SINGLE PLAYER) ===\n");
    printf("Enter Grid Size (5-15): ");
    scanf("%d", &size);
   
   
    if(size < 5 || size > 15) {
        printf("Invalid size! Defaulting to 10.\n");
        size = 10;
    }

   
    init_game(&game, size);

    // Game Loop
    while (game.game_over == 0) {
        // Clear screen
        system("clear");

        display_map(&game);

        printf("Move (w/a/s/d) or q to quit: ");
        scanf(" %c", &input); 

        if (input == 'q') {
            printf("Agent aborted mission.\n");
            break;
        }

        process_move(&game, input);
    }

    free_memory(&game);
    return 0;
}

