#ifndef SPYNET_H
#define SPYNET_H

#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MIN_SIZE 5
#define MAX_SIZE 15

#define MODE_SINGLE 1
#define MODE_P2P 2
#define MODE_P2E 3

#define PLAYER1_SYMBOL  '@'
#define PLAYER2_SYMBOL  '&'
#define WALL_SYMBOL    '#'
#define INTEL_SYMBOL   'I'
#define LIFE_SYMBOL    'L'
#define EXTRACT_SYMBOL 'X'
#define EMPTY_SYMBOL   '.'

typedef struct {
    int id;		// 0 or 1
    char symbol;	// @ or #
    int row;
    int col;
    int lives;
    int intel_collected;
    int active;  //active = 1, inactivve = 0
    int is_human;	//1 = human
} Player;

typedef struct {
    char **grid;
    int size;
    Player players[2];		    // Dynamically allocated 2D grid                 
    int total_intel;
    int current_turn;				    //Grid dimension
    int game_over;
    int mode;
} Game;

void init_game(Game *g, int size, int mode );
void allocate_grid(Game *g);
void place_items(Game *g);

void display_map(Game *g);
void log_move(Game *g, int player_idx, char move, const char *message);

void process_move(Game *g,int player_idx, char direction);
void computer_move(Game *g,int player_idx);
int is_valid_move(Game *g, int r, int c);
void check_game_status(Game *g);

void free_memory(Game *g);

#endif

