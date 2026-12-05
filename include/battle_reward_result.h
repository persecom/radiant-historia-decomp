#ifndef BATTLE_REWARD_RESULT_H
#define BATTLE_REWARD_RESULT_H
#include "common.h"
/* Reward display entry with intrusive list links. */
typedef struct BattleRewardResult {
    u16 displayIndex;
    u16 itemId;
    u16 count;
    u8 flags;
    u8 padding;
    struct BattleRewardResult *prev;
    struct BattleRewardResult *next;
} BattleRewardResult;
enum BattleRewardLookup {
    BATTLE_REWARD_BY_ITEM_ID = 0,
    BATTLE_REWARD_BY_DISPLAY_INDEX = 1
};
#endif
