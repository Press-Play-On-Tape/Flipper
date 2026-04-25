#include "src/utils/Arduboy2Ext.h"

void drawScores() {

    uint8_t par = 0;
    uint8_t highest = eeprom_LoadProgress();

    arduboy.clear();

    Sprites::drawOverwrite(0, 0, Images::Title_Vert, 0);
    arduboy.drawFastHLine(24, 6, 128, WHITE);

    drawStrP3x5(24, -1, F("SCORES"));

    for (uint8_t row = 0; row < Constants::Scores_Rows; row++) {

        uint8_t lvlIdx = gs.scoreScroll + row;
        if (lvlIdx >= Constants::NumLevels) break;

        int16_t y = Constants::Scores_Y_Start - 1 + row * Constants::Scores_Row_Height;
        bool isCursor = (lvlIdx == gs.scoreCursor);
        uint8_t score  = eeprom_ReadScore(lvlIdx);
        bool played    = (score != Constants::ScoreUnplayed);
        bool unlocked  = (lvlIdx <= highest);

        // Cursor highlight bar

        if (isCursor) Sprites::drawOverwrite(24, y, Images::Arrow, 0);

        // Level number
        int16_t x = drawNum3x5(30, y, lvlIdx + 1);

        // Level name — read from PROGMEM
        char nameBuf[9];
        memcpy_P(nameBuf, &LEVELS[lvlIdx].name, 9);
        drawStr3x5(43, y, nameBuf);
        memcpy_P(&par, &LEVELS[lvlIdx].par, 1);

        if (score == 255) {

            if (lvlIdx ==  highest) {
                Sprites::drawSelfMasked(88, y, Images::Progress, 0);
            }
            else {
                Sprites::drawSelfMasked(88, y, Images::Lock, 0);
            }
        
            Sprites::drawOverwrite(96, y + 1, Images::Slash, 0);
            drawNum3x5(101, y, par);

        } 
        else {

            switch (score) {

                case 0:
                    drawNum3x5(82 + 8, y, score);
                    break;

                case 1 ... 99:
                    drawNum3x5(82 + 4, y, score);
                    break;

                default:
                    drawNum3x5(82, y, score);
                    break;

            }

            Sprites::drawOverwrite(96, y + 1, Images::Slash, 0);;
            drawNum3x5(101, y, par);

        }

    }


    // Bottom hint bar ..

    arduboy.drawFastHLine(24, 57, 128, WHITE);

    if (gs.clearConfirm) {

        drawStrP3x5(25, 58, F("Hold B to clear"));

        uint8_t barW = (uint8_t)((uint16_t)gs.bHoldFrames * 128 / 30);

        if (barW > 88) barW = 88;

        if (barW > 0) {

            arduboy.drawRect(80, 59, 48, 5, WHITE);
            arduboy.drawFastHLine(82, 61, barW/2, WHITE);

        }

    } 
    else {

        drawStrP3x5(25, 58, F("A=PLAY  B=CLEAR  LFT=BACK"));
        arduboy.drawPixel(30, 61, WHITE);
        arduboy.drawPixel(58, 61, WHITE);
        arduboy.drawPixel(98, 61, WHITE);

    }

}

void handleScores() {

    drawScores();

    uint8_t highest = eeprom_LoadProgress();

    if (arduboy.justPressed(UP_BUTTON)) {

        if (gs.scoreCursor > 0) {
            gs.scoreCursor--;
            if (gs.scoreCursor < gs.scoreScroll) gs.scoreScroll = gs.scoreCursor;
        }

        gs.clearConfirm = 0;

    }

    if (arduboy.justPressed(DOWN_BUTTON)) {

        if (gs.scoreCursor < Constants::NumLevels - 1) {
            
            gs.scoreCursor++;
            if (gs.scoreCursor >= gs.scoreScroll + Constants::Scores_Rows) {
                gs.scoreScroll = gs.scoreCursor - Constants::Scores_Rows + 1;
            }

        }

        gs.clearConfirm = 0;

    }


    // A = play selected level (only if unlocked and played before)

    if (arduboy.justPressed(A_BUTTON)) {

        gs.clearConfirm = 0;

        if (gs.scoreCursor <= highest) {

            uint8_t score = eeprom_ReadScore(gs.scoreCursor);

            if (score != Constants::ScoreUnplayed || gs.scoreCursor == 0 || gs.scoreCursor <= highest) {

                gs.level = gs.scoreCursor;
                loadLevel(gs.level, true);
                gs.screen = Screen::Game;
                arduboy.resetFrameCount();

            }

        }

    }


    // B = clear all scores (hold for ~1 second to confirm) ..

    if (arduboy.pressed(B_BUTTON)) {

        gs.clearConfirm = 1;
        gs.bHoldFrames++;

        if (gs.bHoldFrames >= 30) {

            gs.bHoldFrames = 0;
            gs.clearConfirm = 0;
            eeprom_ClearAllScores();
            gs.scoreCursor = 0;
            gs.scoreScroll = 0;

        }

    } 
    else {

        gs.bHoldFrames = 0;
        if (arduboy.justReleased(B_BUTTON)) gs.clearConfirm = 0;

    }


    // Left = back to title ..

    if (arduboy.justPressed(LEFT_BUTTON)) {
        gs.clearConfirm = 0;
        gs.screen = Screen::Title;
    }


}