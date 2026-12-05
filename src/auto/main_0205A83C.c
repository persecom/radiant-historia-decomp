/* 8 functions from 0x0205A83C to 0x0205B710 (main), found by ds-decomp. */
#include "common.h"
extern void func_0206ea84(s32,u16,s32);
extern void func_020676c4(s32,u16);
extern void func_020de0a8(void *);
extern const s16 gSinCosTable[];
extern s32 data_02162814[],data_02162884[];
void actor_set_anim_state(void *,int,int);
void func_020ddfd0(void *,int);
s32 func_020d9e38(void);
void func_0210d27c(int);
void func_020d0a40(int);

extern u8 *data_02160a74;
extern void func_020bfd78(s32, s32, u32, s32, s32, void *, u16, s32);
extern void func_020da8c0(void *, s32);
extern u8 **data_02160244;
extern u8 *data_02160080;
extern u8 *data_02160a6c;

extern void func_020d90bc(s32);

s32 func_0205a83c(void) {
    /* Check that every batched actor has finished and no flow or AI gate remains. */
    u8 *battleFlow = *data_02160244;
    s32 actionIndex;
    for (actionIndex = 0; actionIndex < *(s8 *)(battleFlow + BATTLE_BATCH_COUNT); actionIndex++) {
        u8 *queuedActor = ((u8 **)(battleFlow + BATTLE_BATCH_ACTIONS))[actionIndex];
        u8 *actor = *(u8 **)queuedActor;
        u8 *action = *(u8 **)(actor + BATTLE_ACTOR_ACTION_CONTEXT);
        if (*(u32 *)(action + BATTLE_ACTION_NEXT_STATE) != 0) {
            return 0;
        }
    }
    {
        u8 *aiState = data_02160080;
        if (*(u16 *)(aiState + BATTLE_AI_UNK_14) == 1) {
            return 0;
        }
        if (*(u16 *)(aiState + BATTLE_AI_UNK_16) != 0) {
            return 0;
        }
    }
    if (*(u8 *)(battleFlow + BATTLE_FLOW_UNK_7A) != 0) {
        return 0;
    }
    return 1;
}

extern void func_02025f84(void *, u16);
extern void func_020263b4(void *, u16);
void func_0205a8c8(void) {
    /* Decrement unpaused status timers and remove expired effects from each enabled actor. */
    u8 *actor = *(u8 **)(data_02160a6c + BATTLE_SCENE_ACTORS_70);

    while (actor != NULL) {
        u8 *unit = *(u8 **)(actor + BATTLE_ACTOR_UNIT);
        if (*(u32 *)(unit + BATTLE_UNIT_STATUS_ENABLED) != 0) {
            u8 *status_list = *(u8 **)(unit + BATTLE_UNIT_STATUS_LIST);
            if (*(u16 *)status_list >= 1) {
                u8 *status = *(u8 **)(status_list + BATTLE_STATUS_LIST_HEAD);
                while (status != NULL) {
                    u8 *next_status = *(u8 **)(status + BATTLE_STATUS_NEXT);
                    switch (*(u16 *)status) {
                    case 0x8c:
                    case 0x8d:
                    case 0x8e:
                    case 0x8f:
                    case 0x90:
                    case 0x91:
                    case 0x92:
                    case 0x93:
                    case 0x94:
                    case 0x95:
                    case 0x96:
                    case 0x97:
                    case BATTLE_STATUS_REGENERATE_HP:
                    case BATTLE_STATUS_REGENERATE_MP:
                    case 0x9a:
                    case 0x9b:
                    case 0x9c:
                    case 0x9d:
                    case 0x9e:
                    case 0x9f:
                    case 0xa0:
                    case 0xa1:
                    case 0xa5:
                    case 0xad:
                    case 0xae:
                        if ((status[BATTLE_STATUS_TIMER_FLAGS] & BATTLE_STATUS_TIMER_PAUSED) == 0) {
                            ((s8 *)status)[BATTLE_STATUS_TURNS]--;
                            if (((s8 *)status)[BATTLE_STATUS_TURNS] <= 0) {
                                func_02025f84(actor, *(u16 *)status);
                            }
                        }
                        break;
                    case 0xa2:
                    case 0xa3:
                    case 0xa4:
                    case 0xa7:
                    case 0xa8:
                    case 0xa9:
                        if ((status[BATTLE_STATUS_TIMER_FLAGS] & BATTLE_STATUS_TIMER_PAUSED) == 0) {
                            ((s8 *)status)[BATTLE_STATUS_TURNS]--;
                            if (((s8 *)status)[BATTLE_STATUS_TURNS] <= 0) {
                                func_020263b4(actor, *(u16 *)status);
                            }
                        }
                        break;
                    }
                    status = next_status;
                }
            }
        }
        actor = *(u8 **)(actor + BATTLE_ACTOR_NEXT_70);
    }
}

