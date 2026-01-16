#ifndef FIG_H
#define FIG_H
#include <libimg.h>
#include <stdint.h>
#include "utils.h"
#define THROWNUL(v) (v == NULL) ? (derror("error:null ptr!"), 0) : 1

struct Figlet {
    uint8_t hardblank;
    uint8_t delim;
    uint8_t pxW;
    uint8_t pxH;
    unsigned short height;
    unsigned short baseline;
    unsigned short width;
    int16_t oldLayout;
    bool rtl;
    uint16_t fullLayout;
};
void parseHeader(img_t img, struct Figlet *fig) {
    uint8_t *next = &getDelim(img);

    fig->pxW = parseUintAt(img, 2, 0, &next);
    THROWNUL(next);

    fig->pxH = parseUintD(img, next, &next);
    THROWNUL(next);

    fig->height = parseUintD(img, next, &next);
    THROWNUL(next);

    fig->baseline = parseUintD(img, next, &next);
    THROWNUL(next);

    fig->width = parseUintD(img, next, &next);
    THROWNUL(next);

    fig->oldLayout = parseIntD(img, next, &next);
    THROWNUL(next);

    fig->rtl = parseIntD(img, next, &next);
    THROWNUL(next);

    fig->fullLayout = parseUintD(img, next, NULL);
    dlog("%u,%u,%u,%u,%u,%d,%d,%d", fig->pxW, fig->pxH, fig->height, fig->baseline, fig->width, fig->oldLayout, fig->rtl, fig->fullLayout);
}
struct Figlet parseFont(img_t img) {
    struct Figlet fig;
    parseHeader(img, &fig);
    return fig;
}

#endif