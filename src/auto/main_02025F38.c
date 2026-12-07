/* 25 functions from 0x02025F38 to 0x02026F38 (main), found by ds-decomp. */
#include "common.h"
#include "camera_motion.h"
#include "actor_motion.h"
extern char gBtlMotionUserPathFmt[];
extern char gBtlMotionEnemyPathFmt[];
extern char gBtlMotionTokEnd[];
extern char gBtlMotionTokEmv[];
extern char gBtlMotionTokMv[];
extern char gBtlMotionTokPmv[];
extern char gBtlMotionTokWi[];
extern char gBtlMotionTokAt[];
extern char gBtlMotionTokNex[];
extern char gBtlMotionTokEf[];
extern char gBtlMotionTokPar[];
extern char gBtlMotionTokPar2[];
extern char gBtlMotionTokMo[];
extern char gBtlMotionTokCmv[];
extern char gBtlMotionTokCmm[];
extern char gBtlMotionTokOld[];
extern char gBtlMotionTokCur[];
extern char gBtlMotionTokCur2[];
extern char gBtlMotionTokBak[];
extern char gBtlMotionTokMv2[];
extern char gBtlMotionTokMwi[];
extern char gBtlMotionTokDep[];
extern char gBtlMotionTokLat[];
extern char gBtlMotionTokSht[];
extern char gBtlMotionTokLatw[];
extern char gBtlMotionTokSp[];
extern char gBtlMotionTokStb[];
extern char gBtlMotionTokMwt[];
extern char gBtlMotionTokLat2[];
extern char gBtlMotionTokFad[];
extern char gBtlMotionTokMps[];
extern char gBtlMotionTokLck[];
extern char gBtlMotionTokCss[];
extern char gBtlMotionTokMes[];
extern char gBtlMotionTokDit[];
extern char gBtlMotionTokCgm[];

extern void func_0210c5dc(void *);
extern void linked_list_remove(void *, void *);
extern void func_02022584(void *, s32, s8, s16, s16, s16, s16);
extern void *func_0210c594(s32, u32);
extern u32 data_02155c3c;
extern void *data_0216007c[];
extern void linked_list_remove(void *, void *);
extern void func_021167ac(void *, s32);
extern void func_021093b0(void *);
extern void *func_02032c44(void);
extern void func_021167f0(void *, void *);
extern void func_0203218c(void *);
extern void func_02026ddc(void *);
extern char data_021460e8[];
extern char data_021460ec[];
extern void func_02005e80(char *, const char *, ...);
extern s32 func_02022558(void *, ...);
extern void func_020226c0(void *, ...);
/* Append an actor status using the effect definition's arguments and duration. */
void func_02025f38(void *actor, void *effect, s32 statusId) {
    func_02022584(
        *(void **)((u8 *)(*(void **)((u8 *)actor + BATTLE_ACTOR_UNIT)) + BATTLE_AUX_STATUS_LIST),
        statusId,
        (s8)(*(s16 *)((u8 *)effect + BATTLE_STATUS_EFFECT_KIND)),
        *(s16 *)((u8 *)effect + BATTLE_STATUS_EFFECT_ARG0),
        *(s16 *)((u8 *)effect + BATTLE_STATUS_EFFECT_ARG1),
        *(s16 *)((u8 *)effect + BATTLE_STATUS_EFFECT_ARG2),
        *(s16 *)((u8 *)effect + BATTLE_STATUS_EFFECT_DURATION)
    );
}

