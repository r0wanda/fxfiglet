#ifndef UTILS_H
#define UTILS_H
#include <math.h>
#include <stdio.h>
#include <libimg.h>
#include <stdint.h>
#include <stdlib.h>
#include <stdarg.h>
#include <stdbool.h>
#define getDelim(i) i.pixels[0]
#define oobImg(i, px) (i.pixels + ((px - i.pixels) / i.stride) * i.stride + i.width == px)

inline uint8_t *pxAt(img_t img, uint16_t x, uint16_t y) {
    return &img.pixels[y * img.stride + x];
}

unsigned int parseUintD(img_t img, uint8_t *delimPtr, uint8_t **nextDelim) {
    uint8_t delim = getDelim(img);
    uint8_t *readPtr = delimPtr + img.stride;
    uint8_t i = 0;
    unsigned int n = 0;
    do {
        n += (*readPtr) << (2 * i);
        delimPtr++;
        readPtr++;
        i++;
    } while (!oobImg(img, delimPtr) && *delimPtr != delim);
    if (nextDelim) {
        if (oobImg(img, delimPtr)) *nextDelim = NULL;
        *nextDelim = delimPtr;
    }
    return n;
}
inline unsigned int parseUintAt(img_t img, uint16_t x, uint16_t y, uint8_t **nextDelim) {
    return parseUintD(img, pxAt(img, x, y), nextDelim);
}

uint8_t *findNextDelim(img_t img, uint8_t *delimPtr) {
    uint8_t delim = getDelim(img);
    for (;!oobImg(img, delimPtr) && *delimPtr != delim; delimPtr++) {}
    if (oobImg(img, delimPtr)) return NULL;
    return delimPtr;
}

inline bool parseBoolD(img_t img, uint8_t *d, uint8_t **nextDelim) {
    if (nextDelim) *nextDelim = findNextDelim(img, d);
    return *d == getDelim(img);
}
inline bool parseBoolAt(img_t img, uint16_t x, uint16_t y, uint8_t **nextDelim) {
    return parseBoolD(img, pxAt(img, x, y), nextDelim);
}

int parseIntD(img_t img, uint8_t *d, uint8_t **nextDelim) {
    bool sign = parseBoolD(img, d, NULL);
    int n = parseUintD(img, d, nextDelim);
    if (sign) return -n;
    else return n;
}
inline int parseIntAt(img_t img, uint16_t x, uint16_t y, uint8_t **nextDelim) {
    return parseIntD(img, pxAt(img, x, y), nextDelim);
}

// log fns
uint8_t _log_y = 1;
#define LL_HEIGHT dfont_default()->line_height
#define dlog(...) ((_log_y + LL_HEIGHT > DHEIGHT ? log_clear() : 0), dprint(1, _log_y, C_BLACK, __VA_ARGS__), dupdate(), _log_y += LL_HEIGHT)
#define derror(...) (log_clear(), dprint(1, 1, C_BLACK, __VA_ARGS__), dupdate(), getkey(), exit(1))
void log_clear() {
    dclear(C_WHITE);
    dupdate();
    _log_y = 0;
}

#endif