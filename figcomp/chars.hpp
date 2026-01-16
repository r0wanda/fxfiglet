#pragma once
#include <map>
#include <cmath>
#include <array>
#include <cmath>
#include <string>
#include <vector>
#include <fstream>
#include <cstring>
#include <cstdint>
#include <cstdlib>
#include <iostream>
#include <stdexcept>
#include <type_traits>
#include "TinyPng/TinyPngOut.hpp"
#define BADALLOC_(x) if (x == nullptr) throw std::bad_alloc();
#define PIXELSZ 3

/**
 * Use null character for default
 */
typedef const std::map<char, const struct Img> Keymap;

struct Img;

struct Px {
    size_t len;
    uint8_t *raw;
    Px(): len(0), raw(nullptr) {}
    Px(const struct Px &px): len(px.len) {
        raw = (uint8_t*)malloc(len);
        BADALLOC_(raw);
        px.copy(&raw);
    }
    Px(const uint8_t *px, const size_t l): len(l) {
        raw = (uint8_t*)malloc(len);
        BADALLOC_(raw);
        memcpy(raw, px, l);
    }
    ~Px() {
        free(raw);
    }
    void copy(uint8_t **arr, const size_t idx = 0) const {
        memcpy((*arr) + idx, raw, len);
    }
    operator const uint8_t*() const {
        return raw;
    }
    operator const std::string() const {
        std::string str = "[ ";
        for (size_t i = 0; i < len; i++) str += std::to_string(static_cast<int>(raw[i])) + ", ";
        str += "]";
        return str;
    }
    struct Px &operator=(const struct Px &px) {
        if (this == &px) return *this;
        free(raw);
        raw = (uint8_t*)malloc(px.len);
        BADALLOC_(raw);
        px.copy(&raw);
        return *this;
    }
    struct Px operator*(const size_t s) const {
        const size_t rs = s * len; // real size
        uint8_t *data = (uint8_t*)malloc(rs);
        BADALLOC_(data);
        for (size_t i = 0; i < rs; i++) {
            data[i] = raw[i % len];
        }
        const struct Px fin(data, rs);
        free(data);
        return fin;
    }
    struct Px &operator+=(const struct Px &px) {
        const size_t rs = len + px.len;
        uint8_t *data = (uint8_t*)malloc(rs);
        BADALLOC_(data);
        copy(&data);
        px.copy(&data, len);
        free(raw);
        raw = data;
        len = rs;
        return *this;
    }
    struct Px operator+(const struct Px px) const {
        const size_t rs = len + px.len;
        uint8_t *data = (uint8_t*)malloc(rs);
        BADALLOC_(data);
        copy(&data);
        px.copy(&data, len);
        const struct Px fin(data, rs);
        free(data);
        return fin;
    }
    struct Img operator|(const struct Px px) const;
    friend std::ostream& operator<<(std::ostream &os, const struct Px &px) {
        os << static_cast<std::string>(px);
        return os;
    }
    const struct Px concat(std::vector<struct Px> pxs) const {
        pxs.insert(pxs.begin(), *this);
        size_t sz = 0;
        for (const struct Px &px : pxs) {
            sz += px.len;
        }
        uint8_t *data = (uint8_t*)malloc(sz);
        BADALLOC_(data);
        size_t i = 0;
        for (const struct Px &px : pxs) {
            px.copy(&data, i);
            i += px.len;
        }
        const struct Px fin(data, sz);
        free(data);
        return fin;
    }
    static const struct Px _concat(std::vector<struct Px> &pxs) {
        const struct Px first(pxs[0]);
        pxs.erase(pxs.begin());
        return first.concat(pxs);
    }
};

