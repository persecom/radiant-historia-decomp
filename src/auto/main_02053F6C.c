/* 8 functions from 0x0205317C to 0x02054118 (main), found by ds-decomp. */
#include "common.h"
#include "field_actor_ai.h"

extern s32 func_02054e14(void *);
extern s32 func_020552e4(void *);

/* Switch to AI mode 5 and clear its phase and action latch when movement completes. */
void func_02053f6c(void *actor) {
    u8 *ai = *(u8 **)((u8 *)actor + FIELD_ACTOR_AI);

    if (func_02054e14(actor) == 1) {
        *(u16 *)(ai + FIELD_AI_PHASE) = 0;
        *(u16 *)(ai + FIELD_AI_ACTION_LATCH) = 0;
        *(u8 *)(ai + FIELD_AI_MODE) = 5;
    }
}

/* Resume the configured AI mode after func_020552e4 finishes the 120-tick wait. */
void func_02053f94(void *actor) {
    u8 *ai = *(u8 **)((u8 *)actor + FIELD_ACTOR_AI);

    if (func_020552e4(actor) != 1) return;
    *(u16 *)(ai + FIELD_AI_PHASE) = 0;
    if (*(u8 *)(ai + FIELD_AI_BEHAVIOR) == 0x47 || *(u8 *)(ai + FIELD_AI_BEHAVIOR) == 0x51) {
        *(u16 *)(ai + FIELD_AI_ACTION_LATCH) = FIELD_AI_SPECIAL_ACTION_LATCH;
        *(u8 *)(ai + FIELD_AI_MODE) = FIELD_AI_MODE_SPECIAL;
    } else {
        *(u16 *)(ai + FIELD_AI_ACTION_LATCH) = 0;
        *(u8 *)(ai + FIELD_AI_MODE) = FIELD_AI_MODE_DEFAULT;
    }
}
