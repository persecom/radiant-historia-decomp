/* 11 functions from 0x020CFC10 to 0x020D0A40 (main), found by ds-decomp. */
#include "common.h"
extern u8 *data_02160a6c;
extern const s16 gSinCosTable[];
extern s32 func_020d9e38(void);

extern void func_0210c5dc(void *);
extern s32 data_02155c3c;
extern u8 *data_02160244;
extern u8 *data_02160a74;
extern void *func_0210c594(s32, s32);
extern void linked_list_remove(void *, void *);
extern s32 func_0202bd60(u8, u8);
extern void func_0202bfa8(void *, u8);
extern void func_02030b7c(void *, s32, s32);
extern void actor_set_anim_state(void *, s32, s32);
extern void func_0202bd08(void *);
extern void func_0210da14(void *);
extern void func_0210dba0(void *);
extern void func_020cf5bc(void *);
extern void func_02031d2c(void);
void *func_0202c5a0(void *);
extern u8 *data_021601e8;
/* Advance the battle intro camera, actor formation and presentation, returning true when complete. */
s32 func_020cfc10(u8 *introState) {
    s32 zero=0;
    u8 *actor;
    s32 *homePosition;
    s32 formationOffset;
    if(*(u16 *)(introState+BATTLE_INTRO_MODE_OFFSET)!=1)return zero;
    switch(*(u16 *)(introState+BATTLE_INTRO_PHASE_OFFSET)) {
        case BATTLE_INTRO_GATHER:
        if(++*(s32 *)(introState+BATTLE_INTRO_FRAME_OFFSET)>10) {
            *(u16 *)(introState+BATTLE_INTRO_PHASE_OFFSET)=1;
            *(s32 *)(introState+BATTLE_INTRO_FRAME_OFFSET)=10;
        }
        *(s32 *)(introState+BATTLE_INTRO_CAMERA_OFFSET)=(*(s32 *)(introState+BATTLE_INTRO_FRAME_OFFSET)*82/10+430)<<12;
        *(s32 *)(introState+0x18)=0x30000;
        *(s32 *)(introState+0x1c)=0x200000;
        func_020d907c(introState+BATTLE_INTRO_CAMERA_OFFSET);
        func_020d9090();
        for(actor=*(u8 **)(data_02160a6c+0xac);actor;actor=*(u8 **)(actor+0x16c)) {
            homePosition=func_0202c5a0(actor);
            formationOffset=162-*(s32 *)(introState+BATTLE_INTRO_FRAME_OFFSET)*162/10;
            {
                s32 cameraCosine=((const s16 (*)[2])gSinCosTable)[func_020d9e38()>>4][1];
                formationOffset=-formationOffset;
                *(s32 *)actor=homePosition[0]-formationOffset*cameraCosine;
            }
            *(s32 *)(actor+4)=homePosition[1];
            *(s32 *)(actor+8)=homePosition[2]-gSinCosTable[(func_020d9e38()>>4)*2]*formationOffset;
        }
        if(*(u16 *)(introState+BATTLE_INTRO_PHASE_OFFSET)!=0)*(s32 *)(introState+BATTLE_INTRO_FRAME_OFFSET)=zero;
        break;
        case BATTLE_INTRO_ANIMATE:
        if(!(*(u32 *)introState&1)) {
            *(u32 *)introState|=1;
            for(actor=*(u8 **)(data_02160a6c+0xac);actor;actor=*(u8 **)(actor+0x16c))actor_set_anim_state(actor,8,zero);
        }
        if(!(*(u32 *)introState&2)) {
            *(u32 *)introState|=2;
            for(actor=*(u8 **)(data_02160a6c+0xb8);actor;actor=*(u8 **)(actor+0x174)) {
                *(u32 *)(actor+0x80)|=0x4000;
                if(func_020d0200(actor))*(s32 *)(actor+0xf8)=1;
            }
        }
        if(++*(s32 *)(introState+BATTLE_INTRO_FRAME_OFFSET)>10){
            *(s32 *)(introState+BATTLE_INTRO_FRAME_OFFSET)=zero;
            *(u16 *)(introState+BATTLE_INTRO_PHASE_OFFSET)=2;
        }
        break;
        case BATTLE_INTRO_PRESENT: {
            u8 *presentation=*(u8 **)(data_021601e8+0x14);
            if(!(*(u32 *)introState&4)) {
                *(u32 *)introState|=4;
                *(u32 *)(presentation+0x108)|=16;
                *(s32 *)(presentation+0x104)=1;
                *(s32 *)(*(u8 **)(presentation+8)+0x4c)=0x2bd000;
                *(s32 *)(*(u8 **)(presentation+8)+0x44)=0x4a000;
                *(s32 *)(*(u8 **)(presentation+8)+0x48)=0x7000;
                func_020bb294(presentation,2);
                func_020a8810(*(u8 **)(presentation+8),22);
                func_020a994c(presentation+0x80);
                func_020a98ac(presentation+0x80);
                func_020a98f4(presentation+0x80);
            }
            if(++*(s32 *)(introState+BATTLE_INTRO_FRAME_OFFSET)>=20){
                *(u32 *)(presentation+0x108)&=~16;
                func_020a994c(presentation+0x80);
                *(s32 *)(introState+BATTLE_INTRO_FRAME_OFFSET)=zero;
                *(u16 *)(introState+BATTLE_INTRO_PHASE_OFFSET)=3;
            }
            break;
        }
        case BATTLE_INTRO_CAMERA_OUT: {
            s16 cameraFrame=++*(s32 *)(introState+BATTLE_INTRO_FRAME_OFFSET);
            if(cameraFrame>10)cameraFrame=10;
            *(s32 *)(introState+BATTLE_INTRO_CAMERA_OFFSET)=(cameraFrame*80/10+512)<<12;
            *(s32 *)(introState+0x18)=0x30000;
            *(s32 *)(introState+0x1c)=0x200000;
            func_020d907c(introState+BATTLE_INTRO_CAMERA_OFFSET);
            func_020d9090();
            if(*(s32 *)(introState+BATTLE_INTRO_FRAME_OFFSET)>16){
                *(s32 *)(introState+BATTLE_INTRO_FRAME_OFFSET)=zero;
                *(u16 *)(introState+BATTLE_INTRO_PHASE_OFFSET)=4;
            }
            break;
        }
        case BATTLE_INTRO_FINISH:
        if(!(*(u32 *)introState&8)){
            *(u32 *)introState|=8;
            for(actor=*(u8 **)(data_02160a6c+0xb8);actor;actor=*(u8 **)(actor+0x174)){
                *(u32 *)(actor+0x80)&=~0x4000;
                if(func_020d0200(actor)){
                    *(s32 *)(actor+0xf8)=zero;
                    func_020ddfd0(actor,zero);
                }
            }
        }
        if(++*(s32 *)(introState+BATTLE_INTRO_FRAME_OFFSET)>=20)func_020e26f0(7,0,999);
        if(*(s32 *)(introState+BATTLE_INTRO_FRAME_OFFSET)>25){
            *(s32 *)(introState+BATTLE_INTRO_FRAME_OFFSET)=25;
            return 1;
        }
        break;
    }
    return 0;
}

