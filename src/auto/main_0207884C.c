/* 9 functions from 0x020783E8 to 0x02079374 (main), found by ds-decomp. */
#include "common.h"
#include "falling_field_hazards.h"
extern s32 data_02170248[], data_02170204[];
extern void func_02002028(s32);
extern s64 func_02001fd0(void);
extern const s16 gSinCosTable[];
extern u32 data_02155c3c;
extern void *func_0210c594(u32, u32);
extern void *func_02046f90(u32, u16);
extern void func_020477dc(void *, u32, u32);
extern void func_021167f0(void *, void *);
extern u64 data_02162658[3];
static inline u32 random_02078e1c(u32 limit) {
    u64 value = data_02162658[1] * data_02162658[0] + data_02162658[2];
    data_02162658[0] = value;
    return (u32)(((u64)(u32)(value >> 32) * limit) >> 32);
}
extern u32 gLcgState[3];
extern u32 data_0216244c[43];
extern u64 data_02162658[3];
extern void func_0206e8f0(u32, void *, u32);
extern u32 gLcgState[3];
extern u32 data_0216244c[43];
extern u64 data_02162658[3];
extern void func_0206e8f0(u32, void *, u32);

#include "actor_motion.h"
typedef ActorMotionVec3 Vec3_02078d8c;
typedef FieldContactActor Obj_02078d8c;
typedef FieldContactManager Mgr_02078d8c;

typedef FallingHazardNode Node_020789ec;
typedef FallingHazardManagerView Mgr_020789ec;

extern Mgr_020789ec *gFieldMgr;
extern Mgr_02078d8c *data_021600ac;

void linked_list_remove(Node_020789ec **, Node_020789ec *);
void func_02047490(void *);
void func_0210c5dc(void *);
s32 func_0210c2f4(Obj_02078d8c *, Vec3_02078d8c *);

extern u16 data_02162908[];
extern u8 *data_02160200;
extern u16 data_021628fa[];
extern s32 func_02044c98(void);
extern void func_02002128(void *, void *, void *);
extern void func_020020f8(void *, void *, void *);
#pragma push
#pragma opt_lifetimes off

#pragma pop

/* Seed the field with 24 hidden falling hazards at randomized tile centers. */
void func_0207884c(s32 hazardType) {
    s16 forwardZ, forwardX;
    u8 *hazard;
    u8 *actor = 0;
    s32 hazardIndex;
    u32 randomValue;
    u16 tileIndex;

    if (*(u16 *)((u8 *)gFieldMgr + FALLING_HAZARD_MANAGER_COUNT) != 0) return;
    forwardX = gSinCosTable[1]; forwardZ = gSinCosTable[0];
    for (hazardIndex = 0; hazardIndex < FALLING_HAZARD_COUNT; hazardIndex++) {
        hazard = func_0210c594(FALLING_HAZARD_SIZE, data_02155c3c);
        randomValue = gLcgState[1] * gLcgState[0] + gLcgState[2];
        gLcgState[0] = randomValue;
        tileIndex = ((randomValue >> 16) * 29) >> 16;
        *(s32 *)(hazard) = ((tileIndex * 32) + 16) << 12;
        *(s32 *)(hazard + 4) = 4096;
        randomValue = gLcgState[1] * gLcgState[0] + gLcgState[2];
        gLcgState[0] = randomValue;
        tileIndex = ((randomValue >> 16) * 69) >> 16;
        *(s32 *)(hazard + 8) = ((tileIndex * 32) + 16) << 12;
        hazard[FALLING_HAZARD_FLAGS] |= FALLING_HAZARD_WAITING;
        *(s32 *)(hazard + FALLING_HAZARD_SPEED) = 0xa000;
        *(s32 *)(hazard + FALLING_HAZARD_STATE) = 0;
        if (hazardType == 0) actor = func_02046f90(0x157e, (u16)(hazardIndex + 0x1b58));
        else if (hazardType == 1) actor = func_02046f90(0x1587, (u16)(hazardIndex + 0x1b58));
        {
            s32 positionX = *(s32 *)hazard, positionY = *(s32 *)(hazard + 4), positionZ = *(s32 *)(hazard + 8);
            positionX += forwardX << 7; positionY += 0x80000;
            *(s32 *)actor = positionX;
            *(s32 *)(actor + 4) = positionY;
            positionZ += forwardZ << 7;
            *(s32 *)(actor + 8) = positionZ;
        }
        *(s32 *)(actor + 0x58) = 4096;
        *(u32 *)(actor + 0x80) &= ~2;
        if (hazardType == 0) func_020477dc(actor, 11, 0);
        else func_020477dc(actor, 0, 0);
        *(void **)(hazard + FALLING_HAZARD_ACTOR) = actor;
        func_021167f0((u8 *)gFieldMgr + FALLING_HAZARD_MANAGER_LIST, hazard);
    }
}

