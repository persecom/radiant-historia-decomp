/* 14 functions from 0x020E4A78 to 0x020E5968 (main), found by ds-decomp. */
#include "common.h"
#include "battle_command.h"
#include "field_save_snapshot.h"
extern int func_02030844(u8);
extern u8 *func_02023100(void *);
extern int func_020230c8(void *, int);
extern int func_0202c658(void *);

extern u32 data_02160a74[];
extern u8 **data_021600c8;
extern s32 func_02022068(u32);
extern void *data_02160a6c;

u8 func_020e55d8();
s32 func_02064cb8(void *, s32);
s32 func_020bd490(s32, s32);
u8 *func_02021f10(s32);
s32 func_02032c80(void *, s32);
void func_0202eac4(s32, u16);
s32 func_02065c44(void *);
u32 func_020deaf0(void *, u8, s32);
void *func_0202c820(u8);
void *func_0202c920(u8);

typedef struct {
    u8 unk0;
    u8 pad1;
    s8 unk2;
    s8 unk3;
    u8 unk4;
    u8 unk5;
    u8 pad6[3];
    u8 unk9;
} Node_020e4a78;

static inline void func_020e4a78_set(Node_020e4a78 *p) {
    u8 v = p->unk9;
    p->unk5 = 2;
    if (v == 2) {
        p->unk5 = 3;
    }
    p->unk4 = 0;
}

/* Set the cursor's allowed rows for its target side, preserving group selections. */
void func_020e4a78(BattleTargetCursorBounds *cursor) {
    if (cursor->flags & TARGET_GROUP_SELECTION) return;
    if (cursor->side == TARGET_GRID_SIDE || cursor->side == TARGET_OTHER_SIDE) {
        cursor->lastRow = 2;
        if (cursor->side == TARGET_OTHER_SIDE) cursor->lastRow = 3;
        cursor->firstRow = 0;
        return;
    }
    if (cursor->side == TARGET_PARTY_SIDE) {
        cursor->lastRow = 3;
        cursor->firstRow = 3;
        cursor->row = 3;
    }
}

s16 func_020e4ad4(void) {
    /* Convert the active target cursor position to an enemy-grid or party cell index. */
    s16 cellIndex = -1;
    u8 *cursor = *(u8 **)((u8 *)data_02160a74[0] + BATTLE_TARGET_CURSOR);
    if (*cursor & BATTLE_TARGET_CURSOR_DISABLED) {
        return cellIndex;
    }
    if (*(cursor + BATTLE_TARGET_CURSOR_MODE) == 0) {
        return (s16)(3 * (2 - *(s8 *)(cursor + BATTLE_TARGET_CURSOR_X)) + (2 - *(s8 *)(cursor + BATTLE_TARGET_CURSOR_Y)));
    }
    if (*(cursor + BATTLE_TARGET_CURSOR_MODE) == 1) {
        return (s16)(*(s8 *)(cursor + BATTLE_TARGET_CURSOR_Y) + 9);
    }
    if (*(cursor + BATTLE_TARGET_CURSOR_MODE) == 2) {
        s8 column = *(s8 *)(cursor + BATTLE_TARGET_CURSOR_X);
        if (column <= 2) {
            return (s16)(3 * (2 - column) + (2 - *(s8 *)(cursor + BATTLE_TARGET_CURSOR_Y)));
        }
        if (column == 3) {
            cellIndex = (s16)(*(s8 *)(cursor + BATTLE_TARGET_CURSOR_Y) + 8);
        }
    }
    return cellIndex;
}

/* Return the selected skill's target pattern, defaulting to a single target. */
u8 func_020e4b88(void) {
    u8 *selectedSkill = *(u8 **)((u8 *)data_02160a74[0] + BATTLE_UI_SELECTED_SKILL);
    if (selectedSkill != NULL) {
        return *(u8 *)(selectedSkill + BATTLE_SKILL_TARGET_PATTERN);
    }
    return BATTLE_TARGET_PATTERN_SINGLE;
}

