#ifndef FIG_FONT_H
#define FIG_FONT_H "4x4"
#include "../chars.hpp"
#define PX_WIDTH 4U
#define PX_HEIGHT 4U
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wparentheses"


const struct Img bslash =
B+W*3 |
W+B+W*2 |
W*2+B+W |
W*3+B;

const struct Img fslash =
W*3+B |
W*2+B+W |
W+B+W*2 |
B+W*3;

const struct Img line = Img(W+B*2+W) * 4;

const struct Img uscore = Img(W * 4) * 3 | B * 4;

const struct Img space = Img(W * 4) * 4;

Keymap keymap = {
    {'\\', bslash},
    {'/', fslash},
    {'|', line},
    {'_', uscore},
    {' ', space},
    {'\0', space}
};

#pragma GCC diagnostic pop
#elif FIG_FONT_H != "4x4"
#warning "Including multiple fonts, ignoring font 4x4"
#endif