s32 func_020d0000(u8 *entranceState) {
    /* Drop the formation into place, start its animations, and pull the camera back. */
    u8 *state = entranceState;
    s32 zero = 0;
    u8 *actor;
    s32 *homePosition;
    s32 formationOffset;
    if (*(u16 *)(state + BATTLE_INTRO_MODE_OFFSET) != 0) return zero;
    {
        *(s32 *)(state + BATTLE_ENTRANCE_HEIGHT) -= *(s32 *)(state + BATTLE_ENTRANCE_FALL_SPEED);
        *(s32 *)(state + BATTLE_ENTRANCE_FALL_SPEED) += BATTLE_ENTRANCE_GRAVITY;
        if (*(s32 *)(state + BATTLE_ENTRANCE_HEIGHT) < 0) *(s32 *)(state + BATTLE_ENTRANCE_HEIGHT) = zero;
    }
    if (!(*(u32 *)state & 1)) {
        for (actor = *(u8 **)(data_02160a6c + 0xac); actor; actor = *(u8 **)(actor + BATTLE_ACTOR_NEXT_AC)) {
            homePosition = func_0202c5a0(actor);
            formationOffset = 90 - *(s32 *)(state + BATTLE_INTRO_FRAME_OFFSET) * 90 / 20;
            { s32 cameraCosine = ((const s16 (*)[2])gSinCosTable)[func_020d9e38() >> 4][1];
            formationOffset = -formationOffset;
            *(s32 *)actor = homePosition[0] - formationOffset * cameraCosine; }
            *(s32 *)(actor + 4) = homePosition[1] + *(s32 *)(state + BATTLE_ENTRANCE_HEIGHT);
            *(s32 *)(actor + 8) = homePosition[2] - gSinCosTable[(func_020d9e38() >> 4) * 2] * formationOffset;
        }
    }
    if (++*(s32 *)(state + BATTLE_INTRO_FRAME_OFFSET) > 20) {
        *(s32 *)(data_02160a6c + 0x100) = 1;
        if (!(*(u32 *)state & 1)) {
            *(u32 *)state |= 1;
            for (actor = *(u8 **)(data_02160a6c + 0xac); actor; actor = *(u8 **)(actor + BATTLE_ACTOR_NEXT_AC))
                actor_set_anim_state(actor, 8, zero);
        }
    }
    if (*(u32 *)state & 1) {
        s16 cameraFrame = *(s32 *)(state + BATTLE_INTRO_FRAME_OFFSET);
        if (cameraFrame > 30) cameraFrame = 30;
        *(s32 *)(state + BATTLE_INTRO_CAMERA_OFFSET) = (cameraFrame * 160 / 30 + 430) << 12;
        *(s32 *)(state + 0x18) = 0x30000;
        *(s32 *)(state + 0x1c) = 0x200000;
        func_020d907c(state + BATTLE_INTRO_CAMERA_OFFSET);
        func_020d9090();
    }
    if (*(s32 *)(state + BATTLE_INTRO_FRAME_OFFSET) >= 45) func_020e26f0(7, 0, 999);
    if (*(s32 *)(state + BATTLE_INTRO_FRAME_OFFSET) > 50) {
        *(s32 *)(state + BATTLE_INTRO_FRAME_OFFSET) = 50;
        return 1;
    }
    return 0;
}