extern void func_020306c4(void *, s32);
extern void func_02022a48(void *, u32);
void func_02025f84(u8 *actor, u16 status_id) {
    /* Clear one status from an actor: drop its list entry, clear side effects, then clear the status bit. */
    u32 mask = 0;
    u8 *stats;
    void *status_list;
    s32 node;

    switch (status_id) {
        case 0x85: mask = 0x1; break;
        case 0x86: mask = 0x2; break;
        case 0x87: mask = 0x4; break;
        case 0x88: mask = 0x8; break;
        case 0x89: mask = 0x10; break;
        case 0x8a: mask = 0x20; break;
        case 0x8c: mask = 0x80; break;
        case 0x8d: mask = 0x100; break;
        case 0x8e: mask = 0x200; break;
        case 0x8f: mask = 0x400; break;
        case 0x90: mask = 0x800; break;
        case 0x91: mask = 0x1000; break;
        case 0x92: mask = 0x2000; break;
        case 0x93: mask = 0x4000; break;
        case 0x94: mask = 0x8000; break;
        case 0x95: mask = 0x10000; break;
        case 0x96: mask = 0x20000; break;
        case 0x97: mask = 0x40000; break;
        case 0x98: mask = 0x80000; break;
        case 0x99: mask = 0x100000; break;
        case 0x9a: mask = 0x200000; break;
        case 0x9b: mask = 0x400000; break;
        case 0x9c: mask = 0x800000; break;
        case 0x9d: mask = 0x1000000; break;
        case 0x9e: mask = 0x2000000; break;
        case 0xa5: mask = 0x20000000; break;
        case 0x9f: mask = 0x4000000; break;
        case 0xa0: mask = 0x8000000; break;
        case 0xa1: mask = 0x10000000; break;
        case 0xad: mask = 0x40000000; break;
        case 0xae: mask = 0x80000000; break;
    }

    stats = *(u8 **)(actor + 0x118);
    status_list = *(void **)(stats + 0x60);
    if (!(*(u32 *)(stats + 0x78) & mask)) {
        return;
    }

    node = func_02022558(status_list, status_id);
    if (node != 0) {
        func_020226c0(status_list, (void *)node);
    }

    switch (status_id) {
        case 0x88:
            *(u32 *)(*(u8 **)(actor + 0x118) + 0x8c) &= ~0x400;
            break;
        case 0x8c:
            func_020306c4(*(void **)(actor + 0x118), 0);
            break;
        case 0x8d:
            func_020306c4(*(void **)(actor + 0x118), 1);
            break;
        case 0x8e:
            func_020306c4(*(void **)(actor + 0x118), 2);
            break;
        case 0x8f:
            func_020306c4(*(void **)(actor + 0x118), 3);
            break;
        case 0x90:
            func_020306c4(*(void **)(actor + 0x118), 4);
            break;
        case 0x91:
            func_020306c4(*(void **)(actor + 0x118), 5);
            break;
        case 0x92:
            func_020306c4(*(void **)(actor + 0x118), 6);
            break;
        case 0x93:
            func_020306c4(*(void **)(actor + 0x118), 7);
            break;
        case 0x94:
            func_020306c4(*(void **)(actor + 0x118), 8);
            break;
        case 0x95:
            func_020306c4(*(void **)(actor + 0x118), 9);
            break;
        case 0x96:
            *(u16 *)(*(u8 **)(actor + 0x118) + 0x7c) = 0;
            break;
        case 0x97:
            *(u16 *)(*(u8 **)(actor + 0x118) + 0x7e) = 0;
            break;
        case 0x98:
            mask = 0x80000;
            break;
        case 0x99:
            mask = 0x100000;
            break;
        case 0x9a:
            *(u16 *)(*(u8 **)(actor + 0x118) + 0x84) = 0;
            break;
        case 0x9b:
            *(u16 *)(*(u8 **)(actor + 0x118) + 0x86) = 0;
            break;
        case 0xa5:
            func_020306c4(*(void **)(actor + 0x118), 10);
            break;
        case 0xad:
            func_020306c4(*(void **)(actor + 0x118), 11);
            func_020306c4(*(void **)(actor + 0x118), 12);
            break;
        case 0xae:
            func_020306c4(*(void **)(actor + 0x118), 14);
            func_020306c4(*(void **)(actor + 0x118), 15);
            func_020306c4(*(void **)(actor + 0x118), 16);
            func_020306c4(*(void **)(actor + 0x118), 17);
            break;
    }

    *(u32 *)(*(u8 **)(actor + 0x118) + 0x78) &= ~mask;
    func_02022a48(actor, mask);
    if (status_id == 0xa5) {
        *(u32 *)(*(u8 **)(actor + 0x118) + 0x78) &= ~0x40;
        func_02022a48(actor, 0x40);
    }
    if (status_id == 0x89 || status_id == 0x8a) {
        u8 *action = *(u8 **)(actor + 0x128);
        if (action != NULL) {
            *(u32 *)(action + 0x18) &= ~8;
        }
    }
}