extern u8 *data_02160258;
extern void func_020a5ce4(void *);
/* Apply pending DoT/status damage nodes (HP, MP, stored) on a battle actor and trigger hit reaction. */
void actor_apply_dot_effects(u8 *actor) {
    u8 *status = *(u8 **)(actor + 0x128);
    u8 *list;
    u8 *node;
    s32 hit;

    if (actor == NULL) {
        return;
    }
    {
        u8 *stats = *(u8 **)(actor + 0x118);
        if (*(u32 *)(stats + 0x70) == 0) {
            return;
        }
        list = *(u8 **)(stats + 0x60);
        if (*(u16 *)(status + 0x1e) & 0x100) {
            *(u16 *)(status + 0x1e) &= ~0x100;
        }
    }

    if (*(u16 *)list < 1) {
        return;
    }

    hit = 0;
    node = *(u8 **)(list + 4);
    while (node != NULL) {
        u8 *next = *(u8 **)(node + 0x14);
        u8 *stats;
        s32 dmg;

        switch (*(u16 *)node) {
        case 0x85:
            stats = *(u8 **)(actor + 0x118);
            if (*(u8 *)stats == 0) {
                u8 *src = data_02160258;
                u8 *g = *data_02160244;
                *(u32 *)(g + 0x90) = *(u32 *)(src + 0xc);
                *(u32 *)(g + 0x94) = *(u32 *)(src + 0x10);
                *(u32 *)(g + 0x98) = *(u32 *)(src + 0x14);
                (*data_02160244)[0x6d] = (*data_02160244)[0x6c];
                (*data_02160244)[0x6c] = 5;
                (*data_02160244)[0x8d] = 0x32;
                if (*(u16 *)(status + 0x1e) & 0x80) {
                    *(u16 *)(status + 0x1e) &= ~0x80;
                    *(u16 *)(*data_02160244 + 0x3e) += 1;
                }
                dmg = *(s16 *)(node + 4) + *(s16 *)(node + 0xc) / 5;
                *(s32 *)(*(u8 **)(actor + 0x118) + 4) -= dmg;
                if (*(s32 *)(*(u8 **)(actor + 0x118) + 4) <= 1) {
                    *(s32 *)(*(u8 **)(actor + 0x118) + 4) = 1;
                }
                func_020bfd78(0x80, 0x60, 0, 4, dmg, actor, *(u16 *)(actor + 0x90), 2);
                func_0210d27c(0x6b);
                *(u16 *)(data_02160a74 + 0x1e0) |= (u16)(1 << *(u16 *)(actor + 0x90));
                func_020a5ce4(*(void **)(data_02160a74 + 0x78));
                hit = 1;
            } else {
                if (!(*(u32 *)(stats + 0x8c) & 0x1000)) {
                    (*data_02160244)[0x6c] = 6;
                    dmg = *(s16 *)(node + 4) + *(s16 *)(node + 0xc) / 5;
                    *(s32 *)(*(u8 **)(actor + 0x118) + 4) -= dmg;
                    if (*(s32 *)(*(u8 **)(actor + 0x118) + 4) <= 1) {
                        *(s32 *)(*(u8 **)(actor + 0x118) + 4) = 1;
                    }
                    func_020bfd78(0x80, 0x60, 0, 4, dmg, actor, *(u16 *)(actor + 0x90), 2);
                    func_0210d27c(0x6b);
                    hit = 1;
                }
            }
            break;

        case 0x86:
            stats = *(u8 **)(actor + 0x118);
            if (*(u8 *)stats == 0) {
                u8 *src = data_02160258;
                u8 *g = *data_02160244;
                *(u32 *)(g + 0x90) = *(u32 *)(src + 0xc);
                *(u32 *)(g + 0x94) = *(u32 *)(src + 0x10);
                *(u32 *)(g + 0x98) = *(u32 *)(src + 0x14);
                (*data_02160244)[0x6d] = (*data_02160244)[0x6c];
                (*data_02160244)[0x6c] = 5;
                (*data_02160244)[0x8d] = 0x32;
                if (*(u16 *)(status + 0x1e) & 0x80) {
                    *(u16 *)(status + 0x1e) &= ~0x80;
                    *(u16 *)(*data_02160244 + 0x3e) += 1;
                }
                dmg = *(s16 *)(node + 4) + *(s16 *)(node + 0xc) / 5;
                *(s16 *)(*(u8 **)(actor + 0x118) + 0xc) -= (s16)dmg;
                if (*(s16 *)(*(u8 **)(actor + 0x118) + 0xc) <= 0) {
                    *(s16 *)(*(u8 **)(actor + 0x118) + 0xc) = 0;
                }
                func_020bfd78(0x80, 0x60, 0, 2, dmg, actor, *(u16 *)(actor + 0x90), 2);
                func_0210d27c(0x6b);
                *(u16 *)(data_02160a74 + 0x1e0) |= (u16)(1 << *(u16 *)(actor + 0x90));
                func_020a5ce4(*(void **)(data_02160a74 + 0x78));
                hit = 1;
            } else {
                if (!(*(u32 *)(stats + 0x8c) & 0x1000)) {
                    (*data_02160244)[0x6c] = 6;
                    dmg = *(s16 *)(node + 4) + *(s16 *)(node + 0xc) / 5;
                    *(s16 *)(*(u8 **)(actor + 0x118) + 0xc) -= (s16)dmg;
                    if (*(s16 *)(*(u8 **)(actor + 0x118) + 0xc) <= 0) {
                        *(s16 *)(*(u8 **)(actor + 0x118) + 0xc) = 0;
                    }
                    func_020bfd78(0x80, 0x60, 0, 2, dmg, actor, *(u16 *)(actor + 0x90), 2);
                    func_0210d27c(0x6b);
                    hit = 1;
                }
            }
            break;

        case 0x88:
            stats = *(u8 **)(actor + 0x118);
            if (*(u8 *)stats == 0) {
                if (*(u32 *)(stats + 0x8c) & 0x400) {
                    *(u32 *)(stats + 0x8c) &= ~0x400;
                    {
                        u8 *src = data_02160258;
                        u8 *g = *data_02160244;
                        *(u32 *)(g + 0x90) = *(u32 *)(src + 0xc);
                        *(u32 *)(g + 0x94) = *(u32 *)(src + 0x10);
                        *(u32 *)(g + 0x98) = *(u32 *)(src + 0x14);
                    }
                    (*data_02160244)[0x6d] = (*data_02160244)[0x6c];
                    (*data_02160244)[0x6c] = 5;
                    (*data_02160244)[0x8d] = 0x32;
                    if (*(u16 *)(status + 0x1e) & 0x80) {
                        *(u16 *)(status + 0x1e) &= ~0x80;
                        *(u16 *)(*data_02160244 + 0x3e) += 1;
                    }
                    dmg = *(s16 *)(actor + 0x1c4) / 10;
                    *(s16 *)(actor + 0x1c4) = 0;
                    *(s32 *)(*(u8 **)(actor + 0x118) + 4) -= dmg;
                    if (*(s32 *)(*(u8 **)(actor + 0x118) + 4) <= 1) {
                        *(s32 *)(*(u8 **)(actor + 0x118) + 4) = 1;
                    }
                    func_020bfd78(0x80, 0x60, 0, 6, dmg, actor, *(u16 *)(actor + 0x90), 2);
                    func_0210d27c(0x6b);
                    *(u16 *)(data_02160a74 + 0x1e0) |= (u16)(1 << *(u16 *)(actor + 0x90));
                    func_020a5ce4(*(void **)(data_02160a74 + 0x78));
                    hit = 1;
                } else {
                    if (*(u16 *)(status + 0x1e) & 0x80) {
                        *(u16 *)(status + 0x1e) &= ~0x80;
                        *(u16 *)(*data_02160244 + 0x3e) += 1;
                    }
                }
            } else {
                if (!(*(u32 *)(stats + 0x8c) & 0x1000) && (*(u32 *)(stats + 0x8c) & 0x400)) {
                    *(u32 *)(stats + 0x8c) &= ~0x400;
                    (*data_02160244)[0x6c] = 6;
                    dmg = *(s16 *)(actor + 0x1c4) / 10;
                    *(s16 *)(actor + 0x1c4) = 0;
                    *(s32 *)(*(u8 **)(actor + 0x118) + 4) -= dmg;
                    if (*(s32 *)(*(u8 **)(actor + 0x118) + 4) <= 1) {
                        *(s32 *)(*(u8 **)(actor + 0x118) + 4) = 1;
                    }
                    func_020bfd78(0x80, 0x60, 0, 6, dmg, actor, *(u16 *)(actor + 0x90), 2);
                    func_0210d27c(0x6b);
                    hit = 1;
                }
            }
            break;
        }
        node = next;
    }

    if (hit == 0) {
        return;
    }
    *(u16 *)(actor + 0x98) = 8;
    actor[0xa2] |= 4;
    func_020da8c0(actor, 9);
}