/* Exclude special actor IDs from the standard battle presentation handling. */
s32 func_020d0200(u8 *actor) {
    switch(*(u16 *)(actor+0x8e)) {
    case 391:
    case 392:
    case 393:
    case 394:
    case 395:
    case 401:
    case 402:
    case 403:
    case 404:
    case 405:
    case 411:
    case 412:
    case 413:
    case 414:
    case 415:
    case 421:
    case 422:
    case 423:
    case 424:
    case 425:
    case 426:
    case 451:
    case 452:
    case 453:
    case 454:
    case 461:
    case 462:
    case 463:
    case 464:
    case 471:
    case 481:
    case 491:
    case 501:
    case 511:
    case 521:
    case 531:
    case 541:
    case 542:
    case 543:
    case 661:
        return 0;
    default:
        return 1;
    }
}

extern void func_020d0a40(s32);
extern void func_021167ac(void *, s32);
extern void func_020d3cec(void);
extern void *func_0202bc44(u8);
extern void *func_020d0808(void);
extern void func_021167f0(void *, void *);
extern void func_0210d9e4(void *);
extern void func_0210db70(void *);
extern void func_02031c64(void);
extern void func_0202bab8(void);
extern void func_020d0d1c(void);
extern void func_020d4200(void);
extern void func_020d30d4(void);
extern void func_020d28e4(void);
/* Allocate battle flow, grid cells, lists, and update/draw task records. */
void func_020d0418(void) {
    u8 *work;
    s32 index;

    if (data_02160244 != NULL) {
        return;
    }

    data_02160244 = (u8 *)func_0210c594(BATTLE_MANAGER_SIZE, data_02155c3c);

    work = (u8 *)func_0210c594(BATTLE_MANAGER_FLOW_SIZE, data_02155c3c);
    *(s32 *)(work + 0x4) = 0;
    *(u16 *)(work + 0x8) = 0;
    *(s32 *)(work + 0xc) = 0;
    *(u8 *)(work + 0x3a) = 0;
    *(u8 *)(work + 0x3b) = 0;
    *(s32 *)(work + 0x64) = 0;
    *(s32 *)(work + 0x68) = 0;
    for (index = 0; index < 10; index++) {
        *(s32 *)(work + 0x10 + index * 4) = 0;
    }
    *(s32 *)(work + 0x5c) = 0;
    *(void **)data_02160244 = work;

    func_020d0a40(0x18);

    work = (u8 *)func_0210c594(0x18, data_02155c3c);
    *(u8 *)(work + 0x12) = 0;
    *(u16 *)(work + 0x2) = 0;
    *(u16 *)(work + 0x4) = 0;
    *(s32 *)(work + 0x14) = 0;
    *(void **)(data_02160244 + BATTLE_MANAGER_INTRO) = work;

    func_021167ac(data_02160244 + BATTLE_MANAGER_EFFECT_LIST, 0xc);
    func_020d3cec();
    func_021167ac(data_02160244 + BATTLE_MANAGER_LIST_12C, 0x10);

    for (index = 0; index < BATTLE_MANAGER_GRID_COUNT; index++) {
        ((void **)(data_02160244 + BATTLE_MANAGER_GRID))[index] = func_0202bc44((u8)index);
    }

    func_021167ac(data_02160244 + BATTLE_MANAGER_LIST_160, 4);
    *(void **)(data_02160244 + 0xfc) = func_020d0808();
    *(void **)(data_02160244 + 0x100) = func_020d0808();
    func_021167ac(data_02160244 + 0x44, 8);
    func_021167ac(data_02160244 + 0x50, 0x10);
    func_021167ac(data_02160244 + BATTLE_MANAGER_PARTY_LIST, 8);

    for (index = 0; index < BATTLE_MANAGER_PARTY_COUNT; index++) {
        work = (u8 *)func_0210c594(0x10, data_02155c3c);
        *(u8 *)(work + 6) = index;
        func_021167f0(data_02160244 + BATTLE_MANAGER_PARTY_LIST, work);
    }

    *(void **)(data_02160244 + BATTLE_MANAGER_FLOW_TASK) = (void *)func_020d0d1c;
    *(s32 *)(data_02160244 + 0x88) = 0x3f1;
    func_0210d9e4(data_02160244 + BATTLE_MANAGER_FLOW_TASK);

    *(void **)(data_02160244 + BATTLE_MANAGER_ACTOR_TASK) = (void *)func_020d4200;
    *(s32 *)(data_02160244 + 0x9c) = 0x3f2;
    func_0210d9e4(data_02160244 + BATTLE_MANAGER_ACTOR_TASK);

    *(void **)(data_02160244 + BATTLE_MANAGER_REMOVE_TASK) = (void *)func_020d30d4;
    *(s32 *)(data_02160244 + 0xd8) = 0x3f9;
    func_0210d9e4(data_02160244 + BATTLE_MANAGER_REMOVE_TASK);

    *(void **)(data_02160244 + BATTLE_MANAGER_DRAW_TASK) = (void *)func_020d28e4;
    *(s32 *)(data_02160244 + 0xb0) = 0x3e9;
    func_0210db70(data_02160244 + BATTLE_MANAGER_DRAW_TASK);

    *(s32 *)(data_02160244 + 0xf0) = 0;
    func_02031c64();
    func_0202bab8();

    work = (u8 *)func_0210c594(0x40, data_02155c3c);
    *(void **)(data_02160244 + 0x148) = work;
    *(u8 *)(work + 0x0) = 9;
    *(u16 *)(work + 0x18) = 0x60;
    *(u16 *)(work + 0x20) = 999;
}

