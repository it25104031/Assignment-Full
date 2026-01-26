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
#define MODE_3P_HUMAN 4   //all human
#define MODE_3P_AI 5       //Human vs 2 computer

#define PLAYER1_SYMBOL  '@'
#define PLAYER2_SYMBOL  '&'
#define PLAYER3_SYMBOL  '$'
#define WALL_SYMBOL    '#'
#define INTEL_SYMBOL   'I'
#define LIFE_SYMBOL    'L'
#define EXTRACT_SYMBOL 'X'
#define EMPTY_SYMBOL   '.'

typedef struct {
    int id;		// 0 or 1 or 2
    char symbol;	// @ or # or $
    int row;
    int col;
    int lives;
    int intel_collected;
    int active;  //active = 1, inactivve = 0
    int is_human;	//1 = human  0=computer
} Player;

typedef struct {
    char **grid;
    int size;
    Player players[3];    // Dynamically allocated 2D grid
    int num_players;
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

