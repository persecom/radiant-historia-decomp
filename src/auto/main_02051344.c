/* 6 functions from 0x02051344 to 0x02052328 (main), found by ds-decomp. */
#include "common.h"
#include "billboard_render.h"
#include "actor_motion.h"

extern u8 *data_02160aec;
extern s16 gSinCosTable[];
extern u32 data_02162908[2];
extern s32 func_0210c2f4(u8 *, u8 *);
extern s32 func_020ef4c8();
extern u8 *gFieldMgr, *data_021600ac;
extern u8 *func_02047820(u16);
extern void func_020477dc(void *, s32, s32);

typedef struct {
    u8 b0 : 1;
    u8 b1 : 1;
} Flags_02051344;

typedef struct {
    s32 x, y, z;
} Vec3_02051344;

static inline s32 check_active_02051344(u8 *other) {
    if ((*(u32 *)(other + 0xac) & 1) == 0) {
        return 0;
    }
    return 1;
}

static inline s32 check_id_02051344(u8 *a, u8 *b) {
    if (*(u16 *)(a + 0x8e) > 0x64 && *(u16 *)(a + 0x8e) < 0x2bc &&
        *(u16 *)(b + 0x8e) > 0x64 && *(u16 *)(b + 0x8e) < 0x2bc) {
        return 0;
    }
    return 1;
}

static inline s32 check_id_0205196c(u8 *a, u8 *b) {
    if (*(u16 *)(a + 0x8e) > 0x64 && *(u16 *)(a + 0x8e) < 0x2bc &&
        *(u16 *)(b + 0x8e) == 0x14b5) {
        return 0;
    }
    return 1;
}

static inline void set_vec_02051344(s32 *dst, s32 x, s32 y, s32 z) {
    dst[0] = x;
    dst[1] = y;
    dst[2] = z;
}

