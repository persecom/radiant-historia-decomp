#ifndef BATTLE_ART_LEVEL_H
#define BATTLE_ART_LEVEL_H

/* Battle art list nodes identify a CSV row by art ID and level. */
enum BattleArtLevelLayout {
    BATTLE_ART_LEVEL_ART_ID = 0,
    BATTLE_ART_LEVEL_LEVEL = 2,
    BATTLE_ART_LEVEL_PATH_CAPACITY = 0x20
};
/* Three consecutive effects grant a damage bonus against the corresponding unit type. */
enum BattleTypeBonusEffects {
    BATTLE_TYPE_BONUS_EFFECT_FIRST = 0xd3,
    BATTLE_TYPE_BONUS_EFFECT_COUNT = 3
};
#endif