u16 func_020e4ba8(void) {
    /* Return the selected action's target-cell mask, defaulting to the first cell. */
    u8 *selectedAction = *(u8 **)((u8 *)data_02160a74[0] + BATTLE_COMMAND_SELECTED_ACTION);
    if (selectedAction != NULL) {
        return *(u16 *)(selectedAction + BATTLE_SELECTED_ACTION_TARGET_MASK);
    }
    return 1;
}

/* Advance the target cursor pulse between zero and 31, reversing at each endpoint. */
void func_020e4bc8(void) {
    u8 *cursor = *(u8 **)((u8 *)data_02160a74[0] + BATTLE_TARGET_CURSOR);
    if (*(s16 *)(cursor + BATTLE_TARGET_CURSOR_PULSE_DIRECTION) == 0) {
        *(s16 *)(cursor + BATTLE_TARGET_CURSOR_PULSE) += 1;
        if (*(s16 *)(cursor + BATTLE_TARGET_CURSOR_PULSE) > BATTLE_TARGET_CURSOR_PULSE_MAX) {
            *(s16 *)(cursor + BATTLE_TARGET_CURSOR_PULSE) = BATTLE_TARGET_CURSOR_PULSE_MAX;
            *(s16 *)(cursor + BATTLE_TARGET_CURSOR_PULSE_DIRECTION) = 1;
        }
    } else if (*(s16 *)(cursor + BATTLE_TARGET_CURSOR_PULSE_DIRECTION) == 1) {
        *(s16 *)(cursor + BATTLE_TARGET_CURSOR_PULSE) -= 1;
        if (*(s16 *)(cursor + BATTLE_TARGET_CURSOR_PULSE) < 0) {
            *(s16 *)(cursor + BATTLE_TARGET_CURSOR_PULSE) = 0;
            *(s16 *)(cursor + BATTLE_TARGET_CURSOR_PULSE_DIRECTION) = 0;
        }
    }
}

void func_020e4c38(void) {
    /* Clear target highlighting on every actor and its multipart companions. */
    u8 *actor = *(u8 **)((u8 *)data_02160a6c + 0x70);
    while (actor != NULL) {
        *(u32 *)(actor + ACTOR_FLAGS_OFFSET) &= ~ACTOR_FLAG_1000;
        func_0202eac4(1, *(u16 *)(actor + 0x8e));
        actor = *(u8 **)(actor + BATTLE_ACTOR_NEXT_70);
    }
}

void func_020e4c80(void *skill, s32 targetCell) {
    /* Clear prior target flags and mark this skill's affected actors and companion parts. */
    func_020e4c38();
    if (*((u8 *)skill + 7) == 8) {
        return;
    }
    if (func_02065c44(skill) != 0) {
        u32 targetMask = func_020deaf0(skill, (u8)targetCell, 1);
        u16 cell;
        for (cell = 0; cell < 9; cell++) {
            if (targetMask & (1 << cell)) {
                u8 *actor = func_0202c820((u8)cell);
                if (actor != NULL) {
                    *(u32 *)(actor + ACTOR_FLAGS_OFFSET) |= ACTOR_FLAG_1000;
                    func_0202eac4(0, *(u16 *)(actor + 0x8e));
                }
            }
        }
    } else {
        u8 *actor = func_0202c920((u8)targetCell);
        if (actor != NULL) {
            *(u32 *)(actor + ACTOR_FLAGS_OFFSET) |= ACTOR_FLAG_1000;
            func_0202eac4(0, *(u16 *)(actor + 0x8e));
        }
    }
}

