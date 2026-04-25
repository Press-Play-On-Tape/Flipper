#include "src/utils/Arduboy2Ext.h"

void drawWin() {

    drawGame(false);

    uint16_t par = gs.lvl.par;
    int16_t x;

	Sprites::drawErase(0, 0, Images::Check, 0);
	Sprites::drawErase(32, 0, Images::Check, 0);
	Sprites::drawErase(64, 0, Images::Check, 0);
	Sprites::drawErase(96, 0, Images::Check, 0);

	Sprites::drawExternalMask(22, 7, Images::LevelComplete, Images::LevelComplete_Mask, 0, 0);
	Sprites::drawOverwrite(44, 48, Images::LevelComplete_Options, arduboy.getFrameCountHalf(128));

    drawNum3x5(70, 21, gs.moves);
    drawNum3x5(70, 28, par);

    if (gs.moves <= par) {
        drawStrP3x5(40, 38, F("*** Perfect! ***"));
    }
    else if (gs.moves <= par + par/2) {
        drawStrP3x5(40, 38, F("** Great Job! **"));
    }
    else {
        drawStrP3x5(40, 38, F("** Try Again! **"));
    }

}

void handleWin() {

    drawWin();

    if (arduboy.justPressed(A_BUTTON)) {

        saveProgress();

        if (gs.level >= Constants::NumLevels) {
            gs.screen = Screen::Clear;
        }
        else { 
            loadLevel(gs.level, true); 
            gs.screen = Screen::Game; 
        }

    }

    if (arduboy.justPressed(B_BUTTON)) {
        gs.level--;
        loadLevel(gs.level, true); 
        gs.screen = Screen::Game;
    }

    if (arduboy.justPressed(LEFT_BUTTON)) {
        gs.screen = Screen::Title;
    }
      
}