void func_020789ec(void) {
    /* Destroy each falling hazard's actor, unlink the hazard, and release its memory. */
    while (gFieldMgr->hazards != NULL) {
        FallingHazardNode *hazard = gFieldMgr->hazards;
        linked_list_remove(&gFieldMgr->hazards, hazard);
        func_02047490(hazard->actor);
        if (hazard != NULL) {
            func_0210c5dc(hazard);
        }
    }
}

extern u32 data_0216242c[];
void func_0210d27c(s32);
u32 func_02052a54(void *, s32);
s32 func_02078d8c(Obj_02078d8c *, s32);
void func_0207ae48(s32, s32);
/* Spawn falling hazards near the player, animate impacts, and damage the party on contact. */
void func_02078a40(void) {
    u8 *hazard = (u8 *)gFieldMgr->hazards;
    Obj_02078d8c *player = data_021600ac->player;
    if (hazard == NULL) {
        return;
    }
    do {
        u8 *actor = *(u8 **)(hazard + FALLING_HAZARD_ACTOR);
        if (actor != NULL) {
            if (hazard[FALLING_HAZARD_FLAGS] & FALLING_HAZARD_WAITING) {
                u32 randomValue = gLcgState[1] * gLcgState[0] + gLcgState[2];
                gLcgState[0] = randomValue;
                if ((u16)(((randomValue >> 16) * 0x80) >> 16) == 0) {
                    func_020477dc(actor, 0xd, 0);
                    *(Vec3_02078d8c *)actor = *(Vec3_02078d8c *)data_0216244c;
                    *(s32 *)(actor + 0x0) += (s32)(random_02078e1c(0x200000) - 0x100000);
                    *(s32 *)(actor + 0x8) += (s32)(random_02078e1c(0x200000) - 0x100000);
                    *(s32 *)(actor + 0x4) += 0xc0000;
                    actor[0x9d] = 1;
                    *(u16 *)(actor + 0x9a) = 0x1f;
                    hazard[FALLING_HAZARD_FLAGS] = (hazard[FALLING_HAZARD_FLAGS] | 2) & 0xfe;
                    *(u32 *)(actor + 0x80) |= 2;
                    func_0210d27c(0x69);
                }
            }
            if (hazard[FALLING_HAZARD_FLAGS] & FALLING_HAZARD_ACTIVE) {
                *(s32 *)(actor + 0x4) -= 0xa000;
                if (!(hazard[FALLING_HAZARD_FLAGS] & FALLING_HAZARD_IMPACT)) {
                    s32 height = *(s32 *)(actor + 0x4) >> 12;
                    if (height >= 200) {
                        height = 200;
                    }
                    actor[0x9d] = 6 - (height * 6) / 200;
                    if (actor[0x9d] == 0) {
                        actor[0x9d] = 1;
                    } else if (actor[0x9d] >= 6) {
                        actor[0x9d] = 6;
                    }
                } else {
                    actor[0x9d] = 0;
                }
                if (*(s32 *)(actor + 0x4) <= 0) {
                    *(s32 *)(actor + 0x4) = 0;
                    if ((hazard[FALLING_HAZARD_FLAGS] & FALLING_HAZARD_IMPACT) && (func_02052a54(actor, 0) & 2)) {
                        *(u16 *)(actor + 0x9a) = 0;
                        hazard[FALLING_HAZARD_FLAGS] = 0;
                        hazard[FALLING_HAZARD_FLAGS] |= FALLING_HAZARD_WAITING;
                        *(s32 *)(actor + 0x4) = data_0216242c[9] + 0x100000;
                        *(u32 *)(actor + 0x80) &= ~2;
                    }
                    if (!(hazard[FALLING_HAZARD_FLAGS] & FALLING_HAZARD_IMPACT) && (*(u32 *)(actor + 0x80) & 2)) {
                        func_0206e8f0(0x7c, actor, 2);
                        func_020477dc(actor, 0x10, 0);
                        actor[0x9d] = 0;
                        hazard[FALLING_HAZARD_FLAGS] |= FALLING_HAZARD_IMPACT;
                        if (func_0210c2f4(player, (Vec3_02078d8c *)actor) <= 0x78000) {
                            func_0210d27c(0x32);
                        }
                    }
                }
                if (func_02078d8c((Obj_02078d8c *)actor, 0x10) != 0 && (*(u16 *)((u8 *)data_021600ac + 0x36e) & 1) && !(hazard[FALLING_HAZARD_FLAGS] & FALLING_HAZARD_IMPACT)) {
                    if (!(*(u32 *)(actor + 0xac) & 0x2000)) {
                        func_0207ae48(0, 0x32);
                        func_0206e8f0(8, actor, 2);
                        func_0210d27c(0x70);
                    }
                    *(u16 *)(actor + 0x9a) = 0;
                    hazard[FALLING_HAZARD_FLAGS] = 0;
                    hazard[FALLING_HAZARD_FLAGS] |= FALLING_HAZARD_WAITING;
                    *(u32 *)(actor + 0x80) &= ~2;
                }
            }
        }
        hazard = *(u8 **)(hazard + FALLING_HAZARD_NEXT);
    } while (hazard != NULL);
}