/* Advance falling stack levels, landing effects, and actor recovery timers. */
void func_0205b01c(void) {
u8 *actor;
s32 zero=0;
if(((u8 *)data_02160244)[0x10d]==1)return;
actor=*(u8 **)(data_02160a6c+0xb8);
while(actor) {
u8 *fall=*(u8 **)(actor+BATTLE_ACTOR_FALL);
if(fall[BATTLE_FALL_PAUSED]==0) switch(*(u16 *)fall) {
case 3:
if(*(s16 *)(fall+BATTLE_FALL_STACK_LEVEL)*(s16)BATTLE_FALL_STACK_STEP==176){*(u32 *)(fall+BATTLE_FALL_FLAGS)|=4;*(u16 *)fall=7;}break;
case 7:
*(u16 *)fall=2;*(s32 *)(fall+BATTLE_FALL_SPEED)=0x1400;
if(*(u32 *)(fall+BATTLE_FALL_FLAGS)&4){--*(s16 *)(fall+BATTLE_FALL_STACK_LEVEL);if(*(s16 *)(fall+BATTLE_FALL_STACK_LEVEL)<0)*(s16 *)(fall+BATTLE_FALL_STACK_LEVEL)=zero;}else *(s16 *)(fall+BATTLE_FALL_STACK_LEVEL)=zero;
func_0206ea84(107,*(u16 *)(actor+0x90),1);break;
case 2: {
s32 targetHeight;
*(s32 *)(fall+BATTLE_FALL_SPEED)*=2;
*(s32 *)(actor+4)-=*(s32 *)(fall+BATTLE_FALL_SPEED);
if(!(*(u32 *)(fall+BATTLE_FALL_FLAGS)&4))targetHeight=0x20000;
else targetHeight=(*(s16 *)(fall+BATTLE_FALL_STACK_LEVEL)*(s16)BATTLE_FALL_STACK_STEP+32)<<12;
if(*(s32 *)(actor+4)<=targetHeight){
func_020676c4(107,*(u16 *)(actor+0x90));
*(s32 *)(actor+4)=targetHeight;*(s32 *)(fall+BATTLE_FALL_SPEED)=zero;
if(*(s16 *)(fall+BATTLE_FALL_STACK_LEVEL)==0){
*(u16 *)fall=4;*(u32 *)(actor+0x80)|=128;actor[0xa6]=zero;
}else if(*(u32 *)(fall+BATTLE_FALL_FLAGS)&4){*(u32 *)(fall+BATTLE_FALL_FLAGS)&=~4;*(u16 *)fall=3;}
*(s16 *)(fall+BATTLE_FALL_TIMER)=zero;
*(s32 *)(actor+12)=*(s32 *)actor;*(s32 *)(actor+16)=*(s32 *)(actor+4);*(s32 *)(actor+20)=*(s32 *)(actor+8);
}break;}
case 4:
++*(s16 *)(fall+BATTLE_FALL_TIMER);
if(*(s16 *)(fall+BATTLE_FALL_TIMER)==1 && actor && *(u8 **)(actor+0x118))func_0210d27c(128);
if(*(s16 *)(fall+BATTLE_FALL_TIMER)>10){
*(s16 *)(fall+BATTLE_FALL_TIMER)=zero;*(u16 *)fall=zero;
*(s32 *)(actor+36)=*(s32 *)actor;*(s32 *)(actor+40)=*(s32 *)(actor+4);*(s32 *)(actor+44)=*(s32 *)(actor+8);
*(s32 *)(actor+24)=*(s32 *)actor;*(s32 *)(actor+28)=*(s32 *)(actor+4);*(s32 *)(actor+32)=*(s32 *)(actor+8);
func_020de0a8(actor);
}break;
case 5:
*(u16 *)fall=6;*(u32 *)(fall+BATTLE_FALL_FLAGS)&=~64;*(s16 *)(fall+BATTLE_FALL_STACK_LEVEL)=zero;*(u32 *)(actor+0x80)|=128;actor[0xa6]=zero;
case 6:
++*(s16 *)(fall+BATTLE_FALL_TIMER);if(*(s16 *)(fall+BATTLE_FALL_TIMER)==1)func_0210d27c(128);
if(*(s16 *)(fall+BATTLE_FALL_TIMER)>10){*(s16 *)(fall+BATTLE_FALL_TIMER)=zero;*(u16 *)fall=zero;}
break;
}
actor=*(u8 **)(actor+BATTLE_ACTOR_NEXT_FALL);
}
}