/* Remove an active secondary status entry and clear its corresponding status bit. */
void func_020263b4(void *actor, u32 statusId)
{
    void *statusList;
    u32 statusMask = 0;
    switch (statusId) {
        case 0xa2: statusMask = 0x1; break;
        case 0xa3: statusMask = 0x2; break;
        case 0xa4: statusMask = 0x10; break;
        case 0xa6: statusMask = 0x20; break;
        case 0xa7: statusMask = 0x40; break;
        case 0xa8:
            statusMask = 0x80;
            if (((!statusId) && (!statusId)) && (!statusId)) {
            }
            break;
        case 0xa9: statusMask = 0x100; break;
        case 0xaa: statusMask = 0x200; break;
    }
    statusList = *((void **)((*((u8 **)(((u8 *)actor) + BATTLE_SECONDARY_ACTOR_DATA))) + BATTLE_SECONDARY_STATUS_LIST));
    if (statusList == NULL) {
        return;
    }
    if (((*((u32 *)((*((u8 **)(((u8 *)actor) + BATTLE_SECONDARY_ACTOR_DATA))) + BATTLE_SECONDARY_STATUS_FLAGS))) & statusMask) == 0) {
        return;
    }
    {
        s32 statusEntry = func_02022558(statusList);
        if (statusEntry) {
            func_020226c0(statusList, statusEntry);
        }
    }
    *((u32 *)((*((u8 **)(((u8 *)actor) + BATTLE_SECONDARY_ACTOR_DATA))) + BATTLE_SECONDARY_STATUS_FLAGS)) &= ~statusMask;
}

void func_0202647c(u8 *actor, s32 statusId) {
    /* Remove an auxiliary battle status and clear its stored values and active bit. */
    u32 statusMask = 0;
    switch (statusId) {
        case 0xab:
            statusMask = 8;
            break;
        case 0xac:
            statusMask = 0x10;
            break;
        case 0xaf:
            statusMask = 0x20;
            break;
    }
    if ((*(u32 *)(*(u8 **)(actor + BATTLE_AUX_ACTOR_DATA) + BATTLE_AUX_STATUS_FLAGS) & statusMask) == 0) {
        return;
    }
    ((void (*)(void *, void *))func_020226c0)(*(void **)(*(u8 **)(actor + BATTLE_AUX_ACTOR_DATA) + BATTLE_AUX_STATUS_LIST), ((void *(*)(void *, s32))func_02022558)(*(void **)(*(u8 **)(actor + BATTLE_AUX_ACTOR_DATA) + BATTLE_AUX_STATUS_LIST), statusId));
    switch (statusId) {
        case 0xab:
            *(u16 *)(*(u8 **)(actor + BATTLE_AUX_ACTOR_DATA) + BATTLE_AUX_STATUS_AB_VALUE_0) = 0;
            *(u16 *)(*(u8 **)(actor + BATTLE_AUX_ACTOR_DATA) + BATTLE_AUX_STATUS_AB_VALUE_1) = 0;
            break;
        case 0xac:
            *(u16 *)(*(u8 **)(actor + BATTLE_AUX_ACTOR_DATA) + BATTLE_AUX_STATUS_AC_VALUE_0) = 0;
            *(u16 *)(*(u8 **)(actor + BATTLE_AUX_ACTOR_DATA) + BATTLE_AUX_STATUS_AC_VALUE_1) = 0;
            break;
        case 0xaf:
            *(u16 *)(*(u8 **)(actor + BATTLE_AUX_ACTOR_DATA) + BATTLE_AUX_STATUS_AF_VALUE) = 0;
            break;
    }
    *(u32 *)(*(u8 **)(actor + BATTLE_AUX_ACTOR_DATA) + BATTLE_AUX_STATUS_FLAGS) &= ~statusMask;
}

void *func_02026548(void) {
    return func_0210c594(0x14, data_02155c3c);
}

void func_02026564(void *arg0) {
    if (arg0 != NULL) {
        func_0210c5dc(arg0);
    }
}

/* Reset the actor's vertical formation motion when its state exists. */
void func_02026578(void *verticalMotion) {
    if (verticalMotion != NULL) {
        *(u16 *)((u8 *)verticalMotion + ACTOR_VERTICAL_ACTIVE) = 0;
        *(u16 *)((u8 *)verticalMotion + ACTOR_VERTICAL_HEIGHT_TIER) = 0;
        *(u16 *)((u8 *)verticalMotion + 4) = 0;
        *(u32 *)((u8 *)verticalMotion + ACTOR_VERTICAL_FLAGS) = 0;
        *(u32 *)((u8 *)verticalMotion + ACTOR_VERTICAL_VELOCITY) = 0;
    }
}

