/* 3 functions from 0x02068380 to 0x0206923C (main), found by ds-decomp. */
#include "common.h"


#pragma push
#pragma optimization_level 3
#pragma peephole off

#pragma pop
    extern void *fx_get_child_by_id(u8 *, u16);
    extern u8 gSinCosTable[];
    extern u32 gLcgState[3];

#include "oscillating_particle_effect.h"
typedef OscillatingEffectParticle Particle;
typedef OscillatingEffectState Effect;


static inline u16 Random_02068ac4(u32 limit) {
    u32 seed = gLcgState[1] * gLcgState[0] + gLcgState[2];
    gLcgState[0] = seed;
    return (u16)(((seed >> 16) * limit) >> 16);
}

/* Raise the effect while spawning flickering and pulsing particles around a sine-wave anchor. */
void func_02068ac4(u8 *effectObject)
{
    OscillatingEffectState *effect = (OscillatingEffectState *)effectObject;
    register OscillatingEffectParticle *anchor;

    effect->y += 0x10000;

    anchor = (OscillatingEffectParticle *)fx_get_child_by_id(effectObject, 0);

    {
        register s32 active = 1;
        register s32 depth = -0xa000;
        register u16 childId;
        register s32 inactive = 0;

        anchor->active = active;

        anchor->y =
            ((s16 *)gSinCosTable)
            [(((effect->timer * 0x400) % 0x10000) >> 4) * 2]
            * 8;


        for (childId = 4; childId < 7; childId++) {
            OscillatingEffectParticle *particle = (OscillatingEffectParticle *)fx_get_child_by_id(effectObject, childId);

            if (particle->active != 0) {
                particle->active = inactive;
            } else {
                u32 increment;
                u32 multiplier;
                u32 seed;
                u16 random;

                random = Random_02068ac4(3);

                if (random == 0) {
                    random = Random_02068ac4(32);

                    particle->x = (random - 16) * 0x1000;

                    seed = gLcgState[1] * gLcgState[0] + gLcgState[2];

                    random = (u16)(((seed >> 16) * 32) >> 16);
                    gLcgState[0] = seed;

                    particle->y = anchor->y + (random - 16) * 0x1000;
                    particle->z = depth;

                    particle->active = active;
                }
            }
        }
    }

    {
        register s32 depth = -0xa000;
        register s32 inactive = 0;
        register u16 childId;
        register s32 initialScale = inactive;
        register u32 range = 36;

        for (childId = 2; childId < 4; childId++) {
            OscillatingEffectParticle *particle = (OscillatingEffectParticle *)fx_get_child_by_id(effectObject, childId);

            if (particle->active != 0) {
                u32 increment;
                u32 multiplier;
                u32 seed1;
                u32 seed2;
                u32 high1;
                u32 high2;
                u16 direction;
                s32 offset;
                s32 scale;

                offset = Random_02068ac4(3);
                direction = Random_02068ac4(2);

                if (direction == 0) offset = -offset;
                particle->y -= 0x1000;
                particle->x += offset * 0x1000;

                if (particle->phase == 0) {
                    scale = particle->fxScaleX + 0x800;

                    particle->fxScaleY = scale;
                    particle->fxScaleX = scale;

                    if (scale >= 0x7000) {
                        particle->phase = 1;
                    }
                } else {
                    scale = particle->fxScaleX - 0x800;

                    particle->fxScaleY = scale;
                    particle->fxScaleX = scale;

                    if (scale <= 0x1000) {
                        particle->active = inactive;
                    }
                }

                particle->scaleY = particle->fxScaleX >> 12;
                particle->scaleX = particle->scaleY;
            } else {
                u32 seed;
                u16 random;

                seed = gLcgState[1] * gLcgState[0] + gLcgState[2];

                random = (u16)(((seed >> 16) * 5) >> 16);
                gLcgState[0] = seed;

                if (random == 0) {
                    particle->active = 1;
                    particle->phase = initialScale;

                    seed = gLcgState[1] * gLcgState[0] + gLcgState[2];

                    random = (u16)(((seed >> 16) * range) >> 16);
                    gLcgState[0] = seed;

                    particle->x = (random - 18) * 0x1000;

                    seed = gLcgState[1] * gLcgState[0] + gLcgState[2];

                    gLcgState[0] = seed;
                    random = (u16)(((seed >> 16) * 16) >> 16);

                    particle->y = anchor->y + random * 0x1000;
                    particle->z = depth;

                    particle->scaleX = initialScale;
                    particle->fxScaleX = particle->scaleX;

                    particle->scaleY = initialScale;
                    particle->fxScaleY = particle->scaleY;
                }
            }
        }
    }

    {
        register s32 finished = 1;

        effect->timer++;

        if (effect->timer >= 0x40) {
            effect->finished = finished;
        }
    }
}

#pragma push
#pragma optimization_level 4
