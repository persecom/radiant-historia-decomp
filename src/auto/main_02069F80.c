/* 4 functions from 0x0206923C to 0x0206A158 (main), found by ds-decomp. */
#include "common.h"

    extern void *fx_get_child_by_id(u8 *, u16);
    extern u8 data_0213fcf4[];
    extern u32 gLcgState[3];

    typedef struct {
        s8 x;
        s8 y;
    } Pair;

    typedef struct {
        s32 x;
        s32 y;
        s32 z;
        u8 pad0c[4];
        s16 scaleX;
        s16 scaleY;
        s32 fxScaleX;
        s32 fxScaleY;
        u8 pad1c[0x10];
        u16 speed;
        u8 pad2e[2];
        s32 active;
    } Particle;

    typedef struct {
        s32 x;
        s32 y;
        u8 pad08[0x24];
        u32 frame;
        u16 timer;
        u16 timer2;
        u16 state;
        u8 pad36[0x12];
        s32 finished;
    } Effect;


typedef struct { Pair values[4]; } Directions_020698e0;

void func_02069f80(u8 *effectData)
{
    /* Advance and pulse four signed corner particles for a 64-frame effect. */
    extern void *fx_get_child_by_id(u8 *, u16);
    extern u8 data_0213fd0c[];
    extern u8 gSinCosTable[];

    FxPulseEffect *effect = (FxPulseEffect *)effectData;
    s32 posY = ((volatile FxPulseEffect *)effect)->y;

    effect->y = posY + FX_PULSE_Y_STEP;

    switch (effect->state) {
    case 0: {
        u16 partIndex;
        s32 active = 1;
        u8 alpha = FX_PULSE_ALPHA;
        u16 timer;

        for (partIndex = 0; partIndex < FX_PULSE_PARTS; partIndex++) {
            FxPulseParticle *particle;
            s32 width;
            s32 height;
            particle = (FxPulseParticle *)fx_get_child_by_id(effectData, partIndex);
            particle->active = active;
            width = particle->scaleX * 0x1000;
            particle->fxScaleX = width;
            height = particle->scaleY * 0x1000;
            particle->fxScaleY = height;
            particle->x = width / 2;
            particle->y = height / 2;
            particle->alpha = alpha;
        }
        timer = effect->timer;
        effect->state = active;
        effect->timer = timer + 1;
        return;
    }

    case 1: {
        FxPulseDirections directions;
        u16 partIndex;

        directions = *(const FxPulseDirections *)data_0213fd0c;

        for (partIndex = 0; partIndex < FX_PULSE_PARTS; partIndex++) {
            FxPulseParticle *particle;
            const FxPulseDirection *direction;
            s32 angle;
            s32 sine;
            s32 xSign;
            s32 ySign;
            s32 height;

            particle = (FxPulseParticle *)fx_get_child_by_id(effectData, partIndex);
            angle = ((effect->timer * 0x400) % 0x10000) >> 4;
            direction = &directions.values[partIndex];
            sine = ((s16 *)gSinCosTable)[angle * 2];
            xSign = (s8)direction->x;
            particle->fxScaleX = xSign * (FX_PULSE_BASE_SIZE - sine * 8);
            angle = ((effect->timer * 0x400) % 0x10000) >> 4;
            sine = ((s16 *)gSinCosTable)[angle * 2];
            ySign = (s8)direction->y;
            height = ySign * (FX_PULSE_BASE_SIZE - sine * 8);
            particle->fxScaleY = height;
            particle->x = particle->fxScaleX / 2;
            particle->y = height / 2;
            particle->scaleX = particle->fxScaleX >> 12;
            particle->scaleY = height >> 12;
        }
        effect->timer++;
        if (((volatile FxPulseEffect *)effect)->timer >= FX_PULSE_DURATION) {
            effect->finished = 1;
        }
        return;
    }

    case 2:
        effect->state = 3;
        break;
    }
}

