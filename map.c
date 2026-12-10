#include "game.h"

int map_load(Game *g, const char *filename) {
    FILE *f = fopen(filename, "r");
    if (f == NULL) {
        fprintf(stderr, "Ошибка: не удалось открыть %s\n", filename);
        return -1;
    }

    memset(g, 0, sizeof(*g));

    char line[MAX_COLS + 16];
    while (fgets(line, sizeof(line), f)) {
        size_t len = strcspn(line, "\r\n");
        line[len] = '\0';
        if (len > MAX_COLS) { fclose(f); return -1; }

        if (g->map.rows >= MAX_ROWS) { fclose(f); return -1; }
        if ((int)len > g->map.cols)
            g->map.cols = (int)len;

        for (size_t c = 0; c < len; c++) {
            char ch = line[c];
            int col = (int)c;
            if (ch != WALL && ch != DOT && ch != ENERGIZER &&
                ch != PLAYER && ch != GHOST)
                ch = EMPTY;

            g->map.grid[g->map.rows][col] = ch;

            if (ch == PLAYER) {
                g->map.player_start.row = g->map.rows;
                g->map.player_start.col = col;
                g->map.grid[g->map.rows][col] = EMPTY;
            } else if (ch == GHOST && g->map.ghost_count < MAX_GHOSTS) {
                g->map.ghost_start[g->map.ghost_count].row = g->map.rows;
                g->map.ghost_start[g->map.ghost_count].col = col;
                g->map.ghost_count++;
                g->map.grid[g->map.rows][col] = EMPTY;
            }
        }
        for (int c = (int)len; c < g->map.cols; c++)
            g->map.grid[g->map.rows][c] = EMPTY;
        g->map.rows++;
    }
    fclose(f);

    if (g->map.rows == 0 || g->map.ghost_count == 0)
        return -1;

    /* считаем точки */
    g->map.total_dots = 0;
    for (int r = 0; r < g->map.rows; r++)
        for (int c = 0; c < g->map.cols; c++)
            if (g->map.grid[r][c] == DOT || g->map.grid[r][c] == ENERGIZER)
                g->map.total_dots++;

    return 0;
}

void game_start(Game *g) {
    g->player.pos = g->map.player_start;
    g->player.lives = 3;
    g->player.score = 0;
    g->dots_eaten = 0;
    g->ghost_mode = MODE_HUNT;
    g->running = 1;
    for (int i = 0; i < g->map.ghost_count; i++) {
        g->ghosts[i].pos = g->map.ghost_start[i];
        g->ghosts[i].mode = g->ghost_mode;
        g->ghosts[i].prev_dir = -1;
    }
    g->fright_timer = 0;
    g->ghost_tick = 0;
}
