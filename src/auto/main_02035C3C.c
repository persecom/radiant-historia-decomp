/* 6 functions from 0x02035C3C to 0x02036514 (main), found by ds-decomp. */
#include "common.h"
extern u8 *data_02160a6c;

extern u8 *func_020ddc08(s32);
void func_02036298(s32 arg0, u8 arg1, s32 arg2);
void func_020362c0(s32 arg0, u8 arg1, u16 arg2, s32 arg3);
void func_020362e8(s32 arg0, s32 arg1);
/* Apply one of four preset configurations to a leader actor and its model-specific linked actors. */
void func_02035c3c(u8 *actor, s32 groupMode) {
    switch (groupMode) {
    case 0:
        if (*(u16 *)(actor + ACTOR_ANIMATION_KIND) < 0x320) return;
        *(s32 *)(actor + 0x64) = 200;
        switch (*(u16 *)(actor + ACTOR_ANIMATION_KIND)) {
        case 0x321:
            func_02036298(0x322, 10, 0x104);
            func_02036298(0x323, 10, 0x12c);
            break;
        case 0x32b:
            func_02036298(0x32d, 10, 0x104);
            break;
        case 0x335:
            func_02036298(0x337, 10, 0x104);
            break;
        case 0x33f:
            func_02036298(0x340, 10, 0x104);
            func_02036298(0x341, 10, 0x12c);
            break;
        case 0x349:
            func_02036298(0x34b, 10, 0x104);
            break;
        case 0x353: {
            s32 linkedModelId = 0x354;
            *(s32 *)(actor + 0x64) = 100;
            func_02036298(linkedModelId, 100, 0);
            func_02036298(linkedModelId + 1, 100, 0);
            break;
        }
        case 0x35d:
            func_02036298(0x35f, 10, 0x104);
            break;
        }
        break;
    case 1:
        if (*(u16 *)(actor + ACTOR_ANIMATION_KIND) < 0x320) return;
        *(s32 *)(actor + 0x64) = 100;
        *(u16 *)(actor + 0x190) = 0;
        switch (*(u16 *)(actor + ACTOR_ANIMATION_KIND)) {
        case 0x321:
            func_02036298(0x322, 0, 0x104);
            func_02036298(0x323, 0, 0x140);
            break;
        case 0x32b:
            func_02036298(0x32d, 0, 0x12c);
            break;
        case 0x335:
            func_02036298(0x337, 0, 0x12c);
            break;
        case 0x33f:
            func_02036298(0x340, 0, 200);
            func_02036298(0x341, 0, 0x12c);
            break;
        case 0x349:
            func_02036298(0x34b, 0, 200);
            break;
        case 0x353: {
            s32 linkedModelId = 0x354;
            *(s32 *)(actor + 0x64) = 200;
            func_02036298(linkedModelId, 100, 0);
            func_02036298(linkedModelId + 1, 100, 0);
            func_020362e8(linkedModelId - 1, 0);
            func_020362e8(linkedModelId, 0);
            func_020362e8(linkedModelId + 1, 0);
            break;
        }
        case 0x35d:
            func_02036298(0x35f, 0, 0x12c);
            break;
        }
        break;
    case 2:
        if (*(u16 *)(actor + ACTOR_ANIMATION_KIND) < 0x320) return;
        actor[0x192] = 100;
        *(u16 *)(actor + 0x190) = 0x97;
        *(s32 *)(actor + 0x64) = 0;
        switch (*(u16 *)(actor + ACTOR_ANIMATION_KIND)) {
        case 0x321:
            func_020362c0(0x322, 100, 0xbe, 0);
            func_020362c0(0x323, 100, 0xfa, 0);
            break;
        case 0x32b:
            func_020362c0(0x32d, 100, 0x12c, 0);
            break;
        case 0x335:
            func_020362c0(0x337, 100, 0x12c, 0);
            break;
        case 0x33f:
            func_020362c0(0x340, 100, 0xbe, 0);
            func_020362c0(0x341, 100, 0xfa, 0);
            break;
        case 0x349:
            func_020362c0(0x34b, 100, 200, 0);
            break;
        case 0x353: {
            s32 linkedModelId = 0x354;
            func_020362e8(linkedModelId - 1, 1);
            func_020362e8(linkedModelId, 1);
            func_020362e8(linkedModelId + 1, 1);
            func_020362c0(linkedModelId - 1, 100, 200, 0);
            func_020362c0(linkedModelId, 100, 200, 0);
            func_020362c0(linkedModelId + 1, 100, 200, 0);
            break;
        }
        case 0x35d:
            func_020362c0(0x35f, 100, 0x12c, 0);
            break;
        }
        break;
    case 3:
        if (*(u16 *)(actor + ACTOR_ANIMATION_KIND) < 0x320) return;
        switch (*(u16 *)(actor + ACTOR_ANIMATION_KIND)) {
        case 0x321:
            actor[0x192] = 100;
            *(s32 *)(actor + 0x64) = 0;
            *(u16 *)(actor + 0x190) = 0xd3;
            func_02036298(0x322, 0xe6, 0);
            func_02036298(0x323, 0x18, 0);
            break;
        case 0x32b:
            actor[0x192] = 100;
            *(s32 *)(actor + 0x64) = 0;
            *(u16 *)(actor + 0x190) = 0xd3;
            func_02036298(0x32d, 0x18, 0);
            break;
        case 0x335:
            actor[0x192] = 100;
            *(s32 *)(actor + 0x64) = 0;
            *(u16 *)(actor + 0x190) = 0xd3;
            func_02036298(0x337, 0x18, 0);
            break;
        case 0x33f:
            actor[0x192] = 100;
            *(s32 *)(actor + 0x64) = 0;
            *(u16 *)(actor + 0x190) = 0xd3;
            func_02036298(0x340, 0xe6, 0);
            func_02036298(0x341, 0x18, 0);
            break;
        case 0x349:
            actor[0x192] = 100;
            *(s32 *)(actor + 0x64) = 0;
            *(u16 *)(actor + 0x190) = 0xd3;
            func_02036298(0x34b, 0x18, 0);
            break;
        case 0x353: {
            s32 linkedModelId = 0x354;
            *(s32 *)(actor + 0x64) = 100;
            func_02036298(linkedModelId, 100, 0);
            func_02036298(linkedModelId + 1, 100, 0);
            break;
        }
        case 0x35d:
            actor[0x192] = 100;
            *(s32 *)(actor + 0x64) = 0;
            *(u16 *)(actor + 0x190) = 0xd3;
            func_02036298(0x35f, 0x18, 0);
            break;
        }
        break;
    }
}

