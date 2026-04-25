
#include "src/utils/Arduboy2Ext.h"

uint8_t tileRotate[8];
uint8_t tileRotateDir[8];
uint8_t tileCounter[8];
uint8_t controlsDelay = 0;

void drawTitle() {

    for (uint8_t i = 0; i < 8; i++) {
    
        tileCounter[i]--;

        if (tileCounter[i] == 0) {

            tileCounter[i] = 30 + random(100);

            if (tileRotateDir[i] == 1) {

                uint8_t r = random(20);
           
                switch (r) {

                    case 0 ... 8:       break;
                    case 9 ... 10:      r = r + 6; break;
                    default:            r = r + 12; break;
                
                }

                tileRotate[i] = r;
                tileRotateDir[i] = 0;          //Moving from empty to solid

            }
            else {

                tileRotateDir[i] = 1;

            }

        }

    }

    for (uint8_t x = 0; x < 8; x++) {

        for (uint8_t y = 0; y < 4; y++) {

            if (y == 0 || y == 3 || x == 0 || x == 7) {

                Sprites::drawOverwrite(x * 16, y * 16, Images::Title_Tiles, 14);

            }
        
        }

    }

    uint8_t xPos = 0;
    uint8_t yPos = 0;
    
    for (uint8_t i = 0; i < 8; i++) {

        if (tileRotate[i] < 32) {

            xPos = (tileRotate[i] % 8) * 16;
            yPos = (tileRotate[i] / 8) * 16;

            if (yPos == 0 || yPos == (3 * 16) || xPos == 0 || xPos == (7 * 16)) {
                if (tileRotateDir[i] == 1) {

                    if (tileCounter[i]< 15) {
                        Sprites::drawOverwrite(xPos, yPos, Images::Title_Tiles, 15 - tileCounter[i]);
                    }
                    else {
                        Sprites::drawOverwrite(xPos, yPos, Images::Title_Tiles, 0); // Solid tile ..
                    }

                }
                else if (tileCounter[i] < 15) {

                    Sprites::drawOverwrite(xPos, yPos, Images::Title_Tiles, tileCounter[i]);

                }

            }

        }

    }

    Sprites::drawExternalMask(28, 19, Images::Title, Images::Title_Mask, 0, 0);

    if (controlsDelay < 128) {
        controlsDelay++;
    }
    else {
        Sprites::drawExternalMask(68, 50, Images::Title_Ctrls_2, Images::Title_Ctrls_2_Mask, arduboy.getFrameCountHalf(500), 0);
    }

}

void title_Init() {

    for (uint8_t x = 0; x < 8; x++) {

        tileRotate[x] = 255;
        tileCounter[x] = 1;
        tileRotateDir[x] = 1;

    }

    controlsDelay = 0;
    gs.screen = Screen::Title;

}

void handleTitle() {

    drawTitle();

    if (arduboy.justPressed(A_BUTTON)) {
        gs.level = eeprom_LoadProgress(); 
        loadLevel(gs.level, true); 
        gs.screen = Screen::Game;
    }

    if (arduboy.justPressed(B_BUTTON)) {
        gs.level = 0; loadLevel(0, true); 
        gs.screen = Screen::Game;
    }

    if (arduboy.justPressed(UP_BUTTON) || arduboy.justPressed(DOWN_BUTTON)) {
        
        gs.scoreCursor = eeprom_LoadProgress();
        
        if (gs.scoreCursor >= Constants::Scores_Rows) {
            gs.scoreScroll = gs.scoreCursor - Constants::Scores_Rows + 1;
        }
        else {
            gs.scoreScroll = 0;
        }

        gs.clearConfirm = 0;
        gs.screen = Screen::Scores;

    }

}