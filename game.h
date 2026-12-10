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

/* --- Модуль 1: карта --- */
typedef struct {
    int rows;
    int cols;
    char grid[MAX_ROWS][MAX_COLS + 1];
    int total_dots;
    Cell player_start;
    Cell ghost_start[MAX_GHOSTS];
    int ghost_count;
} Map;

/* --- Модуль 2: игрок --- */
typedef struct {
    Cell pos;
    int lives;
    int score;
} Player;

/* --- Модуль 3: призраки --- */
typedef struct {
    Cell pos;
    GhostMode mode;
} Ghost;

/* --- Модуль 4: отрисовка и replay --- */
typedef struct {
    FILE *replay;
    int frame;                /* номер шага для лога */
} Renderer;

/* Всё состояние партии */
typedef struct {
    Map map;
    Player player;
    Ghost ghosts[MAX_GHOSTS];
    int dots_eaten;
    GhostMode ghost_mode;
    int running;              /* 1 — игра идёт, 0 — конец */
} Game;

/* Модуль 1 */
int map_load(Game *g, const char *filename);

/* Модуль 2 */
int  player_move(Game *g, char dir);   /* 0 — ок, -1 — проигрыш, 1 — победа */

/* Модуль 3 */
void ghosts_move(Game *g);

/* Модуль 4 */
void render_init(Game *g, const char *replay_file);
void render_frame(Game *g);
void render_close(Game *g);

/* Модуль 1: расстановка фигур после загрузки (нужна всем) */
void game_start(Game *g);

#endif