#ifndef BATTLE_HIT_EFFECT_H
#define BATTLE_HIT_EFFECT_H
#include "common.h"

/* Parameters copied into a spawned battle effect. Mode 0 follows an actor;
 * mode 2 copies a world position. Unidentified fields retain offset names. */
typedef struct BattleHitEffectParams {
    s32 offsetX, offsetY, offsetZ;
    u8 attachmentMode;
    u8 pad0d;
    u16 unk0e;
    u8 flags;
    u8 pad11;
    u16 unk12;
    u8 unk14;
    u8 pad15[3];
} BattleHitEffectParams;
enum BattleHitEffectConstants {
    BATTLE_EFFECT_ATTACH_ACTOR = 0,
    BATTLE_EFFECT_COPY_POSITION = 2,
    BATTLE_HIT_FIRST_FLAG = 0x10,
    BATTLE_HIT_RAISED_EFFECT_ACTOR = 0x353,
    BATTLE_HIT_EFFECT_HEIGHT = 0x28000
};
#endif