static inline s32 check_hit_02051344(u8 *other, u8 *arg0) {
    if (!*(u32 *)(other + 0xb0) || !*(u32 *)(arg0 + 0xb0)) {
        return 0;
    }
    if (*(s32 *)(*(u8 **)(other + 0xb0)) != 0 && *(s32 *)(*(u8 **)(arg0 + 0xb0)) != 0) {
        s32 box0[4];
        s32 box1[4];
        s32 rad = 0;
        s32 ret;
        rad = *(s32 *)(*(u8 **)(other + 0xb0));
        box1[0] = *(s32 *)(other + 0) - rad;
        box1[2] = *(s32 *)(other + 0) + rad;
        box1[1] = *(s32 *)(other + 8) - rad;
        box1[3] = *(s32 *)(other + 8) + rad;
        rad = *(s32 *)(*(u8 **)(arg0 + 0xb0));
        box0[0] = *(s32 *)(arg0 + 0) - rad;
        box0[2] = *(s32 *)(arg0 + 0) + rad;
        box0[1] = *(s32 *)(arg0 + 8) - rad;
        box0[3] = *(s32 *)(arg0 + 8) + rad;
        if (box1[0] < box0[2] && box0[0] < box1[2] && box1[1] < box0[3] && box0[1] < box1[3]) {
            ret = 1;
        } else {
            ret = 0;
        }
        return ret;
    }
    if (*(u8 *)(other + 0x9d) != 0 && *(u8 *)(arg0 + 0x9d) != 0) {
        s32 ret;
        if (func_0210c2f4(other, arg0) < ((*(u8 *)(other + 0x9d) + *(u8 *)(arg0 + 0x9d)) << 12)) {
            ret = 1;
        } else {
            ret = 0;
        }
        return ret;
    }
    if (*(u8 *)(other + 0x9d) != 0 && *(s32 *)(*(u8 **)(arg0 + 0xb0)) != 0) {
        s32 box2[4];
        u16 ang;
        s32 pz, px, hit;
        s32 s, c;
        s32 ret;
        s32 rad;
        u8 i;
        i = 0;
        rad = 0;
        rad = *(s32 *)(*(u8 **)(arg0 + 0xb0));
        box2[0] = *(s32 *)(arg0 + 0) - rad;
        box2[2] = *(s32 *)(arg0 + 0) + rad;
        box2[1] = *(s32 *)(arg0 + 8) - rad;
        box2[3] = *(s32 *)(arg0 + 8) + rad;
        rad = *(u8 *)(other + 0x9d);
        for (i = 0; i < 8; i++) {
            ang = (u16)(i << 13);
            s = gSinCosTable[(((s32)ang % 0x10000) >> 4) * 2];
            px = *(s32 *)(other + 0) + rad * s;
            c = gSinCosTable[(((s32)ang % 0x10000) >> 4) * 2 + 1];
            pz = *(s32 *)(other + 8) + rad * c;
            if (px >= box2[0] && px <= box2[2] && pz >= box2[1] && pz <= box2[3]) {
                hit = 1;
            } else {
                hit = 0;
            }
            if (hit) {
                ret = 1;
                goto done2;
            }
        }
        ret = 0;
    done2:
        return ret;
    }
    if (*(u8 *)(arg0 + 0x9d) != 0 && *(s32 *)(*(u8 **)(other + 0xb0)) != 0) {
        s32 box3[4];
        u16 ang;
        s32 pz, px, hit;
        s32 s, c;
        s32 ret;
        s32 rad;
        u8 i;
        i = 0;
        rad = 0;
        rad = *(s32 *)(*(u8 **)(other + 0xb0));
        box3[0] = *(s32 *)(other + 0) - rad;
        box3[2] = *(s32 *)(other + 0) + rad;
        box3[1] = *(s32 *)(other + 8) - rad;
        box3[3] = *(s32 *)(other + 8) + rad;
        rad = *(u8 *)(arg0 + 0x9d);
        for (i = 0; i < 8; i++) {
            ang = (u16)(i << 13);
            s = gSinCosTable[(((s32)ang % 0x10000) >> 4) * 2];
            px = *(s32 *)(arg0 + 0) + rad * s;
            c = gSinCosTable[(((s32)ang % 0x10000) >> 4) * 2 + 1];
            pz = *(s32 *)(arg0 + 8) + rad * c;
            if (px >= box3[0] && px <= box3[2] && pz >= box3[1] && pz <= box3[3]) {
                hit = 1;
            } else {
                hit = 0;
            }
            if (hit) {
                ret = 1;
                goto done3;
            }
        }
        ret = 0;
    done3:
        return ret;
    }
    return 0;
}
#pragma optimization_level 0
/* Test this actor against active field actors: on hit, undo XZ movement and record collision ids. */
void actor_resolve_collisions(u8 *actor) {
    u8 *other = NULL;
    u8 *hit_info = NULL;
    s32 prev_pos[3];
    s32 delta[3];

    hit_info = *(u8 **)(actor + 0xb0);
    prev_pos[0] = *(s32 *)(actor + 0xc);
    prev_pos[1] = *(s32 *)(actor + 0x10);
    prev_pos[2] = *(s32 *)(actor + 0x14);
    *(u32 *)(actor + 0xac) &= ~1;

    for (other = *(u8 **)(gFieldMgr + 0x40); other; other = *(u8 **)(other + 0x13c)) {
        if (!check_active_02051344(other)) {
            continue;
        }
        if (!check_id_02051344(actor, other)) {
            continue;
        }
        if (check_hit_02051344(other, actor)) {
            delta[0] = *(s32 *)(actor + 0) - prev_pos[0];
            delta[2] = *(s32 *)(actor + 8) - prev_pos[2];
            *(s32 *)(actor + 0) -= delta[0];
            *(s32 *)(actor + 8) -= delta[2];
            if (*(u16 *)(actor + 0x90) == 0) {
                if (*(u16 *)(hit_info + 4) == 0) {
                    *(u16 *)(hit_info + 4) = *(u16 *)(other + 0x90);
                }
                if (*(u16 *)(other + 0x8e) != 0 && *(u16 *)(other + 0x8e) < 0x1388) {
                    *(u16 *)(hit_info + 0xa) = *(u16 *)(*(u8 **)(other + 0xb0) + 0xa);
                    set_vec_02051344((s32 *)(actor + 0x24), *(s32 *)(actor + 0), *(s32 *)(actor + 4), *(s32 *)(actor + 8));
                }
            }
            if ((*(u16 *)(other + 0x90) == 0 && *(u16 *)(*(u8 **)(actor + 0xb0) + 8) != 0) ||
                *(u16 *)(actor + 0x8e) == 0x141 ||
                *(u16 *)(actor + 0x8e) == 0x1f5) {
                if (*(u16 *)(hit_info + 4) == 0) {
                    *(u16 *)(hit_info + 4) = *(u16 *)(other + 0x8e);
                    *(u16 *)(*(u8 **)(other + 0xb0) + 4) = *(u16 *)(actor + 0x90);
                }
            }
            if (*(u32 *)(actor + 0xd0) != 0) {
                if (*(u16 *)(other + 0x90) == 0) {
                    *(u8 *)(actor + 0xa4) |= (u8)1;
                } else {
                    *(u8 *)(actor + 0xa4) |= (u8)2;
                }
            }
        } else {
            if (*(u16 *)(actor + 0x90) == 0) {
                if (*(u16 *)(*(u8 **)(other + 0xb0) + 4) == *(u16 *)(actor + 0x8e)) {
                    *(u16 *)(hit_info + 4) = *(u16 *)(other + 0x90);
                }
            }
        }
    }
    *(u32 *)(actor + 0xac) |= 1;
}
/* Resolve collisions between an actor and field props; undo XY movement and record the hit. */
void actor_resolve_prop_collisions(u8 *actor) {
    u8 *other = NULL;
    u8 *hit_info = NULL;
    s32 unused = 0;
    s32 prev_pos[3];
    s32 delta[3];
    hit_info = *(u8 **)(actor + 0xb0);
    prev_pos[0] = *(s32 *)(actor + 0xc);
    prev_pos[1] = *(s32 *)(actor + 0x10);
    prev_pos[2] = *(s32 *)(actor + 0x14);
    *(u32 *)(actor + 0xac) &= ~1;
    for (other = *(u8 **)(gFieldMgr + 0x70); other; other = *(u8 **)(other + 0x17c)) {
        if (!check_active_02051344(other)) continue;
        if (!check_id_0205196c(actor, other)) continue;
        if (check_hit_02051344(other, actor)) {
            delta[0] = *(s32 *)(actor + 0) - prev_pos[0];
            delta[2] = *(s32 *)(actor + 8) - prev_pos[2];
            *(s32 *)(actor + 0) -= delta[0];
            *(s32 *)(actor + 8) -= delta[2];
            if (*(u16 *)(hit_info + 4) == 0) *(u16 *)(hit_info + 4) = *(u16 *)(other + 0x90);
            if (*(u16 *)(actor + 0x90) == 0) {
                if ((*(u32 *)(actor+0xac)&0x40)||(*(u32 *)(actor+0xac)&0x80)) {
                    if (*(u16 *)((u8 *)data_02162908+4)==0) {
                        *(u32 *)(actor+0xac)&=~0x40;
                        *(u32 *)(actor+0xac)&=~0x80;
                    }
                }
            }
            if (*(u32 *)(actor+0xd0)!=0) *(u8 *)(actor+0xa4)|=(u8)4;
        }
    }
    *(u32 *)(actor+0xac)|=1;
}

