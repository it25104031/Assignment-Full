

#include "spynet.h"

void check_game_status(Game *g) {
    for (int i = 0; i < 2; i++) {
        if (g->players[i].active && g->players[i].lives <= 0) {
            printf(">>> PLAYER %d ELIMINATED (0 Lives) <<<\n", i + 1);
            g->players[i].active = 0;
        }
    }

    if (g->mode == MODE_SINGLE) {
        if (!g->players[0].active && g->game_over == 0) {
            g->game_over = 4;
        }
    } else {
        if (g->players[0].active && !g->players[1].active) {
            g->game_over = 1;
        } else if (!g->players[0].active && g->players[1].active) {
            g->game_over = 2;
        } else if (!g->players[0].active && !g->players[1].active) {
            g->game_over = 3;
        }
    }
}

void allocate_grid(Game *g) {
    g->grid = (char **)malloc(g->size * sizeof(char *));
    for (int i = 0; i < g->size; i++) {
        g->grid[i] = (char *)malloc(g->size * sizeof(char));
        for (int j = 0; j < g->size; j++) {
            g->grid[i][j] = EMPTY_SYMBOL;
        }
    }
}

void place_items(Game *g) {
    int r, c;

    g->players[0].row = rand() % g->size;
    g->players[0].col = rand() % g->size;

    if (g->mode != MODE_SINGLE) {
        do {
            r = rand() % g->size;
            c = rand() % g->size;
        } while (r == g->players[0].row && c == g->players[0].col);
        g->players[1].row = r;
        g->players[1].col = c;
    } else {
        g->players[1].row = -1;
        g->players[1].col = -1;
    }

    do {
        r = rand() % g->size;
        c = rand() % g->size;
    } while ((r == g->players[0].row && c == g->players[0].col) ||
             (g->mode != MODE_SINGLE && r == g->players[1].row && c == g->players[1].col));
    g->grid[r][c] = EXTRACT_SYMBOL;

    g->total_intel = 3;
    int placed_intel = 0;
    while (placed_intel < g->total_intel) {
        r = rand() % g->size;
        c = rand() % g->size;

        int on_p1 = (r == g->players[0].row && c == g->players[0].col);
        int on_p2 = (g->mode != MODE_SINGLE && r == g->players[1].row && c == g->players[1].col);

        if (!on_p1 && !on_p2 && g->grid[r][c] == EMPTY_SYMBOL) {
            g->grid[r][c] = INTEL_SYMBOL;
            placed_intel++;
        }
    }

    int placed_lives = 0;
    while (placed_lives < 2) {
        r = rand() % g->size;
        c = rand() % g->size;

        int on_p1 = (r == g->players[0].row && c == g->players[0].col);
        int on_p2 = (g->mode != MODE_SINGLE && r == g->players[1].row && c == g->players[1].col);

        if (!on_p1 && !on_p2 && g->grid[r][c] == EMPTY_SYMBOL) {
            g->grid[r][c] = LIFE_SYMBOL;
            placed_lives++;
        }
    }

    int num_walls = (g->size * g->size) * 0.15;
    int placed_walls = 0;
    while (placed_walls < num_walls) {
        r = rand() % g->size;
        c = rand() % g->size;

        int on_p1 = (r == g->players[0].row && c == g->players[0].col);
        int on_p2 = (g->mode != MODE_SINGLE && r == g->players[1].row && c == g->players[1].col);

        if (!on_p1 && !on_p2 && g->grid[r][c] == EMPTY_SYMBOL) {
            g->grid[r][c] = WALL_SYMBOL;
            placed_walls++;
        }
    }
}

void init_game(Game *g, int size, int mode) {
    g->size = size;
    g->mode = mode;
    g->game_over = 0;

    g->current_turn = 0;

    g->players[0].id = 0;
    g->players[0].symbol = PLAYER1_SYMBOL;
    g->players[0].lives = 3;
    g->players[0].intel_collected = 0;
    g->players[0].active = 1;
    g->players[0].is_human = 1;

    g->players[1].id = 1;
    g->players[1].symbol = PLAYER2_SYMBOL;
    g->players[1].lives = 3;
    g->players[1].intel_collected = 0;

    if (mode == MODE_SINGLE) {
        g->players[1].active = 0;
        g->players[1].is_human = 0;
    } else {
        g->players[1].active = 1;
        if (mode == MODE_P2E) g->players[1].is_human = 0;
        else g->players[1].is_human = 1;
    }

    allocate_grid(g);
    place_items(g);

    char msg[50];
    sprintf(msg, "Game Initialized (Mode %d)", mode);
    log_move(g, -1, '-', msg);
}

