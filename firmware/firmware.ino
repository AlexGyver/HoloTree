#include <Arduino.h>
#include <GyverTimers.h>

#include "branch.h"
#include "ema.h"
#include "ledio.h"

Branch tree[] = {
    // Branch(LEDIO(R, G, B), кол-во, активных_узлов)
    Branch(LEDIO(5, 4, 3), 12, 1),  // низ
    Branch(LEDIO(8, 7, 6), 10, 1),
    Branch(LEDIO(11, 10, 9), 8, 1),
    Branch(LEDIO(14, 13, 12), 6, 2),
    Branch(LEDIO(17, 16, 15), 4, 4),  // верх
};

const uint8_t tree_l = sizeof(tree) / sizeof(tree[0]);

void isr() {
    static IntEMA<int32_t> prd;
    static uint32_t prev;
    uint32_t us = micros() - prev;
    prd.filter(us, 2);
    prev += us;

    Timer1.setPeriod(prd.get() / Branch::grid);
    bitSet(TIFR1, OCF1A);  // clear flag
    TCNT1 = 0;             // clear count
    for (Branch& b : tree) b.reset();
}

ISR(TIMER1_A) {
    for (Branch& b : tree) b.next();
}

void setup() {
    attachInterrupt(0, isr, FALLING);
    Timer1.enableISR(CHANNEL_A);
}

// ==================== EFFECTS ====================
void rainbow_layers() {
    static int idx;
    int i = 0;
    noInterrupts();
    for (Branch& b : tree) {
        b.fill(rainbow[(idx + i++) % 6]);
        b.update();
    }
    interrupts();
    ++idx;
    delay(2 * 300);
}
void random_all() {
    Colors col = rainbow[random(6)];
    noInterrupts();
    for (Branch& b : tree) {
        for (uint8_t i = 0; i < b.length(); i++) {
            b.set(i, col);
        }
        b.update();
    }
    interrupts();
    delay(2 * 700);
}
void levels_red_green() {
    static bool f;
    bool ff = f;
    noInterrupts();
    for (Branch& b : tree) {
        b.fill((ff ^= 1) ? Red : Green);
        b.update();
    }
    interrupts();
    f ^= 1;
    delay(2 * 500);
}
void levels_rg_by_1() {
    bool f = 0;
    noInterrupts();
    for (Branch& b : tree) {
        b.fill(Black);
        b.update();
    }
    interrupts();

    for (Branch& b : tree) {
        for (uint8_t i = 0; i < b.length(); i++) {
            b.set(i, f ? Red : Green);
            b.update();
            delay(2 * 100);
        }
        f ^= 1;
    }
    delay(2 * 800);
}
void levels() {
    Colors col = rainbow[random(6)];
    for (Branch& b : tree) {
        b.fill(col);
        b.update();
        delay(2 * 500);

        b.fill(Black);
        b.update();
    }
}
void levels_rnd() {
    for (Branch& b : tree) {
        b.fill(rainbow[random(6)]);
        b.update();
        delay(2 * 500);

        b.fill(Black);
        b.update();
    }
}
void sparks_green() {
    noInterrupts();
    for (Branch& b : tree) {
        b.fill(Red);
        b.update();
    }
    interrupts();
    Branch& br = tree[random(tree_l)];
    uint8_t led = random(br.length());

    br.set(led, Yellow);
    br.update();
    delay(2 * 50);
    br.set(led, Red);
    br.update();
}
void sparks_only() {
    noInterrupts();
    for (Branch& b : tree) {
        for (uint8_t i = 0; i < b.length(); i++) {
            b.set(i, random(2) ? Yellow : Black);
        }
        b.update();
    }
    interrupts();
    delay(2 * 500);
}
void layers_fill() {
    Colors col = rainbow[random(6)];
    for (Branch& b : tree) {
        b.fill(col);
        b.update();
        delay(2 * 100);
    }
    delay(2 * 500);

    noInterrupts();
    for (Branch& b : tree) {
        b.fill(Black);
        b.update();
    }
    interrupts();
    delay(2 * 500);
}
// ==================== /EFFECTS ====================

#define EFF_TIME 20000  // мс между эффектами

void (*effects[])() = {
    rainbow_layers,
    random_all,
    levels_red_green,
    levels_rg_by_1,
    levels,
    levels_rnd,
    sparks_green,
    sparks_only,
    layers_fill,
};
const uint8_t effects_l = sizeof(effects) / sizeof(effects[0]);

// ==================== LOOP ====================
void loop() {
    // переключение эффектов
    auto eff = effects[random(effects_l)];
    uint32_t ms = millis();
    while (millis() - ms < EFF_TIME) eff();
}