#pragma optimization_level 4
/* Draw textured ground shadows beneath field actors at the terrain height. */
void func_02051ef4(void){
    u8 *shadowEntry,*actor;
    u32 shadowSize;
    *(volatile u32 *)GX_POLYGON_ATTR_ADDR=0x31f00c0;
    for(shadowEntry=*(u8 **)(gFieldMgr+0x7c);shadowEntry;shadowEntry=*(u8 **)(shadowEntry+0x30)){
        actor=*(u8 **)(shadowEntry+0x28);
        if(*(u32 *)(actor+0x80)&2){
            *(volatile u32 *)GX_POLYGON_ATTR_ADDR=((gFieldMgr[0x29]==0?10:31)<<16)|0x80;
            func_020a3bbc(0);
            if(gFieldMgr[0x29]==0) *(volatile u32 *)GX_COLOR_ADDR=0;
            else *(volatile u32 *)GX_COLOR_ADDR=0x294a;
            *(volatile u32 *)GX_MTX_PUSH_ADDR=0;
            *(volatile u32 *)GX_BEGIN_ADDR=1;
            shadowSize=actor[0x9d];
            *(volatile u32 *)GX_MTX_TRANSLATE_ADDR=*(u32 *)actor;
            *(volatile u32 *)GX_MTX_TRANSLATE_ADDR=func_020ef4c8(actor);
            *(volatile u32 *)GX_MTX_TRANSLATE_ADDR=*(u32 *)(actor+8);
            *(volatile u32 *)GX_MTX_SCALE_ADDR=shadowSize<<12;
            *(volatile u32 *)GX_MTX_SCALE_ADDR=0x1000;
            *(volatile u32 *)GX_MTX_SCALE_ADDR=shadowSize<<12;
            *(volatile u32 *)GX_TEXCOORD_ADDR=0;
            *(volatile u32 *)GX_VTX_10_ADDR=0x3c0003c0;
            *(volatile u32 *)GX_TEXCOORD_ADDR=0xf00000;
            *(volatile u32 *)GX_VTX_10_ADDR=0x040003c0;
            *(volatile u32 *)GX_TEXCOORD_ADDR=0xf000f0;
            *(volatile u32 *)GX_VTX_10_ADDR=0x04000040;
            *(volatile u32 *)GX_TEXCOORD_ADDR=0xf0;
            *(volatile u32 *)GX_VTX_10_ADDR=0x3c000040;
            *(volatile u32 *)GX_END_ADDR=0;
            *(volatile u32 *)GX_MTX_POP_ADDR=1;
        }
    }
    *(volatile u32 *)GX_POLYGON_ATTR_ADDR=0x31f00c0;
    for(shadowEntry=*(u8 **)(data_021600ac+0x384);shadowEntry;shadowEntry=*(u8 **)(shadowEntry+0x38)){
        actor=func_02047820((u16)(*(u16 *)(shadowEntry+4)+0x2ee1));
        if(actor){
            *(volatile u32 *)GX_POLYGON_ATTR_ADDR=((gFieldMgr[0x29]==0?10:31)<<16)|0x80;
            func_020a3bbc(0);
            if(gFieldMgr[0x29]==0) *(volatile u32 *)GX_COLOR_ADDR=0;
            else *(volatile u32 *)GX_COLOR_ADDR=0x294a;
            shadowSize=actor[0x9d];
            if(shadowSize){
                *(volatile u32 *)GX_MTX_PUSH_ADDR=0;
                *(volatile u32 *)GX_BEGIN_ADDR=1;
                *(volatile u32 *)GX_MTX_TRANSLATE_ADDR=*(u32 *)actor;
                *(volatile u32 *)GX_MTX_TRANSLATE_ADDR=func_020ef4c8(actor);
                *(volatile u32 *)GX_MTX_TRANSLATE_ADDR=*(u32 *)(actor+8);
                *(volatile u32 *)GX_MTX_SCALE_ADDR=shadowSize<<12;
                *(volatile u32 *)GX_MTX_SCALE_ADDR=0x1000;
                *(volatile u32 *)GX_MTX_SCALE_ADDR=shadowSize<<12;
                *(volatile u32 *)GX_TEXCOORD_ADDR=0;
                *(volatile u32 *)GX_VTX_10_ADDR=0x3c0003c0;
                *(volatile u32 *)GX_TEXCOORD_ADDR=0xf00000;
                *(volatile u32 *)GX_VTX_10_ADDR=0x040003c0;
                *(volatile u32 *)GX_TEXCOORD_ADDR=0xf000f0;
                *(volatile u32 *)GX_VTX_10_ADDR=0x04000040;
                *(volatile u32 *)GX_TEXCOORD_ADDR=0xf0;
                *(volatile u32 *)GX_VTX_10_ADDR=0x3c000040;
                *(volatile u32 *)GX_END_ADDR=0;
                *(volatile u32 *)GX_MTX_POP_ADDR=1;
            }
        }
    }
}

