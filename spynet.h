#ifndef SPYNET_H
#define SPYNET_H

#include <stdio.h>
#include <stdlib.h>

#define MIN_SIZE 5
#define MAX_SIZE 15

#define PLAYER_SYMBOL '@'
#define WALL_SYMBOL   '#'
#define INTEL_SYMBOL  'I'
#define LIFE_SYMBOL   'L'
#define EXTRACT_SYMBOL 'X'
#define EMPTY_SYMBOL  '.'

typedef struct {
    int row;
    int col;
    int lives;
    int intel_collected;
    int active; // 1 = active, 0 = inactive
} Player;

typedef struct {
    char **grid;       // Dynamically allocated 2D grid
    int size;          // Grid dimension
    Player p1;
    int total_intel;
} Game;

void init_game(Game *g, int size);
void allocate_grid(Game *g);
void place_items(Game *g);

void display_map(Game *g);
void log_move(Game *g, char move, const char *message);

void process_move(Game *g, char direction);
int is_valid_move(Game *g, int r, int c);
int check_win_condition(Game *g);

void free_memory(Game *g);

#endif