/* Adjust the actor's vertical height tier and clamp it to the three formation levels. */
void func_0202659c(u8 *verticalMotion, s32 tierDelta) {
    volatile s16 *tierAddress;
    s16 heightTier;

    *(s16 *)(verticalMotion + ACTOR_VERTICAL_HEIGHT_TIER) += tierDelta;
    tierAddress = (volatile s16 *)(verticalMotion + ACTOR_VERTICAL_HEIGHT_TIER);
    heightTier = *tierAddress;
    if (heightTier > 2) {
        *(s16 *)(verticalMotion + ACTOR_VERTICAL_HEIGHT_TIER) = 2;
    }
    if (*(s16 *)(verticalMotion + ACTOR_VERTICAL_HEIGHT_TIER) < 0) {
        *(s16 *)(verticalMotion + ACTOR_VERTICAL_HEIGHT_TIER) = 0;
    }
}

s16 func_020265cc(s16 *arg0) {
    return arg0[1];
}

void func_020265d4(u8 *verticalMotion, s32 relativeHeight) {
    /* Start rising when below the target formation tier, using a Q12 upward velocity. */
    if (relativeHeight >= *(s16 *)(verticalMotion + ACTOR_VERTICAL_HEIGHT_TIER) * ACTOR_FORMATION_HEIGHT_STEP) {
        return;
    }
    *(s32 *)(verticalMotion + ACTOR_VERTICAL_VELOCITY) = ACTOR_VERTICAL_RISE_SPEED;
    *(u16 *)(verticalMotion + ACTOR_VERTICAL_ACTIVE) = 1;
    *(u32 *)(verticalMotion + ACTOR_VERTICAL_FLAGS) |= ACTOR_VERTICAL_RISING;
}

/* Start falling from the actor's formation height with a Q12 downward velocity. */
void func_02026608(u8 *verticalMotion) {
    *(s32 *)(verticalMotion + ACTOR_VERTICAL_VELOCITY) = ACTOR_VERTICAL_FALL_SPEED;
    *(u16 *)(verticalMotion + ACTOR_VERTICAL_ACTIVE) = 1;
    *(u32 *)(verticalMotion + ACTOR_VERTICAL_FLAGS) |= ACTOR_VERTICAL_FALLING;
}