s32 func_02078d8c(Obj_02078d8c *actor, s32 extraRadius) {
    /* Test player contact using a rearward-shifted point and a 16-unit vertical range. */
    Obj_02078d8c *player = data_021600ac->player;
    Vec3_02078d8c contactPosition = actor->pos;
    contactPosition.z -= ((u32)actor->collisionRadius >> 1) << 12;

    if (actor != NULL && player != NULL) {
        if (func_0210c2f4(player, &contactPosition) <= ((player->collisionRadius + extraRadius) << 12) &&
            actor->pos.y <= player->pos.y + FIELD_CONTACT_HEIGHT_TOLERANCE) {
            if (actor->pos.y >= player->pos.y) {
                return 1;
            }
        }
    }
    return 0;
}

void func_02078e1c(void) {
    /* Randomly spawn effect 0x77 at ground level around the reference position. */
    u8 attempt;
    for (attempt = 0; attempt < FIELD_AMBIENT_SPAWN_ATTEMPTS; attempt++) {
        u32 randomValue = gLcgState[1] * gLcgState[0] + gLcgState[2];
        u16 spawnRoll;
        gLcgState[0] = randomValue;
        spawnRoll = ((randomValue >> 16) * FIELD_AMBIENT_EFFECT_77_ROLL_RANGE) >> 16;
        if (spawnRoll - FIELD_AMBIENT_EFFECT_77_SPAWN_ROLL == 0) {
            Vec3_02078d8c position = *(Vec3_02078d8c *)data_0216244c;
            u32 xOffset = random_02078e1c(0x180000);
            position.y = 0;
            position.x += xOffset - 0xc0000;
            position.z += random_02078e1c(0x200000) - 0x100000;
            position.z -= 0x10000;
            func_0206e8f0(FIELD_AMBIENT_EFFECT_77_ID, &position, FIELD_AMBIENT_COPY_POSITION);
        }
    }
}

void func_02078f58(void) {
    /* Randomly spawn ground-level effects around the reference position. */
    u8 attempt;
    for(attempt=0;attempt<FIELD_AMBIENT_SPAWN_ATTEMPTS;attempt++) {
        u32 randomValue=gLcgState[1]*gLcgState[0]+gLcgState[2];
        u16 spawnRoll;
        Vec3_02078d8c position;
        gLcgState[0]=randomValue;
        spawnRoll=((randomValue>>16)*4)>>16;
        switch((s32)spawnRoll-2) {
        case 0:
            position=*(Vec3_02078d8c *)data_0216244c;
            data_02162658[0]=data_02162658[1]*data_02162658[0]+data_02162658[2];
            position.y=0;
            position.x+=(s32)(((u64)(u32)(data_02162658[0]>>32)*0x1c0000)>>32)-0x120000;
            data_02162658[0]=data_02162658[1]*data_02162658[0]+data_02162658[2];
            position.z+=(s32)(((u64)(u32)(data_02162658[0]>>32)*0x200000)>>32)-0x100000;
            position.z-=0x40000;
            func_0206e8f0(FIELD_AMBIENT_EFFECT_ID,&position,FIELD_AMBIENT_COPY_POSITION);
            break;
        }
    }
}

extern u32 gLcgState[3];
extern u32 data_0216244c[43];
extern u64 data_02162658[3];
extern void func_0206e8f0(u32, void *, u32);
void func_02079094(void) {
    /* Occasionally spawn effect 0x7d on the ground near the reference position. */
    u32 randomValue = gLcgState[1] * gLcgState[0] + gLcgState[2];
    u16 spawnRoll;
    Vec3_02078d8c position;
    s32 xOffset, zOffset;
    gLcgState[0] = randomValue;
    spawnRoll = ((randomValue >> 16) * FIELD_AMBIENT_EFFECT_7D_ROLL_RANGE) >> 16;
    if (spawnRoll != 0) return;
    position = *(Vec3_02078d8c *)data_0216244c;
    data_02162658[0] = data_02162658[1] * data_02162658[0] + data_02162658[2];
    xOffset = (s32)(((u64)(u32)(data_02162658[0] >> 32) * FIELD_AMBIENT_EFFECT_7D_OFFSET_RANGE) >> 32) - FIELD_AMBIENT_EFFECT_7D_X_BIAS;
    data_02162658[0] = data_02162658[1] * data_02162658[0] + data_02162658[2];
    zOffset = (s32)(((u64)(u32)(data_02162658[0] >> 32) * FIELD_AMBIENT_EFFECT_7D_OFFSET_RANGE) >> 32) - FIELD_AMBIENT_EFFECT_7D_Z_BIAS;
    position.y = 0; position.x += xOffset; position.z += zOffset; position.z -= FIELD_AMBIENT_EFFECT_7D_Z_SHIFT;
    func_0206e8f0(FIELD_AMBIENT_EFFECT_7D_ID, &position, FIELD_AMBIENT_COPY_POSITION);
}


#pragma push
#pragma optimization_level 3
