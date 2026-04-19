#define _DEFAULT_SOURCE
#define _XOPEN_SOURCE 500
#include <ncurses.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <unistd.h>
#include <locale.h>
#include <signal.h>

#include "star.h"
#include "shooting_star.h"

/* Restore terminal and exit cleanly on Ctrl-C / SIGTERM */
static void sig_cleanup(int sig) {
    (void)sig;
    endwin();
    _exit(0);
}

#define NUM_STARS        150
#define MAX_SHOOTING     32  /* max simultaneous shooting stars */
#define FRAME_DELAY_US   50000  /* 50 ms → ~20 fps */

/* ---------------------------------------------------------------------------
 * Colour pair IDs
 * ------------------------------------------------------------------------- */
#define PAIR_WHITE      1
#define PAIR_GREY       2
#define PAIR_DARK       3

int main(void) {
    setlocale(LC_ALL, "");
    srand((unsigned int)time(NULL));

    /* -----------------------------------------------------------------------
     * ncurses init
     * --------------------------------------------------------------------- */
    signal(SIGINT,  sig_cleanup);
    signal(SIGTERM, sig_cleanup);

    initscr();
    cbreak();
    noecho();
    keypad(stdscr, TRUE);
    nodelay(stdscr, TRUE);   /* non-blocking getch() */
    curs_set(0);             /* hide cursor */

    if (has_colors()) {
        start_color();
        init_pair(PAIR_WHITE, COLOR_WHITE,   COLOR_BLACK);
        init_pair(PAIR_GREY,  COLOR_CYAN,    COLOR_BLACK);
        init_pair(PAIR_DARK,  COLOR_BLUE,    COLOR_BLACK);
    }


    int height, width;
    getmaxyx(stdscr, height, width);
    int use_colors = has_colors();

    /* -----------------------------------------------------------------------
     * Initialise background stars
     * --------------------------------------------------------------------- */
    Star stars[NUM_STARS];
    for (int i = 0; i < NUM_STARS; i++) {
        stars[i] = star_new(
            (uint16_t)(rand() % width),
            (uint16_t)(rand() % height),
            (uint8_t)(rand() % 256)
        );
    }

    /* -----------------------------------------------------------------------
     * Shooting-star pool
     * --------------------------------------------------------------------- */
    ShootingStar shooting[MAX_SHOOTING];
    int ss_count = 0;
    unsigned int frame_count = 0;

    /* -----------------------------------------------------------------------
     * Main loop
     * --------------------------------------------------------------------- */
    for (;;) {
        /* -- Input ---------------------------------------------------------- */
        int ch = getch();
        if (ch == 'q' || ch == 'Q' || ch == 27 /* ESC */) break;

        /* Re-query terminal size in case of resize */
        getmaxyx(stdscr, height, width);

        /* -- Spawn shooting star every 60 frames (70% probability) ---------- */
        frame_count++;
        if (frame_count % 60 == 0 && (rand() % 100 < 70)) {
            if (ss_count < MAX_SHOOTING) {
                shooting[ss_count] = shooting_star_new(
                    (uint16_t)width, (uint16_t)height);
                ss_count++;
            }
        }

        /* -- Update --------------------------------------------------------- */
        for (int i = 0; i < NUM_STARS; i++) {
            star_twinkle(&stars[i]);
        }

        /* Update shooting stars and compact the live list */
        for (int i = 0; i < ss_count; i++) {
            shooting_star_update(&shooting[i], (uint16_t)width, (uint16_t)height);
        }
        /* Remove dead shooting stars — forward loop so swapped entries are re-checked */
        {
            int i = 0;
            while (i < ss_count) {
                if (!shooting[i].alive) {
                    shooting[i] = shooting[--ss_count]; /* swap with last live */
                } else {
                    i++;
                }
            }
        }

        /* -- Draw ----------------------------------------------------------- */
        clear();

        /* Background stars */
        for (int i = 0; i < NUM_STARS; i++) {
            Star *s = &stars[i];
            if (s->x >= (uint16_t)width || s->y >= (uint16_t)height) continue;

            int pair = (s->brightness > 128) ? PAIR_WHITE : PAIR_DARK;
            if (use_colors) attron(COLOR_PAIR(pair));
            mvprintw(s->y, s->x, "%s", star_character(s));
            if (use_colors) attroff(COLOR_PAIR(pair));
        }

        /* Shooting stars */
        for (int i = 0; i < ss_count; i++) {
            ShootingStar *ss = &shooting[i];
            int tlen = ss->trail_len;

            /* Draw trail */
            for (int t = 0; t < tlen; t++) {
                int tx = (int)ss->trail_x[t];
                int ty = (int)ss->trail_y[t];
                if (tx < 0 || tx >= width || ty < 0 || ty >= height) continue;

                int pair;
                if (t > tlen * 3 / 4)      pair = PAIR_WHITE;
                else if (t > tlen / 2)     pair = PAIR_GREY;
                else                       pair = PAIR_DARK;

                if (use_colors) attron(COLOR_PAIR(pair));
                mvprintw(ty, tx, "%s", shooting_star_trail_char(t, tlen));
                if (use_colors) attroff(COLOR_PAIR(pair));
            }

            /* Draw head */
            int hx = (int)ss->x;
            int hy = (int)ss->y;
            if (hx >= 0 && hx < width && hy >= 0 && hy < height) {
                if (use_colors) attron(COLOR_PAIR(PAIR_WHITE) | A_BOLD);
                mvprintw(hy, hx, "✦");
                if (use_colors) attroff(COLOR_PAIR(PAIR_WHITE) | A_BOLD);
            }
        }

        refresh();
        usleep(FRAME_DELAY_US);
    }

    /* -----------------------------------------------------------------------
     * Cleanup
     * --------------------------------------------------------------------- */
    endwin();
    return 0;
}
