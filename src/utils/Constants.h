#pragma once


// - Debug ------------------------------

#define _DEBUG

// ---------------------------------------


#define ROW7(a,b,c,d,e,f,g) \
  (((a)<<6)|((b)<<5)|((c)<<4)|((d)<<3)|((e)<<2)|((f)<<1)|(g))
#define ROW6(a,b,c,d,e,f) \
  (((a)<<5)|((b)<<4)|((c)<<3)|((d)<<2)|((e)<<1)|(f))

#define S6(c) ((uint8_t)(1u<<(5u-(c))))
#define S7(c) ((uint8_t)(1u<<(6u-(c))))


namespace Constants {

    constexpr uint8_t  MaxGrid = 7;
    constexpr uint8_t  MaxHistory = 64;
    constexpr uint8_t  MaxLevels = 30;
    constexpr uint8_t  NumLevels = 30;
    constexpr uint8_t  ScoreUnplayed = 255;

    constexpr uint8_t  Eeprom_Addr = 0x20;
    constexpr uint8_t  Eeprom_Magic = 0xC0;
    constexpr uint8_t  Eeprom_ScoresBase = 0x22;

    constexpr uint8_t  GridX = 2;
    constexpr uint8_t  GridY = 4;
    constexpr uint8_t  SidebarX = 72;
    constexpr uint8_t  SidebarW = 56;

    constexpr uint8_t  Scores_Rows = 6;
    constexpr uint8_t  Scores_Row_Height = 8;
    constexpr uint8_t  Scores_Y_Start = 9;

}

enum class Goal : uint8_t {
    AllWhite,
    AllBlack,
    Checkerboard,
    Pattern
};

enum class Screen : uint8_t {
    Splash_Init, // 0
    Splash,
    Title_Init,
    Title,
    Scores,
    Game,
    Win,
    Clear
};


struct HistoryEntry {
    uint8_t grid[Constants::MaxGrid];
    uint8_t px, py;
};


struct Level {
    uint8_t size;
    uint8_t goalType;
    uint8_t par;           // optimal move count (IDA* verified)
    uint8_t startPx;       // player starting column
    uint8_t startPy;       // player starting row
    char    name[9];
    char    goalName[9];
    uint8_t startGrid[Constants::MaxGrid];
    uint8_t targetGrid[Constants::MaxGrid];
    uint8_t sticky[Constants::MaxGrid];
    uint8_t chain[Constants::MaxGrid];
};


struct GameState {

	Screen  screen;
	HistoryEntry history[Constants::MaxHistory];
	Level    lvl;

	uint8_t  level;
	uint8_t  grid[Constants::MaxGrid];
	uint8_t  px, py;
	uint16_t moves;
	uint8_t  won;
	uint8_t  histHead;
	uint8_t  histCount;

	// scoreboard
	uint8_t  scoreScroll;    // top visible row in scoreboard
	uint8_t  scoreCursor;    // highlighted row
	uint8_t  clearConfirm;   // 1 = showing "hold B to confirm clear"

	// in-game B hold (reset)
	uint8_t  bHoldFrames;    // frames B has been held on scores screen
	uint8_t  bGameHoldFrames; // frames B held during gameplay

};