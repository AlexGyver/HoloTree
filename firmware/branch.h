#pragma once
#include "ledio.h"

class Branch {
   public:
    static const uint8_t grid = 100;

    Branch(LEDIO led,
           uint8_t len,
           uint8_t exp) : led(led),
                          len(len),
                          exp(exp),
                          slot((grid + len - 1) / len),
                          cols(new Colors[len]),
                          buf(new Colors[len]) {}

    void next() {
        if (!--count && i < len) {
            f ^= 1;
            if (f) {
                led.set(buf[i]);
            } else {
                led.set(Black);
                ++i;
            }
            count = f ? exp : slot - exp;
        }
    }

    void reset() {
        if (updateF) memcpy(buf, cols, len);
        updateF = false;
        count = slot / 2;
        i = 0;
        f = 0;
    }

    void update() {
        updateF = true;
    }

    uint8_t length() {
        return len;
    }

    void set(uint8_t i, Colors col) {
        cols[i] = col;
    }
    void fill(Colors col) {
        memset(cols, col, len);
    }

   private:
    LEDIO led;
    uint8_t len;
    uint8_t exp;
    uint8_t slot;
    Colors *cols, *buf;

    uint8_t count = 0;
    uint8_t i = 0;
    bool f = 0;
    volatile bool updateF;
};