extern void *func_021092d8(char *);
extern s32 func_02092ab0(void *,u16);
extern void *func_020929f4(void *,s32);
extern s32 func_02092a28(void *,const char *);
extern void func_021093f0(void *);
extern s32 func_02092994(void *,s32);
extern void func_02109444(void *);
/* Load a battle-motion CSV (party or enemy) and build the command entry list for section `number`. */
void *load_battle_motion(u32 id,u32 number) {
char path[48];
s32 zero=0;
u8 *list,*entry;
void *parser;
void *word;
u16 i,count;
if(!number) goto fail;
if(id<=99) func_02005e80(path,gBtlMotionUserPathFmt,id,number);
else func_02005e80(path,gBtlMotionEnemyPathFmt,id);
parser=func_021092d8(path);
list=func_0210c594(16,data_02155c3c);
count=0;
*(u16 *)(list+12)=count;*(u16 *)(list+14)=count;
func_021167ac(list,28);
for(i=0;i<256;i++) {
if(func_02092ab0(parser,(u16)number)!=-1) {
word=func_020929f4(parser,zero);
if(word && func_02092a28(word,gBtlMotionTokEnd)) break;
entry=func_0210c594(36,data_02155c3c);
if(word) {if(func_02092a28(word,gBtlMotionTokEmv)) *(u16 *)entry=1;
else if(func_02092a28(word,gBtlMotionTokMv)) *(u16 *)entry=2;
else if(func_02092a28(word,gBtlMotionTokPmv)) *(u16 *)entry=30;
else if(func_02092a28(word,gBtlMotionTokWi)) *(u16 *)entry=3;
else if(func_02092a28(word,gBtlMotionTokAt)) *(u16 *)entry=4;
else if(func_02092a28(word,gBtlMotionTokNex)) *(u16 *)entry=5;
else if(func_02092a28(word,gBtlMotionTokEf)) *(u16 *)entry=6;
else if(func_02092a28(word,gBtlMotionTokPar)) *(u16 *)entry=7;
else if(func_02092a28(word,gBtlMotionTokPar2)) *(u16 *)entry=8;
else if(func_02092a28(word,gBtlMotionTokMo)) *(u16 *)entry=9;
else if(func_02092a28(word,gBtlMotionTokCmv)) *(u16 *)entry=10;
else if(func_02092a28(word,gBtlMotionTokCmm)) *(u16 *)entry=11;
else if(func_02092a28(word,gBtlMotionTokOld)) *(u16 *)entry=12;
else if(func_02092a28(word,gBtlMotionTokCur)) *(u16 *)entry=13;
else if(func_02092a28(word,gBtlMotionTokCur2)) *(u16 *)entry=14;
else if(func_02092a28(word,gBtlMotionTokBak)) *(u16 *)entry=18;
else if(func_02092a28(word,gBtlMotionTokMv2)) *(u16 *)entry=19;
else if(func_02092a28(word,gBtlMotionTokMwi)) *(u16 *)entry=20;
else if(func_02092a28(word,gBtlMotionTokDep)) *(u16 *)entry=21;
else if(func_02092a28(word,gBtlMotionTokLat)) *(u16 *)entry=22;
else if(func_02092a28(word,gBtlMotionTokSht)) *(u16 *)entry=24;
else if(func_02092a28(word,gBtlMotionTokLatw)) *(u16 *)entry=25;
else if(func_02092a28(word,gBtlMotionTokSp)) *(u16 *)entry=15;
else if(func_02092a28(word,gBtlMotionTokStb)) *(u16 *)entry=16;
else if(func_02092a28(word,gBtlMotionTokMwt)) *(u16 *)entry=17;
else if(func_02092a28(word,gBtlMotionTokLat2)) *(u16 *)entry=23;
else if(func_02092a28(word,gBtlMotionTokFad)) *(u16 *)entry=26;
else if(func_02092a28(word,gBtlMotionTokMps)) *(u16 *)entry=28;
else if(func_02092a28(word,gBtlMotionTokLck)) *(u16 *)entry=29;
else if(func_02092a28(word,gBtlMotionTokCss)) *(u16 *)entry=32;
else if(func_02092a28(word,gBtlMotionTokMes)) *(u16 *)entry=33;
else if(func_02092a28(word,gBtlMotionTokDit)) *(u16 *)entry=34;
else if(func_02092a28(word,gBtlMotionTokCgm)) *(u16 *)entry=35;else *(u16 *)entry=zero;}
else *(u16 *)entry=zero;
func_021093f0(parser);
*(s32 *)(entry+4)=func_02092994(parser,zero);
*(s32 *)(entry+8)=func_02092994(parser,zero);
*(s32 *)(entry+12)=func_02092994(parser,zero);
*(s32 *)(entry+16)=func_02092994(parser,zero);
*(s32 *)(entry+20)=func_02092994(parser,zero);
*(u16 *)(entry+24)=func_02092994(parser,zero);
func_021167f0(list,entry);
count++;
}
func_02109444(parser);
}
*(u16 *)(list+14)=count;
if(parser) func_021093b0(parser);
return list;
fail: return (void *)zero;
}

/* Unlink and free all battle motion entries, then free their list header. */
void func_02026c00(void **motionList) {
    void *motion;
    void *nextMotion;
    if (motionList == NULL) {
        return;
    }
    motion = *motionList;
    while (motion != NULL) {
        nextMotion = *(void **)((u8 *)motion + 0x20);
        linked_list_remove(motionList, motion);
        if (motion != NULL) {
            func_0210c5dc(motion);
        }
        motion = nextMotion;
    }
    if (motionList != NULL) {
        func_0210c5dc(motionList);
    }
}

void *func_02026c58(void **arg0) {
    return *arg0;
}

/* Return the battle motion command at a zero-based list index, or NULL. */
void *func_02026c60(void *motionList, u32 commandIndex) {
    u8 *command = *(u8 **)motionList;
    u8 index = 0;
    if (command != NULL) {
        do {
            if (index == commandIndex) {
                return command;
            }
            command = *(u8 **)(command + BATTLE_MOTION_COMMAND_NEXT);
            index++;
        } while (command != NULL);
    }
    return NULL;
}

void func_02026c94(u16 *arg0) {
    arg0[6]++;
}

u16 func_02026ca4(u16 *arg0) {
    return arg0[6];
}

