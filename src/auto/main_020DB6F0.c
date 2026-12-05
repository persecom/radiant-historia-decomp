/* 13 functions from 0x020DAA60 to 0x020DB864 (main), found by ds-decomp. */
#include "common.h"

extern void func_020321cc(s32);
extern void func_020951b4(void);
extern s32 func_020deaf0(void *, s32, s32);
extern s32 func_0202e548(u8);
extern void func_02030878(void *, void *, s32, s32, s32, s32);
extern void func_020db35c(void *, s32);
extern void func_020de0a8(void *);
extern u8 *data_02160a6c;

extern void actor_set_anim_state(void *, s32, s32);

extern void func_0206e7a0(u8, void *, void *, u16);
extern void func_0210d27c(s32);

extern void func_0205b710(void *, s32);
extern void func_020bfd78(s32, s32, s32, s32, s32, void *, s32, s32);
extern void func_020da8c0(void *, s32);

#pragma optimization_level 2
void func_020db6f0(u8 *actor, s32 damage) {
    /* Apply HP damage, honor survival protection, and display the hit reaction. */
    u8 *actionContext = *(u8 **)(actor + BATTLE_ACTOR_ACTION_CONTEXT);
    *(s32 *)(*(u8 **)(actor + BATTLE_ACTOR_UNIT) + BATTLE_UNIT_HP) -= damage;
    if (*(s32 *)(*(u8 **)(actor + BATTLE_ACTOR_UNIT) + BATTLE_UNIT_HP) < 0)
        *(s32 *)(*(u8 **)(actor + BATTLE_ACTOR_UNIT) + BATTLE_UNIT_HP) = 0;
    if (*(u32 *)(actor + BATTLE_ACTOR_FLAGS) & 0x800) {
        if (*(s32 *)(*(u8 **)(actor + BATTLE_ACTOR_UNIT) + BATTLE_UNIT_HP) <= 0)
            *(s32 *)(*(u8 **)(actor + BATTLE_ACTOR_UNIT) + BATTLE_UNIT_HP) = 1;
    }
    if (*(u32 *)(*(u8 **)(actor + BATTLE_ACTOR_UNIT) + 0x78) & 0x800000) {
        func_0205b710(actor, 0x9c);
        if (!(*(u32 *)(actionContext + 0x18) & 2)) {
            EffectSpawnParams hitEffect;
            hitEffect.attachmentMode = 0;
            hitEffect.parameter = 0;
            hitEffect.flags = 0;
            hitEffect.field12 = 0;
            hitEffect.variant = 1;
            hitEffect.x = 0;
            hitEffect.y = 0;
            hitEffect.z = 0;
            func_0206e7a0(6, actor, &hitEffect, 0);
            func_0210d27c(0x13);
        }
    }
    func_020bfd78(0x80, 0x60, 1, 1, damage, actor, *(u16 *)(actor + 0x90), 2);
    func_020da8c0(actor, 9);
}
#pragma optimization_level 4
void func_020db7ec(u8 *actor) {
    /* Spawn the actor's hit effect and sound unless action-context bit 1 suppresses them. */
    u8 hitEffect[0x18];
    if (*(u32 *)(*(u8 **)(actor + BATTLE_ACTOR_ACTION_CONTEXT) + 0x18) & 2) {
        return;
    }
    *(u8 *)(hitEffect + EFFECT_SPAWN_ATTACHMENT_MODE) = EFFECT_ATTACH_ACTOR;
    *(u16 *)(hitEffect + EFFECT_SPAWN_PARAMETER) = 0;
    *(u8 *)(hitEffect + EFFECT_SPAWN_FLAGS) = 0;
    *(u16 *)(hitEffect + EFFECT_SPAWN_FIELD_12) = 0;
    *(u8 *)(hitEffect + EFFECT_SPAWN_VARIANT) = 1;
    *(u32 *)(hitEffect + 0x0) = 0;
    *(u32 *)(hitEffect + 0x4) = 0;
    *(u32 *)(hitEffect + 0x8) = 0;
    func_0206e7a0(6, actor, hitEffect, 0);
    func_0210d27c(0x13);
}

void func_020db850(void) {
    func_020321cc(0);
    func_020951b4();
}
