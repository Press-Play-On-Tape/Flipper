#include "src/utils/Arduboy2Ext.h"

// Thin wrappers that preserve the same call sites throughout this sketch.
// Each returns the x position after the last character printed.

uint8_t drawStr3x5(int8_t x, int8_t y, const char* s) {

    font3x5.setCursor(x, y);
    font3x5.print(s);
    return x + (uint8_t)(strlen(s) * 5);  // Font4x6 glyphs are 4px + 1px gap = 5px wide

}


uint8_t drawStrP3x5(int8_t x, int8_t y, const __FlashStringHelper* s) {

    font3x5.setCursor(x, y);
    font3x5.print(s);

    // measure length from PROGMEM string
    const char* p = (const char*)s;
    uint8_t len = 0;
    while (pgm_read_byte(p++)) len++;
    return x + (uint8_t)(len * 4);

}


uint8_t drawNum3x5(int8_t x, int8_t y, uint16_t n) {

    font3x5.setCursor(x, y);
    font3x5.print(n);

    // measure digit count
    uint8_t digits = 1;
    uint16_t tmp = n;
    while (tmp >= 10) { tmp /= 10; digits++; }
    return x + (uint8_t)(digits * 4);

}


inline bool getTile(const uint8_t* g, uint8_t r, uint8_t c, uint8_t sz) {
    
    return (g[r] >> (sz - 1 - c)) & 1;

}


inline void flipAt(uint8_t* g, uint8_t r, uint8_t c, uint8_t sz) {

    g[r] ^= (uint8_t)(1u << (sz - 1 - c));

}


void loadLevel(uint8_t n, bool resetFrames) {

    memcpy_P(&gs.lvl, &LEVELS[n], sizeof(Level));
    memcpy(gs.grid, gs.lvl.startGrid, Constants::MaxGrid);
    gs.px = gs.lvl.startPx;
    gs.py = gs.lvl.startPy;
    gs.moves = 0; 
    gs.won = 0; 
    gs.histHead = 0; 
    gs.histCount = 0;

    if (resetFrames) {
        arduboy.resetFrameCount();
    }

}


bool getGoalTile(uint8_t r, uint8_t c) {

    switch (gs.lvl.goalType) {
        case (uint8_t)Goal::AllWhite:       return false;
        case (uint8_t)Goal::AllBlack:       return true;
        case (uint8_t)Goal::Checkerboard:   return (r + c) % 2 == 0;
        case (uint8_t)Goal::Pattern:        return getTile(gs.lvl.targetGrid, r, c, gs.lvl.size);
        default:                            return false;
    }

}

uint8_t tileSize() { 
    
    return (gs.lvl.size <= 6) ? 10 : 8; 
    
}