struct Img {
    uint8_t *raw;
    size_t w;
    size_t h;
    Img(const struct Img &img): w(img.w), h(img.h) {
        raw = (uint8_t*)malloc(img.size());
        BADALLOC_(raw);
        img.copy(&raw);
    }
	Img(const size_t _w): raw(nullptr), w(_w), h(0) {}
    Img(const struct Px px, const size_t _h = 1): raw(nullptr), w(px.len / _h), h(_h) {
        raw = (uint8_t*)malloc(size());
        BADALLOC_(raw);
        px.copy(&raw);
    }
    Img(const uint8_t *data, const size_t w, const size_t h): raw(nullptr), w(w), h(h) {
        raw = (uint8_t*)malloc(w * h);
        BADALLOC_(raw);
        memcpy(raw, data, w * h);
    }
    Img(const uint8_t val, const size_t w, const size_t h): raw(nullptr), w(w), h(h) {
        raw = (uint8_t*)malloc(w * h);
        BADALLOC_(raw);
        memset(raw, val, w * h);
    }
    ~Img() {
        free(raw);
    }
	size_t size() const {
		return w * h;
	}
    void copy(uint8_t **arr, const size_t idx = 0) const {
        memcpy((*arr) + idx, raw, size());
    }
    struct Img& operator|=(const struct Img &img) {
        return (*this) | img;
    }
    struct Img& operator|=(const struct Px &px) {
        return (*this) | px;
    }
    struct Img& operator*=(const size_t s) {
        return (*this) * s;
    }
    struct Img& operator*(const size_t s) {
        if (s == 1) return *this;
        if (s < 1) throw std::range_error("Cannot duplicate Img zero or less times");
        const struct Img snapshot(*this);
        for (size_t i = 0; i < (s - 1); i++) (*this) |= snapshot;
        return *this;
    }
    struct Img& operator|(const struct Px px) {
        if (px.len != w) throw std::range_error("New row of pixels is too long");
		const size_t sz = w * (h + 1);
		uint8_t *data = (uint8_t*)realloc(raw, sz);
        BADALLOC_(data);
        raw = data;
		px.copy(&raw, size());
        h++;
		return *this;
    }
    const struct Img operator|(const struct Px px) const {
        return Img(*this) | px;
    }
    const struct Img operator|(const struct Img img) const {
        return Img(*this) | img;
    }
    struct Img& operator|(const struct Img img) {
        if (img.w != w) throw std::range_error("New row(s) of pixels is too long");
		const size_t sz = size() + img.size();
		uint8_t *data = (uint8_t*)realloc(raw, sz);
        BADALLOC_(data);
        raw = data;
		img.copy(&raw, size());
        h += img.h;
		return *this;
    }
    const struct Img operator+(const struct Img img) const {
        if (img.h != h) throw std::range_error("Image heights must be the same to add");
        const size_t rs = size() + img.size();
        uint8_t *data = (uint8_t*)malloc(rs);
        BADALLOC_(data);
        size_t pos = 0;
        for (size_t i = 0; i < h; i++) {
            memcpy(data + pos, raw + (i * w), w);
            pos += w;
            memcpy(data + pos, img.raw + (i * img.w), img.w);
            pos += img.w;
        }
        const struct Img fin(data, w + img.w, h);
        free(data);
        return fin;
    }
    struct Img &operator+=(const struct Img img) {
        if (img.h != h) throw std::range_error("Image heights must be the same to add");
        const size_t rs = size() + img.size();
        uint8_t *data = (uint8_t*)malloc(rs);
        BADALLOC_(data);
        size_t pos = 0;
        for (size_t i = 0; i < h; i++) {
            memcpy(data + pos, raw + (i * w), w);
            pos += w;
            memcpy(data + pos, img.raw + (i * img.w), img.w);
            pos += img.w;
        }
        raw = data;
        w += img.w;
        return *this;
    }
    operator const std::string() const {
        std::string str = "[\n";
        for (size_t i = 0; i < size(); i++) str += std::to_string(static_cast<int>(raw[i])) + (((i % w) + 1 == w) ? ",\n" : ", ");
        str += "]";
        return str;
    }
    friend std::ostream& operator<<(std::ostream &os, const struct Img &img) {
        os << static_cast<std::string>(img);
        return os;
    }
    TinyPngOut write(const std::string fname) const {
        std::ofstream out(fname, std::ios::binary);
        uint32_t rw = w / PIXELSZ; // real width
		TinyPngOut png(rw, static_cast<uint32_t>(h), out);
		png.write(raw, static_cast<size_t>(rw * h));
        out.close();
		return png;
    }
    struct Img &concat(std::vector<struct Img> &imgs) {
        imgs.insert(imgs.begin(), *this);
        size_t sz = 0;
        size_t nW = 0;
        for (const struct Img &img : imgs) {
            if (img.h != h) throw std::range_error("All concatenated images have to have the same height");
            sz += img.size();
            nW += img.w;
        }
        uint8_t *data = (uint8_t*)malloc(sz);
        BADALLOC_(data);
        size_t idx = 0;
        for (size_t i = 0; i < h; i++) {
            for (const struct Img &img : imgs) {
                memcpy(data + idx, img.raw + img.w, img.w);
                idx += img.w;
            }
        }
        free(raw);
        raw = data;
        w = nW;
        return *this;
    }
    struct Img &pad(size_t n, bool left = false);
    struct Img &pad(size_t n, const struct Px px, bool left = false) {
        struct Img img(n * px.len);
        for (size_t i = 0; i < h; i++) img |= px * n;
    }
    struct Img &padVert(size_t n, const struct Px px, bool top = false) {}
};

const uint8_t _W[PIXELSZ] = {
    0xFF, 0xFF, 0xFF
};
const struct Px W(_W, PIXELSZ);
const uint8_t _B[PIXELSZ] = {
    0x00, 0x00, 0x00
};
const struct Px B(_B, PIXELSZ);
const uint8_t _LG[PIXELSZ] = {
    0x55, 0x55, 0x55
};
const struct Px LG(_LG, PIXELSZ);
const uint8_t _DG[PIXELSZ] = {
    0xAA, 0xAA, 0xAA
};
const struct Px DG(_DG, PIXELSZ);
const std::array<const struct Px, 4> _base4{W, DG, LG, B};

template <typename N>
const struct Px encodeB4(N n) {
    std::vector<struct Px> pxs;
    if (n >= 0 && n < 4) return _base4[n];
    if constexpr (std::is_signed_v<N>) pxs.push_back(_base4[n < 0 ? 1 : 0]);
    unsigned long a = labs(n);
    for (int i = 30; a && i; --i, a /= 4) pxs.push_back(_base4[a % 4]);
    return Px::_concat(pxs);
}
template <>
inline const struct Px encodeB4<bool>(bool n) {
    return n ? B : W;
}

class DataImg {
public:
    DataImg(const struct Px _delim = B, const struct Px _blank = W): delim(_delim), blank(_blank) {}
    template <typename N>
    void add(N n) {
        const struct Px data = encodeB4(n);
        delimRow += delim + blank * ((data.len - delim.len) / blank.len);
        dataRow += data;
    }
    template <typename N>
    struct DataImg &operator<<(N n) {
        add(n);
        return *this;
    }
    operator const struct Img() const {
        return delimRow | dataRow;
    }
    struct Px delimRow;
    struct Px dataRow;
private:
    const struct Px delim;
    const struct Px blank;
};
