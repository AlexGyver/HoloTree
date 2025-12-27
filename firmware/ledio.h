#pragma once
#include <GyverIO.h>

enum Colors : uint8_t {
    Black,    // 000
    Blue,     // 001
    Green,    // 010
    Cyan,     // 011
    Red,      // 100
    Magenta,  // 101
    Yellow,   // 110
    White,    // 111
};

Colors rainbow[] = {Red, Yellow, Green, Cyan, Blue, Magenta};

class LEDIO {
   public:
    LEDIO(uint8_t pr, uint8_t pg, uint8_t pb) : pr(pr, OUTPUT),
                                                pg(pg, OUTPUT),
                                                pb(pb, OUTPUT) {}

    void set(bool r, bool g, bool b) {
        pr.write(r);
        pg.write(g);
        pb.write(b);
    }

    void set(Colors col) {
        pr.write(col & 0b100);
        pg.write(col & 0b010);
        pb.write(col & 0b001);
    }

    gio::PinIO pr, pg, pb;
};