#ifndef GAME_H
#define GAME_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define WALL        '#'
#define DOT         '.'
#define ENERGIZER   'o'
#define PLAYER      '@'
#define GHOST       'G'
#define EMPTY       ' '

#define MAX_ROWS    30
#define MAX_COLS    80
#define MAX_GHOSTS  4

typedef enum { MODE_HUNT, MODE_SCATTER, MODE_FRIGHTENED } GhostMode;

typedef struct {
    int row;
    int col;
} Cell;

typedef struct {
    int rows;
    int cols;
    char grid[MAX_ROWS][MAX_COLS + 1];
    int total_dots;
    Cell player_start;
    Cell ghost_start[MAX_GHOSTS];
    int ghost_count;
} Map;

typedef struct {
    Cell pos;
    int lives;
    int score;
} Player;

typedef struct {
    Cell pos;
    GhostMode mode;
    int prev_dir;             
} Ghost;


typedef struct {
    FILE *replay;
    int frame;               
} Renderer;


typedef struct {
    Map map;
    Player player;
    Ghost ghosts[MAX_GHOSTS];
    Renderer renderer;        
    int dots_eaten;
    GhostMode ghost_mode;
    int ghost_tick;         
    int fright_timer;         
    int running;              
} Game;

int  map_load(Game *g, const char *filename);
void game_start(Game *g);    

int  player_move(Game *g, char dir);   


void ghosts_move(Game *g);


void render_init(Game *g, const char *replay_file);
void render_frame(Game *g);
void render_close(Game *g);

#endif
