#ifndef BATTLE_ART_LEVEL_H
#define BATTLE_ART_LEVEL_H

/* Battle art list nodes identify a CSV row by art ID and level. */
enum BattleArtLevelLayout {
    BATTLE_ART_LEVEL_ART_ID = 0,
    BATTLE_ART_LEVEL_LEVEL = 2,
    BATTLE_ART_LEVEL_PATH_CAPACITY = 0x20
};
#endif
