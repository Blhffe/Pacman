#include "game.h"


static Renderer r = { NULL, 0 };


static void print_state(const Game *g, FILE *out, int is_replay) {
    if (out == NULL || g == NULL) {
        return;
    }

    if (is_replay) {
        fprintf(out, "=== FRAME %d ===\n", r.frame);
    }


    fprintf(out, "Score: %d | Lives: %d | Dots: %d/%d\n",
            g->player.score, g->player.lives, g->dots_eaten, g->map.total_dots);

  
    for (int row = 0; row < g->map.rows; row++) {
        for (int col = 0; col < g->map.cols; col++) {
            char ch = g->map.grid[row][col];

       
            for (int i = 0; i < g->map.ghost_count; i++) {
                if (g->ghosts[i].pos.row == row && g->ghosts[i].pos.col == col) {
                  
                    ch = (g->ghosts[i].mode == MODE_FRIGHTENED) ? 'g' : GHOST;
                    break;
                }
            }

            /* Поверх карты и призраков накладываем игрока */
            if (g->player.pos.row == row && g->player.pos.col == col) {
                ch = PLAYER;
            }

            fputc(ch, out);
        }
        fputc('\n', out);
    }

    if (is_replay) {
        fputc('\n', out);
    }
}

void render_init(Game *g, const char *replay_file) {
    (void)g;

    r.frame = 0;
    if (replay_file != NULL) {
        r.replay = fopen(replay_file, "w");
        if (r.replay == NULL) {
            perror("Ошибка открытия файла для записи replay");
        }
    } else {
        r.replay = NULL;
    }
}

void render_frame(Game *g) {
    if (g == NULL) {
        return;
    }

  
    printf("\033[2J\033[H");


    print_state(g, stdout, 0);
    fflush(stdout);


    if (r.replay != NULL) {
        print_state(g, r.replay, 1);
        fflush(r.replay);
    }

    r.frame++;
}

void render_close(Game *g) {
    (void)g;

    if (r.replay != NULL) {
        fprintf(r.replay, "=== END OF REPLAY (Total frames: %d) ===\n", r.frame);
        fclose(r.replay);
        r.replay = NULL;
    }
}
