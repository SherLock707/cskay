#ifndef STAR_H
#define STAR_H

#include <stdint.h>

typedef struct {
    uint16_t x;
    uint16_t y;
    uint8_t  brightness;
} Star;

Star star_new(uint16_t x, uint16_t y, uint8_t brightness);
const char* star_character(const Star *s);
void star_twinkle(Star *s);

#endif /* STAR_H */
