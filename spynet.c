

#include "spynet.h"

/* check if game is over or someone dead etc */
void check_game_status(Game *g) {
    int active_count = 0;
    int last_active_id = -1;

    // checking lives and counting active players
    for (int i = 0; i < g->num_players; i++) {
        if (g->players[i].active) {
            if (g->players[i].lives <= 0) {
                printf(">>> PLAYER %d ELIMINATED (no lives left) <<<\n", i + 1);
                g->players[i].active = 0;
            } else {
                active_count++;
                last_active_id = i;
            }
        }
    }

    // win or lose part
    if (g->mode == MODE_SINGLE) {
        if (active_count == 0 && g->game_over == 0) {
            g->game_over = 4; // player lost
        }
    } else {
        if (active_count == 1) {
            g->game_over = last_active_id + 1; // last player win
        } else if (active_count == 0) {
            g->game_over = 4; // draw situation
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

    // placing players randomly
    for (int i = 0; i < g->num_players; i++) {
        int collision;
        do {
            collision = 0;
            r = rand() % g->size;
            c = rand() % g->size;

            for (int j = 0; j < i; j++) {
                if (r == g->players[j].row && c == g->players[j].col)
                    collision = 1;
            }
        } while (collision);

        g->players[i].row = r;
        g->players[i].col = c;
    }

    // extraction point
    int valid_x;
    do {
        valid_x = 1;
        r = rand() % g->size;
        c = rand() % g->size;

        for (int i = 0; i < g->num_players; i++) {
            if (r == g->players[i].row && c == g->players[i].col)
                valid_x = 0;
        }
    } while (!valid_x);

    g->grid[r][c] = EXTRACT_SYMBOL;

    // intel placing
    g->total_intel = 3;
    int placed_intel = 0;

    while (placed_intel < g->total_intel) {
        r = rand() % g->size;
        c = rand() % g->size;

        int occupied = 0;
        for (int i = 0; i < g->num_players; i++) {
            if (r == g->players[i].row && c == g->players[i].col)
                occupied = 1;
        }

        if (!occupied && g->grid[r][c] == EMPTY_SYMBOL) {
            g->grid[r][c] = INTEL_SYMBOL;
            placed_intel++;
        }
    }

    // extra life items
    int placed_lives = 0;
    while (placed_lives < 2) {
        r = rand() % g->size;
        c = rand() % g->size;

        int occupied = 0;
        for (int i = 0; i < g->num_players; i++) {
            if (r == g->players[i].row && c == g->players[i].col)
                occupied = 1;
        }

        if (!occupied && g->grid[r][c] == EMPTY_SYMBOL) {
            g->grid[r][c] = LIFE_SYMBOL;
            placed_lives++;
        }
    }

    // walls
    int num_walls = (g->size * g->size) * 0.15;
    int placed_walls = 0;

    while (placed_walls < num_walls) {
        r = rand() % g->size;
        c = rand() % g->size;

        int occupied = 0;
        for (int i = 0; i < g->num_players; i++) {
            if (r == g->players[i].row && c == g->players[i].col)
                occupied = 1;
        }

        if (!occupied && g->grid[r][c] == EMPTY_SYMBOL) {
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

    // decide players
    if (mode == MODE_SINGLE)
        g->num_players = 1;
    else if (mode == MODE_P2P || mode == MODE_P2E)
        g->num_players = 2;
    else
        g->num_players = 3;

    char symbols[] = {PLAYER1_SYMBOL, PLAYER2_SYMBOL, PLAYER3_SYMBOL};

    for (int i = 0; i < 3; i++) {
        g->players[i].id = i;
        g->players[i].symbol = symbols[i];
        g->players[i].lives = 3;
        g->players[i].intel_collected = 0;

        if (i < g->num_players)
            g->players[i].active = 1;
        else
            g->players[i].active = 0;

        g->players[i].is_human = 1;
    }

    // ai setup
    if (mode == MODE_P2E) {
        g->players[1].is_human = 0;
    }
    if (mode == MODE_3P_AI){
        g->players[1].is_human = 0;
        g->players[2].is_human = 0;
    }

    allocate_grid(g);
    place_items(g);

    char msg[50];
    sprintf(msg, "Game Init (mode %d, players %d)", mode, g->num_players);
    log_move(g, -1, '-', msg);
}

void display_map(Game *g) {
    printf("\n   ");
    for (int k = 0; k < g->size; k++) printf("---");
    printf("\n");

    for (int i = 0; i < g->size; i++) {
        printf(" | ");
        for (int j = 0; j < g->size; j++) {

            int p_here[3] = {0};
            int count_here = 0;
            int last_seen = -1;

            for (int p = 0; p < g->num_players; p++) {
                if (g->players[p].active &&
                    g->players[p].row == i &&
                    g->players[p].col == j) {
                    p_here[p] = 1;
                    count_here++;
                    last_seen = p;
                }
            }

            if (count_here > 1)
                printf("!  ");
            else if (count_here == 1)
                printf("%c  ", g->players[last_seen].symbol);
            else
                printf("%c  ", g->grid[i][j]);
        }
        printf("|\n");
    }

    printf("   ");
    for (int k = 0; k < g->size; k++) printf("---");
    printf("\n");

    // stats
    printf("STATS:\n");
    for (int i = 0; i < g->num_players; i++) {
        if (g->players[i].active)
            printf("[P%d %c] Lives:%d Intel:%d ",
                   i + 1,
                   g->players[i].symbol,
                   g->players[i].lives,
                   g->players[i].intel_collected);
        else
            printf("[P%d %c] ELIMINATED ", i + 1, g->players[i].symbol);

        if (i < g->num_players - 1) printf("| ");
    }
    printf("\n");
}

void log_move(Game *g, int player_idx, char move, const char *message) {
    FILE *fp = fopen("spynet_log.txt", "a");
    if (!fp) return;

    if (player_idx != -1)
        fprintf(fp, "Turn P%d | Move %c | %s\n", player_idx + 1, move, message);
    else
        fprintf(fp, "System | %s\n", message);

    fprintf(fp, "Stats: ");
    for (int i = 0; i < g->num_players; i++) {
        fprintf(fp, "P%d(L:%d I:%d) ",
                i + 1,
                g->players[i].lives,
                g->players[i].intel_collected);
    }
    fprintf(fp, "\n-----------------\n");
    fclose(fp);
}

int is_valid_move(Game *g, int r, int c) {
    if (r < 0 || r >= g->size || c < 0 || c >= g->size)
        return 0;
    if (g->grid[r][c] == WALL_SYMBOL)
        return 0;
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
            printf("Invalid key! Player %d lost life\n", player_idx + 1);
            p->lives--;
            snprintf(msg, 100, "Invalid input");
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
            printf(">>> Player %d got intel\n", player_idx + 1);
            snprintf(msg, 100, "Intel collected");
        } else if (item == LIFE_SYMBOL) {
            p->lives++;
            g->grid[new_r][new_c] = EMPTY_SYMBOL;
            printf(">>> Player %d got extra life\n", player_idx + 1);
            snprintf(msg, 100, "Life collected");
        } else if (item == EXTRACT_SYMBOL) {
            if (p->intel_collected == g->total_intel) {
                printf(">>> PLAYER %d ESCAPED SUCCESS\n", player_idx + 1);
                g->game_over = player_idx + 1;
                snprintf(msg, 100, "Extraction success");
            } else {
                printf(">>> PLAYER %d extraction fail\n", player_idx + 1);
                p->active = 0;
                snprintf(msg, 100, "Extraction failed");
            }
        } else {
            snprintf(msg, 100, "Moved to (%d,%d)", new_r, new_c);
        }
    } else {
        printf(">>> BLOCKED move! Life lost\n");
        p->lives--;
        snprintf(msg, 100, "Blocked by wall or edge");
    }

    check_game_status(g);
    log_move(g, player_idx, direction, msg);
}

void computer_move(Game *g, int player_idx) {
    char moves[] = {'w', 'a', 's', 'd'};
    int tries = 0;
    char selected = 'w';

    while (tries < 10) {
        selected = moves[rand() % 4];
        Player *p = &g->players[player_idx];
        int r = p->row;
        int c = p->col;

        if (selected == 'w') r--;
        if (selected == 's') r++;
        if (selected == 'a') c--;
        if (selected == 'd') c++;

        if (is_valid_move(g, r, c))
            break;

        tries++;
    }

    printf("Computer P%d move: %c\n", player_idx + 1, selected);
    process_move(g, player_idx, selected);
}

void free_memory(Game *g) {
    for (int i = 0; i < g->size; i++) {
        free(g->grid[i]);
    }
    free(g->grid);
}