/* Snap the actor to the sampled ground height and record the current tile's height tier. */
void func_02052240(u8 *actor) {
    s32 groundHeight = func_020ef4c8();
    *(s32 *)(actor + ACTOR_GROUND_HEIGHT_TIER) = 0;
    *(s32 *)(actor + ACTOR_POSITION_Y) = groundHeight;
    *(s32 *)(actor + ACTOR_GROUND_HEIGHT) = groundHeight;
    if (data_02160aec != NULL && *(u8 **)(data_02160aec + 0x58be0) != NULL) {
        *(s32 *)(actor + ACTOR_GROUND_HEIGHT_TIER) = (*(u8 **)(data_02160aec + 0x58be0))[3];
    }
}

/* Select the actor's idle, walk, or run sprite action for its field movement mode. */
void func_02052284(void *actor, s32 movementMode) {
    switch (movementMode) {
    case ACTOR_FIELD_IDLE_MODE:
        func_020477dc(actor, 2, 0);
        break;
    case ACTOR_FIELD_WALK_MODE:
        func_020477dc(actor, 0, 0);
        break;
    case ACTOR_FIELD_RUN_MODE:
        func_020477dc(actor, 1, 0);
        break;
    }
}

void func_020522d4(u8 *actor, s32 moving, s32 running) {
    /* Select idle, walk or run animation and set the default movement speed when allowed. */
    if (moving != 0) {
        if (running != 0) {
            if (actor[ACTOR_SAVED_MOVE_SPEED] == 0) {
                *(s32 *)(actor + ACTOR_MOVE_SPEED) = ACTOR_FIELD_RUN_SPEED;
            }
            func_02052284(actor, ACTOR_FIELD_RUN_MODE);
        } else {
            if (actor[ACTOR_SAVED_MOVE_SPEED] == 0) {
                *(s32 *)(actor + ACTOR_MOVE_SPEED) = ACTOR_FIELD_WALK_SPEED;
            }
            func_02052284(actor, ACTOR_FIELD_WALK_MODE);
        }
    } else {
        func_02052284(actor, ACTOR_FIELD_IDLE_MODE);
    }
}