void func_02026cac(u8 *motionList) {
    /* Consume and free the first remaining motion command. */
    void *motionCommand;
    if (motionList == NULL || *(u16 *)(motionList + BATTLE_MOTION_LIST_REMAINING) == 0) {
        return;
    }
    motionCommand = *(void **)motionList;
    if (motionCommand == NULL) {
        return;
    }
    *(u16 *)(motionList + BATTLE_MOTION_LIST_REMAINING) -= 1;
    linked_list_remove(motionList, motionCommand);
    if (motionCommand != NULL) {
        func_0210c5dc(motionCommand);
    }
}

/* Allocate the battle action manager and initialize its intrusive action queue. */
void func_02026cec(void) {
    u8 *actionManager = func_0210c594(0x44, data_02155c3c);
    data_0216007c[1] = actionManager;
    func_021167ac(actionManager + BATTLE_QUEUED_ACTION_LIST, 0x14);
}

/* Destroy all queued battle actions, then release their manager. */
void func_02026d20(void) {
    while (*(void **)((u8 *)data_0216007c[1] + BATTLE_QUEUED_ACTION_LIST) != NULL) {
        func_02026ddc(*(void **)((u8 *)data_0216007c[1] + BATTLE_QUEUED_ACTION_LIST));
    }
    if (data_0216007c[1] != NULL) {
        func_0210c5dc(data_0216007c[1]);
        data_0216007c[1] = NULL;
    }
}

/* Allocate and enqueue a battle action with its own motion work object. */
void *func_02026d70(u32 actor, u32 actionEntry, u32 actionContextValue) {
    u32 *queuedAction = func_0210c594(0x1c, data_02155c3c);
    queuedAction[0] = actor;
    queuedAction[1] = actionEntry;
    queuedAction[2] = actionContextValue;
    queuedAction[3] = (u32)func_02032c44();
    func_021167f0((u8 *)data_0216007c[1] + 0x18, queuedAction);
    *(u16 *)((u8 *)data_0216007c[1] + 0x16) += 1;
    return queuedAction;
}

void func_02026ddc(void *queuedAction) {
    /* Free the action's motion work and targets, then remove the queued action. */
    void *motionWork = *(void **)((u8 *)queuedAction + BATTLE_QUEUED_ACTION_MOTION_WORK);
    func_0203218c(motionWork);
    if (motionWork != NULL) {
        func_0210c5dc(motionWork);
    }
    linked_list_remove((u8 *)data_0216007c[1] + BATTLE_QUEUED_ACTION_LIST, queuedAction);
    if (queuedAction != NULL) {
        func_0210c5dc(queuedAction);
    }
    *(u16 *)((u8 *)data_0216007c[1] + BATTLE_QUEUED_ACTION_COUNT) -= 1;
}

void func_02026e40(u16 scriptId) {
    /* Allocate zeroed battle AI work and initialize its script ID. */
    void *brainWork = func_0210c594(BATTLE_BRAIN_WORK_BYTES, data_02155c3c);
    *(u16 *)brainWork = scriptId;
}

/* Close the owned data reader and free its containing object. */
void func_02026e64(u8 *readerOwner) {
    if (readerOwner != NULL) {
        if (*(void **)(readerOwner + 4) != NULL) {
            func_021093b0(*(void **)(readerOwner + 4));
            *(void **)(readerOwner + 4) = NULL;
        }
        if (readerOwner != NULL) {
            func_0210c5dc(readerOwner);
        }
    }
}

/* Compare a fixed-length prefix after copying both tokens into zero-padded buffers. */
s32 func_02026e9c(u32 prefixLength, char *token, char *expected) {
    u8 clearIndex;
    u8 compareIndex;
    s32 matches;
    char expectedBuffer[32];
    char tokenBuffer[32];

    for (clearIndex = 0; clearIndex < 32; clearIndex++) {
        expectedBuffer[clearIndex] = 0;
        tokenBuffer[clearIndex] = 0;
    }
    func_02005e80(expectedBuffer, data_021460e8, expected);
    func_02005e80(tokenBuffer, data_021460ec, token);
    matches = 1;
    for (compareIndex = 0; compareIndex < prefixLength; compareIndex++) {
        if ((s8)expectedBuffer[compareIndex] != (s8)tokenBuffer[compareIndex]) matches = 0;
    }
    return matches;
}

