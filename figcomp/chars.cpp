#include "chars.hpp"

struct Img Px::operator|(const struct Px px) const {
    return (Img(len) | *this) | px;
}

struct Img &Img::pad(size_t n, bool left) {
    pad(n, W, left);
}