s32 func_020e4d40(void) {
    s32 one=1,zero=0;
    u8 *cursor;
    u8 *g=(u8 *)data_02160a74[0];
    u8 *state=**(u8 ***)(g+0xa0);
    cursor=*(u8 **)(g+0xb8);
    u8 *actor=*(u8 **)state;
    u8 *action=*(u8 **)(state+8);
    u8 *target;
    s32 index;
    u8 *node;
    s16 count;
    if(!(*(u16 *)(g+0x1ba)&2)) return zero;
    if(*cursor&2) {
        s32 found=zero;
        s32 bit=one;
        u32 mask;
        s16 i;
        *(u16 *)(state+0x50)=found;
        index=func_020e4ad4();
        mask=func_020deaf0(action,(u8)index,bit);
        for(i=0;i<9;i++) {
            s32 flag=bit<<i;
            if((mask&flag) && !func_0202c820((u8)i) && !func_02030844((u8)i)) {
                found=bit;
                *(u16 *)(state+0x50)|=(u16)flag;
            }
        }
        if(found) {state[0x43]=index;*(u32 *)(state+4)=zero;return 1;}
        return 0;
    }
    if(!(*cursor&1)) {
        index=func_020e4ad4();
        target=func_0202c920((u8)index);
        if(g[0x1c8]!=0 && index!=g[0x1c8]-1) target=(u8 *)zero;
        if(target && **(u8 **)(target+0x118)==0) {
            if(action[0]==5 || action[0]==2 || action[0]==6) {
                u8 *effect=func_02023100(*(void **)(action+0x2c));
                if(effect) {
                switch(*(u16 *)effect) {
 case 103:break;
case 104:break;
case 106:break;
case 108:break;
case 110:break;
case 111:break;
case 112:break;
case 113:break;
case 114:break;
case 115:break;
case 116:break;
case 117:break;
case 118:break;
case 119:break;
case 120:break;
case 121:break;
case 122:break;
case 123:break;
case 124:break;
case 125:break;
case 126:break;
case 127:break;
case 128:break;
                case 0x65:case 0x1f5:
                    if(target && *(s32 *)(*(u8 **)(target+0x118)+4)==*(s32 *)(*(u8 **)(target+0x118)+8)) target=0;
                    break;
                case 0x66:case 0x1f6:
                    if(target && *(s16 *)(*(u8 **)(target+0x118)+12)==*(s16 *)(*(u8 **)(target+0x118)+14)) target=0;
                    break;
                case 0x6d:case 0x1f7:
                    if(*(u32 *)(*(u8 **)(target+0x118)+0x70))target=0;
                    break;
                case 505:
 if(!*(u32 *)(*(u8 **)(target+0x118)+0x70))target=0;
 if(target && !(*(u32 *)(*(u8 **)(target+0x118)+0x78)&1))target=0;
 break;
case 506:
 if(!*(u32 *)(*(u8 **)(target+0x118)+0x70))target=0;
 if(target && !(*(u32 *)(*(u8 **)(target+0x118)+0x78)&2))target=0;
 break;
case 507:
 if(!*(u32 *)(*(u8 **)(target+0x118)+0x70))target=0;
 if(target && !(*(u32 *)(*(u8 **)(target+0x118)+0x78)&4))target=0;
 break;
case 508:
 if(!*(u32 *)(*(u8 **)(target+0x118)+0x70))target=0;
 if(target && !(*(u32 *)(*(u8 **)(target+0x118)+0x78)&8))target=0;
 break;
case 509:
 if(!*(u32 *)(*(u8 **)(target+0x118)+0x70))target=0;
 if(target && !(*(u32 *)(*(u8 **)(target+0x118)+0x78)&16))target=0;
 break;
case 510:
 if(!*(u32 *)(*(u8 **)(target+0x118)+0x70))target=0;
 if(target && !(*(u32 *)(*(u8 **)(target+0x118)+0x78)&32))target=0;
 break;
                case 0x69:
                    if(target && target==actor) target=0;
                    if(target && *(s16 *)(*(u8 **)(target+0x118)+0x5a)==100)target=0;
                    break;
                case 0x6b:case 0x1f8:
                    if(!*(u32 *)(*(u8 **)(target+0x118)+0x70))target=0;
                    if(target && !(*(u32 *)(*(u8 **)(target+0x118)+0x78)&0x45553f))target=0;
                    break;
                }
                } else return 0;
            } else {
                s32 effect=func_020230c8(*(void **)(action+0x2c),0x6d);
                if(effect && *(u32 *)(*(u8 **)(target+0x118)+0x70))target=0;
                else if(!effect && !*(u32 *)(*(u8 **)(target+0x118)+0x70))target=0;
            }
        }
        if(target) {
            u8 *info;
            *(u8 **)(state+4)=target;
            if((u8)(action[6]+0xf3)<=3) {
                action[0x3b]=index;
                if(action[6]==14) {
 s32 pos=func_0202c658(target);
 if(index/3==pos/3)state[0x4e]=zero;else state[0x4e]=one;
 } else if(action[6]==13) {
                    s32 pos=func_0202c658(target);
                    if(index%3==pos%3)state[0x4e]=zero;else state[0x4e]=1;
                } else if(action[6]==15) {
                    {s32 pos=func_0202c658(target);
                    if(index/3==pos/3)state[0x4e]=zero;else state[0x4e]=one;}
                } else if(action[6]==16)state[0x4e]=func_0202c658(target);
            }
            info=*(u8 **)(*(u8 **)(target+0x128)+0x54);
            state[0x12]=zero;
            switch(*(s8 *)(info+1)) {
            case 1:
                if(*(s8 *)info!=*(s8 *)(cursor+10))state[0x12]=one;
                if(index==func_0202c658(target))state[0x44]=zero;else state[0x44]=one;
                break;
            case 2:
                if(*(s8 *)info!=*(s8 *)(cursor+10))state[0x12]=2;
                if(index==func_0202c658(target))state[0x44]=zero;else *(s8 *)(state+0x44)=-3;
                break;
            case 3: {
                s32 pos;
                if(*(s8 *)info!=*(s8 *)(cursor+10))state[0x12]=3;
                pos=func_0202c658(target);
                if(index==pos)state[0x44]=zero;else state[0x44]=index-pos;
                break;
            }
            case 4:
                if(*(s8 *)info!=*(s8 *)(cursor+10))state[0x12]=4;
                break;
            case 0:state[0x44]=zero;break;
            }
            return 1;
        }
        return 0;
    }
    *(u32 *)(state+4)=zero;
    zero=one;
    if(action[0]==5 || action[0]==2) {
        u8 *effect=func_02023100(*(void **)(action+0x2c));
        if(effect) {
            switch(*(u16 *)effect) {
case 111:break;
case 113:break;
case 116:break;
case 118:break;
case 121:break;
case 123:break;
case 126:break;
case 128:break;
            case 0x65: case 0x1f5:
                if((*(u16 *)effect==0x1f5 && action[6]==12)||*(u16 *)effect==0x65) {
                    node=*(u8 **)((u8 *)data_02160a6c+0xac);
                    count=0;
                    while(node) {
                        u8 *stats=*(u8 **)(node+0x118);
                        if(*(s32 *)(stats+4)!=*(s32 *)(stats+8))count++;
                        else if(!*(u32 *)(stats+0x70))count++;
                        node=*(u8 **)(node+0x16c);
                    }
                    if(!count)zero=0;
                } break;
            case 0x1f6:
                if(action[6]==12) {
                    node=*(u8 **)((u8 *)data_02160a6c+0xac);
                    count=0;
                    while(node) {
                        u8 *stats=*(u8 **)(node+0x118);
                        if(*(s16 *)(stats+12)!=*(s16 *)(stats+14))count++;
                        else if(!*(u32 *)(stats+0x70))count++;
                        node=*(u8 **)(node+0x16c);
                    }
                    if(!count)zero=0;
                } break;
            case 0x6d: {node=*(u8 **)((u8 *)data_02160a6c+0xac);count=0;
                while(node) {if(!*(u32 *)(*(u8 **)(node+0x118)+0x70))count++;node=*(u8 **)(node+0x16c);}
                if(!count)zero=0;break;
            }
            case 0x6b:case 0x1f8: if((*(u16 *)effect==0x1f8 && action[6]==12)||*(u16 *)effect==0x6b) {node=*(u8 **)((u8 *)data_02160a6c+0xac);count=0;
                while(node) {if(*(u32 *)(*(u8 **)(node+0x118)+0x70) && (*(u32 *)(*(u8 **)(node+0x118)+0x78)&0x45553f))count++;node=*(u8 **)(node+0x16c);}
                if(!count)zero=0;break;
            }
            }
        }
    }
    return zero;
}

