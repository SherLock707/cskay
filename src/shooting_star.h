#ifndef SHOOTING_STAR_H
#define SHOOTING_STAR_H

#include <stdint.h>

#define TRAIL_MAX 12

typedef struct {
    float trail_x[TRAIL_MAX];
    float trail_y[TRAIL_MAX];
    int   trail_len;
    float x;
    float y;
    float vel_x;
    float vel_y;
    int   alive;
} ShootingStar;

ShootingStar shooting_star_new(uint16_t width, uint16_t height);
void         shooting_star_update(ShootingStar *ss, uint16_t width, uint16_t height);
const char*  shooting_star_trail_char(int index, int trail_len);

#endif /* SHOOTING_STAR_H */
