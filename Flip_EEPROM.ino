#include "src/utils/Arduboy2Ext.h"


void saveProgress() {

    EEPROM.write(Constants::Eeprom_Addr + 1, gs.level);

}

// Save best score for a level (moves capped at 255, 0 reserved = unplayed)

void eeprom_SaveScore(uint8_t lvlIdx, uint16_t moves) {

    uint8_t capped = (moves >= 255) ? 255 : (uint8_t)moves;
    if (capped == 0) capped = 1;  
    uint8_t addr = Constants::Eeprom_ScoresBase + lvlIdx;
    uint8_t existing = EEPROM.read(addr);
    if (existing == Constants::ScoreUnplayed || capped < existing)
    EEPROM.write(addr, capped);
}

uint8_t eeprom_ReadScore(uint8_t lvlIdx) {

    if (EEPROM.read(Constants::Eeprom_Addr) != Constants::Eeprom_Magic) return Constants::ScoreUnplayed;
    return EEPROM.read(Constants::Eeprom_ScoresBase + lvlIdx);

}

uint8_t eeprom_LoadProgress() {

    return min((uint8_t)EEPROM.read(Constants::Eeprom_Addr + 1), (uint8_t)(Constants::NumLevels - 1));

}

void eeprom_ClearAllScores() {

    EEPROM.write(Constants::Eeprom_Addr, Constants::Eeprom_Magic);
    EEPROM.write(Constants::Eeprom_Addr + 1, 0);

    for (uint8_t i = 0; i < Constants::NumLevels; i++) {
        EEPROM.write(Constants::Eeprom_ScoresBase + i, Constants::ScoreUnplayed);
    }

}

void eepromInit() {

    if (EEPROM.read(Constants::Eeprom_Addr) != Constants::Eeprom_Magic) {
        eeprom_ClearAllScores();
    }

}
