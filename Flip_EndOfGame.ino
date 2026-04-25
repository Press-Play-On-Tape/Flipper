#include "src/utils/Arduboy2Ext.h"


void drawEOG() {

	drawGame(true);
	
	Sprites::drawErase(0, 0, Images::Check, 0);
	Sprites::drawErase(32, 0, Images::Check, 0);
	Sprites::drawErase(64, 0, Images::Check, 0);
	Sprites::drawErase(96, 0, Images::Check, 0);

	Sprites::drawExternalMask(22, 7, Images::GameComplete, Images::LevelComplete_Mask, 0, 0);

	if (arduboy.getFrameCountHalf(64)) {
		Sprites::drawOverwrite(50, 48, Images::GameComplete_Options, 0);
	}

}

void handleEOG() {

    drawEOG();

    if (arduboy.justPressed(A_BUTTON)) {
        gs.level = 0; EEPROM.write(Constants::Eeprom_Addr, 0); gs.screen = Screen::Title;
    }

}