void func_020d069c(void) {
    extern void func_020d0838(void);
    extern void func_020d0884(void);
    extern void func_020d0824(void *);
    s32 slot_index;
    /* Release battle manager allocations, grid cells, lists and tasks, then tear down the scene. */
    if (!data_02160244) return;
#define BATTLE_MANAGER_POINTER(offset) (*(void **)(data_02160244 + (offset)))
    if (BATTLE_MANAGER_POINTER(0)) {
        func_0210c5dc(BATTLE_MANAGER_POINTER(0));
        BATTLE_MANAGER_POINTER(0) = NULL;
    }
    if (BATTLE_MANAGER_POINTER(BATTLE_MANAGER_INTRO)) {
        func_0210c5dc(BATTLE_MANAGER_POINTER(BATTLE_MANAGER_INTRO));
        BATTLE_MANAGER_POINTER(BATTLE_MANAGER_INTRO) = NULL;
    }
    for (slot_index = 0; slot_index < BATTLE_MANAGER_PARTY_COUNT; slot_index++) {
        if (*(void **)(data_02160244 + slot_index * 4 + 0x60)) {
            func_0210c5dc(*(void **)(data_02160244 + slot_index * 4 + 0x60));
            *(void **)(data_02160244 + slot_index * 4 + 0x60) = NULL;
        }
    }
    for (slot_index = 0; slot_index < BATTLE_MANAGER_GRID_COUNT; slot_index++)
        func_0202bd08(*(void **)(data_02160244 + slot_index * 4 + BATTLE_MANAGER_GRID));
    func_020d0838();
    func_020d0884();
    func_020d0824(BATTLE_MANAGER_POINTER(0xfc));
    func_020d0824(BATTLE_MANAGER_POINTER(0x100));
    func_0210da14(data_02160244 + BATTLE_MANAGER_FLOW_TASK);
    func_0210da14(data_02160244 + BATTLE_MANAGER_ACTOR_TASK);
    func_0210da14(data_02160244 + BATTLE_MANAGER_REMOVE_TASK);
    func_0210dba0(data_02160244 + BATTLE_MANAGER_DRAW_TASK);
    if (BATTLE_MANAGER_POINTER(0x104)) {
        func_020cf5bc(BATTLE_MANAGER_POINTER(0x104));
        BATTLE_MANAGER_POINTER(0x104) = NULL;
    }
    if (BATTLE_MANAGER_POINTER(0x13c))
        func_0210c5dc(BATTLE_MANAGER_POINTER(0x13c));
    BATTLE_MANAGER_POINTER(0x13c) = NULL;
    if (BATTLE_MANAGER_POINTER(0x148)) {
        func_0210c5dc(BATTLE_MANAGER_POINTER(0x148));
        BATTLE_MANAGER_POINTER(0x148) = NULL;
    }
    BATTLE_MANAGER_POINTER(0x148) = NULL;
    if (data_02160244) {
        func_0210c5dc(data_02160244);
        data_02160244 = NULL;
    }
    func_02031d2c();
#undef BATTLE_MANAGER_POINTER
}