void display_map(Game *g) {
    printf("\n   ");
    for (int k = 0; k < g->size; k++) printf("---");
    printf("\n");

    for (int i = 0; i < g->size; i++) {
        printf(" | ");
        for (int j = 0; j < g->size; j++) {
            int p1_here = (i == g->players[0].row && j == g->players[0].col && g->players[0].active);
            int p2_here = (g->mode != MODE_SINGLE && i == g->players[1].row && j == g->players[1].col && g->players[1].active);

            if (p1_here && p2_here) printf("!  ");
            else if (p1_here) printf("%c  ", g->players[0].symbol);
            else if (p2_here) printf("%c  ", g->players[1].symbol);
            else printf("%c  ", g->grid[i][j]);
        }
        printf("|\n");
    }

    printf("   ");
    for (int k = 0; k < g->size; k++) printf("---");
    printf("\n");

    if (g->mode == MODE_SINGLE) {
        printf("STATS | [Agent %c] Lives: %d | Intel: %d/%d\n",
               g->players[0].symbol, g->players[0].lives,
               g->players[0].intel_collected, g->total_intel);
    } else {
        printf("STATS | [P1 %c] Lives: %d Intel: %d | [P2 %c] Lives: %d Intel: %d\n",
               g->players[0].symbol, g->players[0].lives, g->players[0].intel_collected,
               g->players[1].symbol, g->players[1].lives, g->players[1].intel_collected);
    }
}

void log_move(Game *g, int player_idx, char move, const char *message) {
    FILE *fp = fopen("spynet_log.txt", "a");
    if (!fp) return;

    if (player_idx != -1)
        fprintf(fp, "Turn: Player %d | Move: %c | %s\n", player_idx + 1, move, message);
    else
        fprintf(fp, "System: %s\n", message);

    if (g->mode == MODE_SINGLE) {
        fprintf(fp, "Stats: P1 Lives=%d Intel=%d\n",
                g->players[0].lives, g->players[0].intel_collected);
    } else {
        fprintf(fp, "Stats: P1 Lives=%d Intel=%d | P2 Lives=%d Intel=%d\n",
                g->players[0].lives, g->players[0].intel_collected,
                g->players[1].lives, g->players[1].intel_collected);
    }

    fprintf(fp, "Grid Snapshot Saved.\n-----------------\n");
    fclose(fp);
}

int is_valid_move(Game *g, int r, int c) {
    if (r < 0 || r >= g->size || c < 0 || c >= g->size) return 0;
    if (g->grid[r][c] == WALL_SYMBOL) return 0;
    return 1;
}

void process_move(Game *g, int player_idx, char direction) {
    Player *p = &g->players[player_idx];
    if (!p->active) return;

    int new_r = p->row;
    int new_c = p->col;
    char msg[100];

    switch (direction) {
        case 'w': case 'W': new_r--; break;
        case 's': case 'S': new_r++; break;
        case 'a': case 'A': new_c--; break;
        case 'd': case 'D': new_c++; break;
        default:
            printf("Invalid Input! Player %d loses 1 life.\n", player_idx + 1);
            p->lives--;
            snprintf(msg, 100, "Invalid Input");
            check_game_status(g);
            log_move(g, player_idx, direction, msg);
            return;
    }

    if (is_valid_move(g, new_r, new_c)) {
        p->row = new_r;
        p->col = new_c;

        char item = g->grid[new_r][new_c];

        if (item == INTEL_SYMBOL) {
            p->intel_collected++;
            g->grid[new_r][new_c] = EMPTY_SYMBOL;
            printf(">>> Player %d Found Intel!\n", player_idx + 1);
            snprintf(msg, 100, "Collected Intel at (%d,%d)", new_r, new_c);

        } else if (item == LIFE_SYMBOL) {
            p->lives++;
            g->grid[new_r][new_c] = EMPTY_SYMBOL;
            printf(">>> Player %d Found Extra Life!\n", player_idx + 1);
            snprintf(msg, 100, "Collected Life at (%d,%d)", new_r, new_c);

        } else if (item == EXTRACT_SYMBOL) {
            if (p->intel_collected == g->total_intel) {
                printf(">>> PLAYER %d EXTRACTED SUCCESSFULLY!\n", player_idx + 1);
                g->game_over = (player_idx == 0) ? 1 : 2;
                snprintf(msg, 100, "Extraction Successful (WIN)");
            } else {
                printf(">>> PLAYER %d FAILED EXTRACTION (Missing Intel)\n", player_idx + 1);
                p->active = 0;
                snprintf(msg, 100, "Extraction Failed (Eliminated)");
            }

        } else {
            snprintf(msg, 100, "Moved to (%d,%d)", new_r, new_c);
        }

    } else {
        printf(">>> BLOCKED! Player %d lost a life.\n", player_idx + 1);
        p->lives--;
        snprintf(msg, 100, "Blocked by Wall/Boundary");
    }

    check_game_status(g);
    log_move(g, player_idx, direction, msg);
}

void computer_move(Game *g, int player_idx) {
    char moves[] = {'w', 'a', 's', 'd'};
    int attempts = 0;
    char selected_move = 'w';

    while (attempts < 10) {
        selected_move = moves[rand() % 4];
        Player *p = &g->players[player_idx];
        int r = p->row, c = p->col;

        if (selected_move == 'w') r--;
        if (selected_move == 's') r++;
        if (selected_move == 'a') c--;
        if (selected_move == 'd') c++;

        if (is_valid_move(g, r, c)) break;
        attempts++;
    }

    printf("Computer plays: %c\n", selected_move);
    process_move(g, player_idx, selected_move);
}

void free_memory(Game *g) {
    for (int i = 0; i < g->size; i++) {
        free(g->grid[i]);
    }
    free(g->grid);
}