u8 func_020e55d8(s32 partySlot, s32 skillIndex) {
    /* Return a party member's mana skill ID, honoring the slot's character override. */
    s32 characterIndex;
    u8 *partyBody;
    u8 skillId;
    if (func_020bd490(PARTY_SLOT_QUERY_OVERRIDE, partySlot) != 0) {
        characterIndex = func_020bd490(PARTY_SLOT_QUERY_CHARACTER_ID, partySlot) - 1;
    } else {
        characterIndex = func_020bd490(PARTY_SLOT_QUERY_CHARACTER_INDEX, partySlot);
    }
    partyBody = func_02021f10(characterIndex);
    skillId = 0;
    if (partyBody != NULL) {
        skillId = (partyBody + skillIndex)[PARTY_BODY_MANA_SKILLS];
    }
    return skillId;
}

/* Resolve a command-menu entry, rejecting actions whose resource requirements are unmet. */
s32 func_020e5630(u32 commandType, u8 *actor, u16 entryIndex) {
    switch (commandType) {
    case 0: return func_02064cb8(*(void **)(actor + BATTLE_ACTOR_TRICKS), 11);
    case 1: {
        u8 *trick = *(u8 **)(*(u8 **)(actor + BATTLE_ACTOR_TRICKS) + 4);
        u16 visibleIndex = 0;
        while (trick) {
            if (*(s16 *)(trick + 0x26) != 0 && *(s16 *)(trick + BATTLE_TRICK_OWNER_ID) != -1 && *(s16 *)(trick + BATTLE_TRICK_OWNER_ID) < 100) {
                if (visibleIndex == entryIndex) {
                    if (*(s16 *)((u8 *)data_02160a74[0] + 0xc8) >= 9 && *(u16 *)(trick + 0x20) == 21) return 0;
                    if (*(s16 *)(*(u8 **)(actor + BATTLE_ACTOR_UNIT) + 0xc) >= *(s16 *)(trick + 0x1c)) return (s32)trick;
                }
                visibleIndex++;
            }
            trick = *(u8 **)(trick + 0x34);
        }
        return 0;
    }
    case 3: {
        u8 *item;
        u16 visibleIndex = 0;
        item = *(u8 **)(*data_021600c8 + 4);
        while (item) {
            if (func_02022068(item[1])) {
                if (visibleIndex == entryIndex) return func_02064cb8(*data_021600c8, item[1]);
                visibleIndex++;
            }
            item = *(u8 **)(item + 0x34);
        }
        break;
    }
    case 4: return func_02064cb8(*(void **)(actor + BATTLE_ACTOR_TRICKS), 3);
    case 5: return func_02064cb8(*(void **)(actor + BATTLE_ACTOR_TRICKS), 4);
    case 6: {
        s32 trickId = func_020e55d8((u8)*(u16 *)(actor + BATTLE_COMMAND_ACTOR_ID), entryIndex);
        if (*(s16 *)(*(u8 **)(actor + BATTLE_ACTOR_UNIT) + 0x5a) >= 100) {
            if (trickId == 103 && *(s16 *)((u8 *)data_02160a74[0] + 0xc8) >= 9) return 0;
            return func_02064cb8(*(void **)(actor + BATTLE_ACTOR_TRICKS), trickId);
        }
        break;
    }
    }
    return 0;
}