void func_02036298(s32 modelId, u8 value_192, s32 value_64) {
    /* Update three fields of the field actor selected by model ID, clearing field 0x190. */
    u8 *actor = func_020ddc08(modelId);
    actor[0x192] = value_192;
    *(s32 *)(actor + 0x64) = value_64;
    *(u16 *)(actor + 0x190) = 0;
}

void func_020362c0(s32 modelId, u8 value_192, u16 value_190, s32 value_64) {
    /* Set three fields of the field actor selected by model ID. */
    u8 *actor = func_020ddc08(modelId);
    actor[0x192] = value_192;
    *(u16 *)(actor + 0x190) = value_190;
    *(s32 *)(actor + 0x64) = value_64;
}

void func_020362e8(s32 arg0, s32 arg1) {
    u8 *p = func_020ddc08(arg0);
    *(s32 *)(p + 0xf8) = arg1;
}

/* Toggle the actor group's resource and display flags for this actor ID. */
void func_020362fc(s32 actorId, s32 enableFlags) {
    u8 *actor = func_020ddc08(actorId);
    if (enableFlags != 0) {
        *(u32 *)(actor + ACTOR_FLAGS_OFFSET) |= 2;
        actor[0xa1] |= 0x08;
        actor[0xa1] |= 0x20;
        return;
    }
    *(u32 *)(actor + ACTOR_FLAGS_OFFSET) &= ~2;
    actor[0xa1] &= 0xf7;
    actor[0xa1] &= 0xdf;
}

void func_02036348(s32 enableFlags) {
/* Apply the flag toggle to the actor group selected by the last matching leader. */
u8 *actor;
u8 *groupLeader=NULL;
actor=*(u8 **)(data_02160a6c+0xb8);
while(actor) {
switch(*(u16 *)(actor+0x8e)) {
case 0x321: case 0x32b: case 0x335: case 0x33f: case 0x349: case 0x35d:
groupLeader=actor; break;
}
actor=*(u8 **)(actor+0x174);
}
if(!groupLeader) return;
switch(*(u16 *)(groupLeader+0x8e)) {
case 0x321:
func_020362fc(0x321,enableFlags); func_020362fc(0x322,enableFlags); func_020362fc(0x323,enableFlags); break;
case 0x32b:
func_020362fc(0x32b,enableFlags); func_020362fc(0x32d,enableFlags); break;
case 0x335:
func_020362fc(0x335,enableFlags); func_020362fc(0x337,enableFlags); break;
case 0x33f:
func_020362fc(0x33f,enableFlags); func_020362fc(0x340,enableFlags); func_020362fc(0x341,enableFlags); break;
case 0x349:
func_020362fc(0x349,enableFlags); func_020362fc(0x34b,enableFlags); break;
case 0x35d:
func_020362fc(0x35d,enableFlags); func_020362fc(0x35f,enableFlags); break;
}
}

