#ifndef OSCILLATING_PARTICLE_EFFECT_H
#define OSCILLATING_PARTICLE_EFFECT_H
#include "common.h"
/* Child sprite state used by the rising, oscillating particle effect. */
typedef struct OscillatingEffectParticle {
    s32 x, y, z;
    u8 pad0c[4];
    volatile s16 scaleX, scaleY;
    s32 fxScaleX, fxScaleY;
    u8 pad1c[0x12];
    u8 phase, flag2f;
    s32 active;
} OscillatingEffectParticle;
typedef struct OscillatingEffectState {
    s32 x, y;
    u8 pad08[0x28];
    u16 timer;
    u8 pad32[0x16];
    s32 finished;
} OscillatingEffectState;
#endif
