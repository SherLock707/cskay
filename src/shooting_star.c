#include "shooting_star.h"
#include <stdlib.h>

/* random float in [lo, hi) */
static float frand_range(float lo, float hi) {
    return lo + ((float)rand() / (float)RAND_MAX) * (hi - lo);
}

ShootingStar shooting_star_new(uint16_t width, uint16_t height) {
    ShootingStar ss;
    ss.trail_len = 0;
    ss.alive     = 1;

    ss.vel_x = frand_range(1.5f, 3.5f);
    if (rand() % 2 == 0) ss.vel_x = -ss.vel_x;  /* 50% chance left-moving */
    ss.vel_y = frand_range(0.5f, 1.5f);

    ss.x = (float)(rand() % width);
    ss.y = (float)(rand() % (height / 2));

    return ss;
}

void shooting_star_update(ShootingStar *ss, uint16_t width, uint16_t height) {
    /* Push current position into trail (ring-buffer style) */
    if (ss->trail_len < TRAIL_MAX) {
        ss->trail_x[ss->trail_len] = ss->x;
        ss->trail_y[ss->trail_len] = ss->y;
        ss->trail_len++;
    } else {
        /* Shift trail left to drop oldest entry */
        for (int i = 0; i < TRAIL_MAX - 1; i++) {
            ss->trail_x[i] = ss->trail_x[i + 1];
            ss->trail_y[i] = ss->trail_y[i + 1];
        }
        ss->trail_x[TRAIL_MAX - 1] = ss->x;
        ss->trail_y[TRAIL_MAX - 1] = ss->y;
    }

    ss->x += ss->vel_x;
    ss->y += ss->vel_y;

    if (ss->x < 0.0f || ss->x >= (float)width || ss->y >= (float)height) {
        ss->alive = 0;
    }
}

const char* shooting_star_trail_char(int index, int trail_len) {
    float ratio = (trail_len > 0) ? (float)index / (float)trail_len : 0.0f;
    if (ratio > 0.75f)      return "✦";
    else if (ratio > 0.50f) return "·";
    else if (ratio > 0.25f) return "∙";
    else                    return ".";
}