void func_020e57e8(void *actor, s32 skillIndex) {
    /* Look up the actor's indexed mana skill in its trick list. */
    s32 skillId = func_020e55d8((u8)*(u16 *)((u8 *)actor + BATTLE_COMMAND_ACTOR_ID), skillIndex);
    func_02064cb8(*(void **)((u8 *)actor + BATTLE_ACTOR_TRICKS), skillId);
}

/* Select an affordable battle skill, optionally spend its MP, and mirror its target kind in the action flags. */
s32 func_020e580c(void *action, void *skill, s32 spendMp) {
    if (*(s16 *)(*(u8 **)(*(u8 **)action + BATTLE_COMMAND_ACTOR_DATA) + BATTLE_COMMAND_ACTOR_MP) - *(s16 *)((u8 *)skill + BATTLE_COMMAND_SKILL_MP_COST) >= 0) {
        if (spendMp != 0) {
            *(s16 *)(*(u8 **)(*(u8 **)action + BATTLE_COMMAND_ACTOR_DATA) + BATTLE_COMMAND_ACTOR_MP) -= *(s16 *)((u8 *)skill + BATTLE_COMMAND_SKILL_MP_COST);
        }
        *(void **)((u8 *)action + BATTLE_ACTION_SKILL) = skill;
        if (*((u8 *)skill + BATTLE_SKILL_TARGET_KIND) == BATTLE_SKILL_TARGET_KIND_1) {
            *(u16 *)((u8 *)action + BATTLE_SKILL_ACTION_FLAGS) |= BATTLE_SKILL_ACTION_TARGET_KIND_1;
        } else {
            *(u16 *)((u8 *)action + BATTLE_SKILL_ACTION_FLAGS) &= ~BATTLE_SKILL_ACTION_TARGET_KIND_1;
        }
        return func_02032c80(action, 6);
    }
    return 0;
}

