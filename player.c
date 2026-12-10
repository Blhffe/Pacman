#include <ctype.h>
#include "game.h"

// Обработка столкновений с призраками (-1 при поражении, иначе 0)
static int check_ghost_collisions(Game *g) {
    for (int i = 0; i < g->map.ghost_count; i++) {
        if (g->player.pos.row == g->ghosts[i].pos.row &&
            g->player.pos.col == g->ghosts[i].pos.col) {

            if (g->ghosts[i].mode == MODE_FRIGHTENED) {
                // Съедаем испуганного призрака
                g->player.score += 200;
                g->ghosts[i].pos = g->map.ghost_start[i];
                g->ghosts[i].mode = MODE_HUNT;
            } else {
                // Теряем жизнь и возвращаем всех на старт
                g->player.lives--;
                if (g->player.lives <= 0) {
                    g->running = 0;
                    return -1;
                }

                g->player.pos = g->map.player_start;
                for (int j = 0; j < g->map.ghost_count; j++) {
                    g->ghosts[j].pos = g->map.ghost_start[j];
                    g->ghosts[j].mode = MODE_HUNT;
                }
                g->ghost_mode = MODE_HUNT;
                break;
            }
        }
    }
    return 0;
}

// Ход игрока по WASD (1 - победа, -1 - поражение, 0 - игра продолжается)
int player_move(Game *g, char dir) {
    if (g == NULL || !g->running) {
        return 0;
    }

    int d_row = 0;
    int d_col = 0;
    char cmd = (char)tolower((unsigned char)dir);

    // Определение направления
    if (cmd == 'w') {
        d_row = -1;
    } else if (cmd == 's') {
        d_row = 1;
    } else if (cmd == 'a') {
        d_col = -1;
    } else if (cmd == 'd') {
        d_col = 1;
    } else {
        return check_ghost_collisions(g);
    }

    int next_row = g->player.pos.row + d_row;
    int next_col = g->player.pos.col + d_col;

    // Проверка границ карты и стен
    if (next_row >= 0 && next_row < g->map.rows &&
        next_col >= 0 && next_col < g->map.cols &&
        g->map.grid[next_row][next_col] != WALL) {

        g->player.pos.row = next_row;
        g->player.pos.col = next_col;

        char cell = g->map.grid[next_row][next_col];

        // Сбор точек и энерджайзеров
        // энерджайзер: +50 очков и перевод всех призраков в режим испуга
        //обычная точка: +10 очков
        if (cell == DOT) {
            g->player.score += 10;
            g->dots_eaten++;
            g->map.grid[next_row][next_col] = EMPTY;
        } else if (cell == ENERGIZER) {
            g->player.score += 50;
            g->dots_eaten++;
            g->map.grid[next_row][next_col] = EMPTY;

            g->ghost_mode = MODE_FRIGHTENED;
            g->fright_timer = 0;
            for (int i = 0; i < g->map.ghost_count; i++) {
                g->ghosts[i].mode = MODE_FRIGHTENED;
            }
        }

        // Проверка победы
        if (g->dots_eaten >= g->map.total_dots) {
            g->running = 0;
            return 1;
        }
    }

    return check_ghost_collisions(g);
}