/* Restore displaced actors to their grid cells and resolve landing traps after movement ends. */
void func_0205b2ac(void){
 s32 zero=0;
 u8 *actor,*action,*footprintOrUnit;
 u8 *battleFlow=*data_02160244;
 if(battleFlow[BATTLE_RESTORE_PHASE]==0){
 u8 *combatant;
 battleFlow[BATTLE_RESTORE_TRAP_PHASE]=zero;
 for(actor=*(u8 **)(data_02160a6c+BATTLE_SCENE_ACTORS_B8);actor;actor=*(u8 **)(actor+BATTLE_ACTOR_NEXT_B8)){
 action=*(u8 **)(actor+BATTLE_FOOTPRINT_ACTOR_STATE);
 footprintOrUnit=*(u8 **)(action+BATTLE_FOOTPRINT_STATE);
 if(*(s8 *)(footprintOrUnit+3)==-1){footprintOrUnit[3]=zero;func_0202c328(actor,footprintOrUnit[2]);*(s32 *)(action+BATTLE_ACTION_NEXT_STATE)=BATTLE_RESTORE_MOVEMENT;action[0x7c]=zero;}footprintOrUnit[4]=zero;
 }
 battleFlow[BATTLE_RESTORE_PHASE]=1;
 }else if(battleFlow[BATTLE_RESTORE_PHASE]==1){
 u8 movingCount;
 u8 *combatant;
 if(battleFlow[BATTLE_RESTORE_TRAP_PHASE]==1){
 s32 cameraTarget[3];
 func_020d9ea8(8,48);
 cameraTarget[0]=0x230000;cameraTarget[1]=0x30000;cameraTarget[2]=0x200000;
 func_020d907c(cameraTarget);func_020d9090();
 }
 movingCount=0;
 for(combatant=*(u8 **)(data_02160a6c+BATTLE_SCENE_ACTORS_B8);combatant;combatant=*(u8 **)(combatant+BATTLE_ACTOR_NEXT_B8)){
 if(combatant && *(u8 **)(combatant+BATTLE_ACTOR_UNIT_OFFSET)){
 u8 *footprintOrUnit=*(u8 **)(combatant+BATTLE_ACTOR_UNIT_OFFSET);
 if(*(s32 *)(footprintOrUnit+4)>=1 && *(s32 *)(*(u8 **)(combatant+BATTLE_FOOTPRINT_ACTOR_STATE)+BATTLE_ACTION_NEXT_STATE))movingCount++;
 }
 }
 if(movingCount)return;
 if((*data_02160244)[BATTLE_RESTORE_TRAP_PHASE]==1){
 if(!func_020da060(48))return;
 for(combatant=*(u8 **)(data_02160a6c+BATTLE_SCENE_ACTORS_B8);combatant;combatant=*(u8 **)(combatant+BATTLE_ACTOR_NEXT_B8)){
 if(combatant && *(u8 **)(combatant+BATTLE_ACTOR_UNIT_OFFSET))func_02030b7c(combatant,5,511);
 }
 (*data_02160244)[BATTLE_RESTORE_TRAP_PHASE]=2;
 (*data_02160244)[BATTLE_RESTORE_DELAY]=zero;
 }else if((*data_02160244)[BATTLE_RESTORE_TRAP_PHASE]==2){
 (*data_02160244)[BATTLE_RESTORE_DELAY]++;
 if((*data_02160244)[BATTLE_RESTORE_DELAY]>16){(*data_02160244)[BATTLE_RESTORE_DELAY]=zero;(*data_02160244)[BATTLE_RESTORE_TRAP_PHASE]=zero;}
 }else if((*data_02160244)[BATTLE_RESTORE_TRAP_PHASE]==0)*(s32 *)(battleFlow+12)=26;
 }
}

