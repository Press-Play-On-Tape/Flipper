
#include "src/utils/Arduboy2Ext.h"
#include "src/utils/Constants.h"
#include "src/images/Splash.h"
#include "src/images/Images.h"
#include "src/Levels.h"
#include "src/fonts/Font3x5.h"

Arduboy2Ext arduboy;
Font3x5 font3x5;
GameState  gs;


void setup() {

	arduboy.boot();
	arduboy.systemButtons();
    arduboy.setFrameRate(50);
    arduboy.initRandomSeed();
	arduboy.clear();
	gs.screen = Screen::Splash_Init;
	gs.level  = 0;

	eepromInit();

}


void loop() {

	if (!arduboy.nextFrame()) return;
	arduboy.pollButtons();


	switch (gs.screen) {

		case Screen::Splash_Init:
			splashScreen_Init();
			break;

		case Screen::Splash:
			splashScreen();
			break;

		case Screen::Title_Init:
			title_Init();
			break;

		case Screen::Title:
			handleTitle();
			break;

		case Screen::Scores:
			handleScores();
			break;

		case Screen::Game:
			handleInput();
			drawGame(true);
			break;

		case Screen::Win:
			handleWin();
			break;

		case Screen::Clear:
			handleEOG();
			break;

		}

        arduboy.display(true);
}
