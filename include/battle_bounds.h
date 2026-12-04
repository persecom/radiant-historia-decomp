#ifndef BATTLE_BOUNDS_H
#define BATTLE_BOUNDS_H

/* Three signed coordinates in the battle scene's fixed-point units. */
typedef struct BattleBoundsCenter {
    s32 x;
    s32 y;
    s32 z;
} BattleBoundsCenter;

#endif