/* Delay one update, then test camera tracking and reset the battle flow timer. */
void func_0205b4e0(void) {
    u8 *battleFlow = *data_02160244;
    if (*(u8 *)(battleFlow + 0x3c) == 0) {
        *(u8 *)(battleFlow + 0x3c) += 1;
        return;
    }
    if (*(u8 *)(battleFlow + 0x3c) == 1) {
        func_020d90bc(1);
        *(u32 *)(battleFlow + BATTLE_FLOW_TIMER) = 0;
    }
}

/* Move enabled actors along the camera direction while fading both screens to black. */
void func_0205b524(void) {
    u8 *battleFlow=*data_02160244;
    if(*(u32 *)(battleFlow+BATTLE_FLOW_TIMER)==0) {
        u8 *actor=*(u8 **)(data_02160a6c+BATTLE_SCENE_ACTORS_AC);
        int runningState=1,updateMode=0;
        while(actor) {
            if(*(u32 *)(*(u8 **)(actor+BATTLE_ACTOR_UNIT)+ACTOR_ANIMATION_UNIT_ENABLED)) {
                actor_set_anim_state(actor,runningState,updateMode);
                func_020ddfd0(actor,runningState);
            }
            actor=*(u8 **)(actor+BATTLE_ACTOR_NEXT_AC);
        }
    } else if(*(u32 *)(battleFlow+BATTLE_FLOW_TIMER)<15) {
        u8 *actor=*(u8 **)(data_02160a6c+BATTLE_SCENE_ACTORS_AC);
        while(actor) {
            if(*(u32 *)(*(u8 **)(actor+BATTLE_ACTOR_UNIT)+ACTOR_ANIMATION_UNIT_ENABLED)) {
                *(s32 *)actor+=((const s16 (*)[2])gSinCosTable)[func_020d9e38()>>4][1]*3;
                *(s32 *)(actor+8)+=gSinCosTable[(func_020d9e38()>>4)*2]*3;
            }
            actor=*(u8 **)(actor+BATTLE_ACTOR_NEXT_AC);
        }
        if(*(u32 *)(battleFlow+BATTLE_FLOW_TIMER)%6==0)func_0210d27c(35);
    } else if(*(u32 *)(battleFlow+BATTLE_FLOW_TIMER)<30) func_020d0a40(12);
    if(*(u32 *)(battleFlow+BATTLE_FLOW_TIMER)>5) {
        data_02162814[0]-=2;
        if(data_02162814[0]<-16)data_02162814[0]=-16;
        data_02162884[0]-=2;
        if(data_02162884[0]<-16)data_02162884[0]=-16;
    }
    (*(u32 *)(battleFlow+BATTLE_FLOW_TIMER))++;
}

void func_0205b6bc(void) {
    /* Clear the scene field once, then advance flow state when the selected actor's action finishes. */
    u8 *battleFlow = *data_02160244;
    if (*(u8 *)(battleFlow + 0x3a) == 0) {
        *(u32 *)(data_02160a6c + 0x100) = 0;
        *(u8 *)(battleFlow + 0x3a) = 1;
    }
    {
        u8 *actor = *(u8 **)(battleFlow + 0x60);
        u8 *action = *(u8 **)(actor + BATTLE_ACTOR_ACTION_CONTEXT);
        if (*(u32 *)(action + BATTLE_ACTION_NEXT_STATE) == 0) {
            *(u32 *)(battleFlow + 0xc) = 0xc;
        }
    }
}

