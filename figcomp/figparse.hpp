#pragma once
#include <map>
#include <string>
#include <limits>
#include <sstream>
#include <fstream>
#include <iostream>
#include "chars.hpp"

#ifndef FIG_FONT_H
#warning "Include font header before figparse.hpp. Using default font 4x4"
#include "fonts/4x4.hpp"
#endif

#define FIGLET_ENDMARK '@'

const auto ign = std::numeric_limits<std::streamsize>::max();
struct Figlet {
    char hardblank;
    unsigned short height;
    unsigned short baseline;
    unsigned short width;
    int oldLayout;
    size_t _comment;
    bool rtl = false;
    unsigned short fullLayout;
    std::string comment;
    std::map<uint8_t, std::string> chmap;
    void header(const std::string line) {
        std::istringstream f(line);
        f >> hardblank >> height >> baseline >> width >>
             oldLayout >> _comment >> rtl >> fullLayout;
    }
};

const struct Figlet parseFiglet(std::string path) {
    struct Figlet fig;
    std::ifstream f(path);

    // ---header---
    // skip flf2a
    f.seekg(5);
    // extract header
    std::string header;
    getline(f, header);
    fig.header(header);
    // read comment
    for (size_t i = 0;;) {
        std::string line;
        getline(f, line);
        fig.comment += line;
        if (++i == fig._comment) break;
        else fig.comment += "\n";
    }
    f >> std::ws;
    
    std::string current;
    char ch;
    uint8_t i = 32;
    while (f.get(ch)) {
        if (ch == FIGLET_ENDMARK) {
            if (f.peek() == FIGLET_ENDMARK) {
                fig.chmap.insert({i, current});
                if (++i == 127) break;
                f.seekg(2, std::fstream::cur);
                continue;
            } else continue;
        }
        current += ch;
    }

    f.close();
    return fig;
}

const struct Px &HARDBLANK = DG;

const struct Img genHeader(const struct Figlet &fig) {
    const struct Img corner = (B + HARDBLANK) | (W * 2);
    DataImg head;
    head << PX_WIDTH << PX_HEIGHT
         << fig.height << fig.baseline << fig.width
         << fig.oldLayout << fig.rtl << fig.fullLayout;
    const struct Img fin = corner + head;
    return fin;
}
const struct Img genFont(const struct Figlet &fig) {
    const struct Img head = genHeader(fig);
    return head;
}
