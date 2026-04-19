#include "star.h"
#include <stdlib.h>

Star star_new(uint16_t x, uint16_t y, uint8_t brightness) {
    Star s;
    s.x = x;
    s.y = y;
    s.brightness = brightness;
    return s;
}

/* Returns the display character based on brightness, mirroring Rust's match */
const char* star_character(const Star *s) {
    if (s->brightness <= 63)        return ".";
    else if (s->brightness <= 127)  return "*";
    else if (s->brightness <= 191)  return "+";
    else                            return "✦";
}

/* 15% chance to shift brightness by ±8, clamped to [0,255] */
void star_twinkle(Star *s) {
    if (rand() % 100 < 15) {
        int change = (rand() % 17) - 8; /* -8 .. +8 */
        int nb = (int)s->brightness + change;
        if (nb < 0)   nb = 0;
        if (nb > 255) nb = 255;
        s->brightness = (uint8_t)nb;
    }
}
