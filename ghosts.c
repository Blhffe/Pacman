#include "game.h"
#include <limits.h>

static const int D_ROW[4] = {-1, 1,  0, 0};
static const int D_COL[4] = { 0, 0, -1, 1};

static int dist_sq(Cell a, Cell b) {
    int dr = a.row - b.row;
    int dc = a.col - b.col;
    return dr * dr + dc * dc;
}

static int is_valid_move(const Map *map, int r, int c) {
    if (r < 0 || r >= map->rows || c < 0 || c >= map->cols) {
        return 0;
    }
    return map->grid[r][c] != WALL;
}

static int opposite_dir(int dir) {
    switch (dir) {
        case 0: return 1;
        case 1: return 0;
        case 2: return 3;
        case 3: return 2;
        default: return -1;
    }
}

static void update_modes(Game *g) {
    /* Модуль 2 переключил режим в испуг, но таймер ещё не запущен */
    if (g->ghost_mode == MODE_FRIGHTENED && g->fright_timer <= 0) {
        g->fright_timer = 25;
        for (int i = 0; i < g->map.ghost_count; i++) {
            g->ghosts[i].mode = MODE_FRIGHTENED;
            g->ghosts[i].prev_dir = -1;
        }
        return;
    }

    /* Идёт отсчёт испуга */
    if (g->fright_timer > 0) {
        g->fright_timer--;
        if (g->fright_timer > 0) {
            for (int i = 0; i < g->map.ghost_count; i++) {
                g->ghosts[i].mode = MODE_FRIGHTENED;
            }
            return;
        }
    }

    /* Чередование: 15 ходов разбегание, 45 ходов охота */
    GhostMode scheduled = ((g->ghost_tick % 60) < 15) ? MODE_SCATTER : MODE_HUNT;
    g->ghost_mode = scheduled;

    for (int i = 0; i < g->map.ghost_count; i++) {
        if (g->ghosts[i].mode != scheduled) {
            g->ghosts[i].mode = scheduled;
            g->ghosts[i].prev_dir = -1;
        }
    }

    g->ghost_tick++;
}

static Cell get_target_cell(const Game *g, int idx) {
    Cell target = g->player.pos;
    Cell corners[MAX_GHOSTS] = {
        {1, 1},
        {1, g->map.cols - 2},
        {g->map.rows - 2, 1},
        {g->map.rows - 2, g->map.cols - 2}
    };

    if (g->ghosts[idx].mode == MODE_SCATTER) {
        return corners[idx % MAX_GHOSTS];
    }

    switch (idx) {
        case 0: /* Прямое преследование */
            target = g->player.pos;
            break;
        case 1: /* Засада сверху/слева */
            target.row -= 2;
            target.col -= 2;
            break;
        case 2: /* Засада снизу/справа */
            target.row += 2;
            target.col += 2;
            break;
        case 3: /* Осторожный: отступает в угол при приближении */
            if (dist_sq(g->ghosts[idx].pos, g->player.pos) <= 16) {
                target = corners[3];
            }
            break;
    }
    return target;
}

void ghosts_move(Game *g) {
    if (!g || !g->running) return;

    int count = g->map.ghost_count;
    if (count <= 0) return;
    if (count > MAX_GHOSTS) count = MAX_GHOSTS;

    update_modes(g);

    for (int i = 0; i < count; i++) {
        Cell curr = g->ghosts[i].pos;
        int valid_dirs[4];
        int valid_count = 0;

        for (int d = 0; d < 4; d++) {
            if (is_valid_move(&g->map, curr.row + D_ROW[d], curr.col + D_COL[d])) {
                valid_dirs[valid_count++] = d;
            }
        }

        if (valid_count == 0) continue;

        int chosen_dir = valid_dirs[0];

        if (g->ghosts[i].mode == MODE_FRIGHTENED) {
            chosen_dir = valid_dirs[rand() % valid_count];
        } else {
            Cell target = get_target_cell(g, i);
            int min_dist = INT_MAX;
            int opp = opposite_dir(g->ghosts[i].prev_dir);

            for (int k = 0; k < valid_count; k++) {
                int d = valid_dirs[k];
                if (valid_count > 1 && d == opp) continue;

                Cell next = {curr.row + D_ROW[d], curr.col + D_COL[d]};
                int dist = dist_sq(next, target);
                if (dist < min_dist) {
                    min_dist = dist;
                    chosen_dir = d;
                }
            }
        }

        g->ghosts[i].pos.row += D_ROW[chosen_dir];
        g->ghosts[i].pos.col += D_COL[chosen_dir];
        g->ghosts[i].prev_dir = chosen_dir;
    }
}
