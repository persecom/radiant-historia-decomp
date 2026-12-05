/* 8 functions from 0x0205317C to 0x02054118 (main), found by ds-decomp. */
#include "common.h"
#include "field_actor_ai.h"

extern s32 func_02054e14(void *);
extern s32 func_020552e4(void *);

void func_02053fdc(u8 *ai) {
    /* Alternate the two timed AI phases, reloading the countdown at each transition. */
    u16 phase = *(u16 *)(ai + FIELD_AI_PHASE);
    u8 remainingTicks;

    if (phase > 1) return;
    remainingTicks = *(u8 *)ai;
    if (remainingTicks != 0) {
        *(u8 *)ai = remainingTicks - 1;
        return;
    }
    {
        u16 nextPhase = 1;
        if (phase != 0) nextPhase = 0;
        *(u16 *)(ai + FIELD_AI_PHASE) = nextPhase;
    }
    *(u8 *)ai = *(u8 *)(ai + FIELD_AI_TIMER_RELOAD);
}

extern s32 func_0205453c(void *);
extern void func_02055564(void *, u8);
