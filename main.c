#include "game.h"
#include <time.h>
#include <ctype.h>

#ifdef _WIN32
#else
#include <termios.h>
#include <unistd.h>
static struct termios saved;

static void input_restore(void) { tcsetattr(STDIN_FILENO, TCSANOW, &saved); }

/* чтение клавиш без Enter */
static void input_init(void) {
    if (tcgetattr(STDIN_FILENO, &saved) != 0) return;
    struct termios raw = saved;
    raw.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &raw);
    atexit(input_restore);
}
static int read_key(void) { return getchar(); }
#endif

static void show(Game *g) {
    render_frame(g);
    printf("WASD - ход, Q - выход\n");
    fflush(stdout);
}

int main(int argc, char **argv) {
    static Game g;
    const char *map_file = argc > 1 ? argv[1] : "map.txt";

    if (map_load(&g, map_file) != 0) {
        fprintf(stderr, "Не удалось загрузить карту %s\n", map_file);
        return 1;
    }

    srand((unsigned)time(NULL));
    input_init();
    game_start(&g);
    render_init(&g, "replay.txt");
    show(&g);

    while (g.running) {
        int key = read_key();
        if (key == EOF) break;
        key = tolower(key);
        if (key == 'q') break;
        if (key != 'w' && key != 'a' && key != 's' && key != 'd') continue;

        Cell player_prev = g.player.pos;
        int lives = g.player.lives;

        player_move(&g, (char)key);

        /* после потери жизни призраки пропускают ход */
        if (g.running && g.player.lives == lives) {
            Cell ghost_prev[MAX_GHOSTS];
            for (int i = 0; i < g.map.ghost_count; i++)
                ghost_prev[i] = g.ghosts[i].pos;
            ghosts_move(&g);

            /* игрок и призрак поменялись клетками: считаем это столкновением */
            for (int i = 0; i < g.map.ghost_count; i++) {
                Cell now = g.ghosts[i].pos, old = ghost_prev[i], p = g.player.pos;
                if (now.row == player_prev.row && now.col == player_prev.col &&
                    old.row == p.row && old.col == p.col)
                    g.ghosts[i].pos = p;
            }
            /* без направления player_move только проверяет столкновения */
            player_move(&g, 0);
        }
        show(&g);
    }

    if (g.player.lives <= 0)
        printf("Игра окончена. Счёт: %d\n", g.player.score);
    else if (g.dots_eaten >= g.map.total_dots)
        printf("Победа! Счёт: %d\n", g.player.score);
    else
        printf("Выход. Счёт: %d\n", g.player.score);

    render_close(&g);
    return 0;
}