u8 func_020e586c(void *actor, s32 partySlot, u16 skillIndex) {
    /* Return the indexed party skill present in this actor's battle skill list. */
    s32 characterIndex;
    u16 slotIndex;
    u16 learnedCount;
    u8 *partyMember;
    if (func_020bd490(2, partySlot) != 0) {
        characterIndex = func_020bd490(1, partySlot) - 1;
    } else {
        characterIndex = func_020bd490(3, partySlot);
    }
    partyMember = func_02021f10(characterIndex);
    learnedCount = 0;
    for (slotIndex = 1; slotIndex < PARTY_SKILL_COUNT; slotIndex++) {
        if ((partyMember + slotIndex)[PARTY_BODY_SKILLS] != 0) {
            if (func_02064cb8(*(void **)((u8 *)actor + BATTLE_ACTOR_TRICKS), (partyMember + slotIndex)[PARTY_BODY_SKILLS]) != 0) {
                if (learnedCount == skillIndex) {
                    return (partyMember + slotIndex)[PARTY_BODY_SKILLS];
                }
                learnedCount++;
            }
        }
    }
    return 0;
}

/* Return the indexed visible battle skill whose owner ID is in the party range. */
void *func_020e5910(void *actor, u16 skillIndex) {
    u8 *skill = *(u8 **)(*(u8 **)((u8 *)actor + BATTLE_ACTOR_TRICKS) + 4);
    u16 visibleIndex = 0;
    while (skill != NULL) {
        if (*(s16 *)(skill + 0x26) != 0 && *(s16 *)(skill + BATTLE_TRICK_OWNER_ID) != -1 && *(s16 *)(skill + BATTLE_TRICK_OWNER_ID) < 100) {
            if (visibleIndex == skillIndex) {
                return skill;
            }
            visibleIndex++;
        }
        skill = *(u8 **)(skill + 0x34);
    }
    return NULL;
}

