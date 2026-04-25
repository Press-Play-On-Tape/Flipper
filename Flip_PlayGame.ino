#include "src/utils/Arduboy2Ext.h"

void drawGrid() {

	uint8_t sz = gs.lvl.size, tsize = tileSize();

	for (uint8_t r = 0; r < sz; r++) {

		for (uint8_t c = 0; c < sz; c++) {

			int16_t tx = Constants::GridX + c * tsize;
			int16_t ty = Constants::GridY + r * tsize;
			bool isBlack = getTile(gs.grid, r, c, sz);
			bool sticky = getTile(gs.lvl.sticky, r, c, sz);
			bool chain = getTile(gs.lvl.chain, r, c, sz);
			uint8_t mc = isBlack ? WHITE : BLACK;

			if (isBlack) {
				arduboy.fillRect(tx, ty, tsize - 1, tsize - 1, BLACK);
				arduboy.drawRect(tx, ty, tsize - 1, tsize - 1, WHITE);
			} 
			else {
				arduboy.fillRect(tx, ty, tsize - 1, tsize - 1, WHITE);
			}

			if (sticky) {
				uint8_t cx = tx + (tsize - 1) / 2, cy = ty + (tsize - 1) / 2;
				arduboy.drawLine(cx - 2, cy - 2, cx + 2, cy + 2, mc);
				arduboy.drawLine(cx + 2, cy - 2, cx - 2, cy + 2, mc);
			}

			if (chain) {
				arduboy.drawPixel(tx + 1, ty + 1, mc);
				arduboy.drawPixel(tx + tsize - 3, ty + 1, mc);
				arduboy.drawPixel(tx + 1, ty + tsize - 3, mc);
				arduboy.drawPixel(tx + tsize - 3, ty + tsize - 3, mc);
			}

		}

	}

}

void drawPlayer() {

	uint8_t sz = gs.lvl.size, tsize = tileSize();
	int16_t cx = Constants::GridX + gs.px * tsize + (tsize - 1) / 2;
	int16_t cy = Constants::GridY + gs.py * tsize + (tsize - 1) / 2;
	bool onBlack = getTile(gs.grid, gs.py, gs.px, sz);
	uint8_t col = onBlack ? WHITE : BLACK;
	uint8_t rad = ((arduboy.frameCount / 8) % 2) ? 2 : 3;

	arduboy.drawCircle(cx, cy, rad, col);
	arduboy.drawPixel(cx, cy, col);

}

void drawPreview() {

	uint8_t sz = gs.lvl.size;
	uint8_t ps = (sz <= 6) ? 5 : 4;
	int16_t px = Constants::SidebarX + (Constants::SidebarW - sz * ps) / 2;
	int16_t py = 63 - sz * ps;

	arduboy.drawRect(px - 2, py - 2, sz * ps + 3, sz * ps + 3, WHITE);

	for (uint8_t r = 0; r < sz; r++) {

		for (uint8_t c = 0; c < sz; c++) {

			if (!getGoalTile(r, c)) {
				arduboy.fillRect(px + c * ps, py + r * ps, ps - 1, ps - 1, WHITE);
			}

		}

	}

}

void drawSidebar() {

	arduboy.drawLine(Constants::SidebarX - 2, 0, Constants::SidebarX - 2, 63, WHITE);
	Sprites::drawOverwrite(Constants::SidebarX, 0, Images::Title_Small, 0);

	if (gs.moves == 0) {

		if (arduboy.getFrameCountHalf(400)) {

			int16_t x = drawStrP3x5(Constants::SidebarX + 2, 15, F("Level"));
			x = drawNum3x5(x + 2, 15, gs.level + 1);
			x = drawStr3x5(x + 2, 15, "of");
			drawNum3x5(x + 1, 15, Constants::NumLevels);

			// Level name
			x = drawStrP3x5(Constants::SidebarX + 2, 22, F("Name")) + 6;
			drawStr3x5(x, 22, gs.lvl.name);

		}
		else {

			drawStrP3x5(Constants::SidebarX + 2, 15, F("A  Undo move"));
			drawStrP3x5(Constants::SidebarX + 2, 22, F("B  Hold to reset"));
			arduboy.drawPixel(Constants::SidebarX + 7, 18, WHITE);
			arduboy.drawPixel(Constants::SidebarX + 7, 25, WHITE);

		}

	}
	else {

		// Moves
		uint16_t x = drawStrP3x5(Constants::SidebarX + 2, 15, F("Moves"));
		x = drawNum3x5(x + 2, 15, gs.moves);
		x = drawStrP3x5(Constants::SidebarX + 2, 22, F("Par"));
		drawNum3x5(x + 10, 22, gs.lvl.par);

	}


	// Progress bar under the hint, grows as B is held (fills left to right)

	if (gs.bGameHoldFrames > 0) {

		Sprites::drawOverwrite(Constants::SidebarX + 10, 31, Images::Time, gs.bGameHoldFrames / 2);

	}
	else {

		drawPreview();

	}
	
}