void *func_020d0808(void) {
    return func_0210c594(4, data_02155c3c);
}

void func_020d0824(void *arg0) {
    if (arg0 != NULL) {
        func_0210c5dc(arg0);
    }
}

void func_020d0838(void) {
    /* Unlink and free all entries in the battle manager's party list. */
    void *partyEntry;
    while ((partyEntry = *(void **)(data_02160244 + BATTLE_MANAGER_PARTY_LIST)) != NULL) {
        linked_list_remove(data_02160244 + BATTLE_MANAGER_PARTY_LIST, partyEntry);
        if (partyEntry != NULL) {
            func_0210c5dc(partyEntry);
        }
    }
}

void func_020d0884(void) {
    /* Unlink and free all entries in the battle manager's list at offset 0x160. */
    void *entry;
    while ((entry = *(void **)(data_02160244 + BATTLE_MANAGER_LIST_160)) != NULL) {
        linked_list_remove(data_02160244 + BATTLE_MANAGER_LIST_160, entry);
        if (entry != NULL) {
            func_0210c5dc(entry);
        }
    }
}

void func_020d09d8(u8 *);
/* Place both battle formations, raising the first formation behind its grid positions. */
void func_020d08d0(void) {
    u8 *actor;
    *(s32 *)(data_02160a6c + 0x100) = 0;
    data_02160a6c[0x104] = 16;
    for (actor = *(u8 **)(data_02160a6c + BATTLE_SCENE_ACTORS_AC); actor; actor = *(u8 **)(actor + BATTLE_ACTOR_NEXT_AC)) {
        u8 *battleAction;
        u16 formationIndex = *(u16 *)(actor + 0x90);
        battleAction = *(u8 **)(actor + BATTLE_ACTOR_ACTION_CONTEXT);
        *(s32 *)(battleAction + 0x54) = func_0202bd60(formationIndex + 9U, 0);
        func_0202bfa8(actor, formationIndex + 9);
        actor_set_anim_state(actor, 1, 0);
        *(s32 *)(actor) = *(s32 *)(actor) - ((const s16 (*)[2])gSinCosTable)[func_020d9e38() >> 4][1] * -90;
        *(s32 *)(actor + 4) += 0x1a000;
        *(s32 *)(actor + 8) = *(s32 *)(actor + 8) - gSinCosTable[(func_020d9e38() >> 4) * 2] * -90;
    }
    for (actor = *(u8 **)(data_02160a6c + BATTLE_SCENE_ACTORS_B8); actor; actor = *(u8 **)(actor + BATTLE_ACTOR_NEXT_B8)) func_020d09d8(actor);
}

void func_020d09d8(u8 *actor) {
    /* Create the actor's grid footprint, place it, apply entry traps, and select idle animation. */
    u8 *action = *(u8 **)(actor + BATTLE_ACTOR_ACTION_CONTEXT);
    *(s32 *)(action + BATTLE_FOOTPRINT_STATE) = func_0202bd60(*(u8 *)(actor + 0x1a0), *(u8 *)(*(u8 **)(actor + BATTLE_ACTOR_UNIT) + 0x54));
    func_0202bfa8(actor, *(u8 *)(actor + 0x1a0));
    if (*(u8 *)(data_02160a74 + 0x1e3) != 1) {
        func_02030b7c(actor, 1, 0x1ff);
    }
    actor_set_anim_state(actor, 0, 0);
}