void drawGame(bool drawPlayerCircle) {

	arduboy.clear();
	drawGrid();
	drawSidebar();

	if (drawPlayerCircle) drawPlayer();

}


bool checkWin() {

    uint8_t sz = gs.lvl.size;

    for (uint8_t r = 0; r < sz; r++) {

      for (uint8_t c = 0; c < sz; c++) {

          if ((bool)getTile(gs.grid, r, c, sz) != getGoalTile(r, c)) {
            return false;
          }

      }

    }

    return true;

}

void doFlip(uint8_t r, uint8_t c) {

	uint8_t sz = gs.lvl.size;

	if (getTile(gs.lvl.sticky, r, c, sz)) return;

	flipAt(gs.grid, r, c, sz);

	if (getTile(gs.lvl.chain, r, c, sz)) {
		if (r > 0    && !getTile(gs.lvl.sticky, r-1, c,   sz)) flipAt(gs.grid, r-1, c,   sz);
		if (r < sz-1 && !getTile(gs.lvl.sticky, r+1, c,   sz)) flipAt(gs.grid, r+1, c,   sz);
		if (c > 0    && !getTile(gs.lvl.sticky, r,   c-1, sz)) flipAt(gs.grid, r,   c-1, sz);
		if (c < sz-1 && !getTile(gs.lvl.sticky, r,   c+1, sz)) flipAt(gs.grid, r,   c+1, sz);
  	}

}

void movePlayer(int8_t dx, int8_t dy) {

	if (gs.won) return;

	int8_t nx = (int8_t)gs.px + dx;
	int8_t ny = (int8_t)gs.py + dy;

	if (nx < 0 || nx >= gs.lvl.size || ny < 0 || ny >= gs.lvl.size) return;

	uint8_t slot = (gs.histHead + gs.histCount) % Constants::MaxHistory;
	memcpy(gs.history[slot].grid, gs.grid, Constants::MaxGrid);
	gs.history[slot].px = gs.px;
	gs.history[slot].py = gs.py;

	if (gs.histCount < Constants::MaxHistory) {
		gs.histCount++;
	}
	else {
		gs.histHead = (gs.histHead + 1) % Constants::MaxHistory;
	}

	gs.px = (uint8_t)nx; gs.py = (uint8_t)ny;
	doFlip(gs.py, gs.px);
	gs.moves++;

	if (checkWin()) { 

		gs.level++; 
		gs.screen = Screen::Win;

		saveProgress();
		eeprom_SaveScore(gs.level - 1, gs.moves);

	}

}

void undoMove() {

	if (!gs.histCount || gs.won) return;

	gs.histCount--;
	uint8_t slot = (gs.histHead + gs.histCount) % Constants::MaxHistory;
	memcpy(gs.grid, gs.history[slot].grid, Constants::MaxGrid);
	gs.px = gs.history[slot].px;
	gs.py = gs.history[slot].py;

	if (gs.moves) gs.moves--;

}


void handleInput() {

	if (gs.won) return;

	if (arduboy.justPressed(UP_BUTTON))    movePlayer( 0,-1);
	if (arduboy.justPressed(DOWN_BUTTON))  movePlayer( 0, 1);
	if (arduboy.justPressed(LEFT_BUTTON))  movePlayer(-1, 0);
	if (arduboy.justPressed(RIGHT_BUTTON)) movePlayer( 1, 0);
	if (arduboy.justPressed(A_BUTTON))     undoMove();


	// B held for ~0.75s (22 frames at 30fps) resets the level

	if (arduboy.getFrameCount() > 24 && arduboy.pressed(B_BUTTON)) {

		gs.bGameHoldFrames++;
		if (gs.bGameHoldFrames >= 26) {
			gs.bGameHoldFrames = 26;
			loadLevel(gs.level, false);
		}

	} 
	else {
		gs.bGameHoldFrames = 0;
	}

}