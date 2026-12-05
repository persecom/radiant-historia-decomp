/* 10 functions from 0x02098268 to 0x02098A28 (main), found by ds-decomp. */
#include "common.h"
#include "battle_command.h"
#include "battle_search_ui.h"
#include "battle_tutorial.h"
#include "gx_registers.h"
extern u8 *data_02160244;
extern u32 data_02162868;
extern u32 data_0216bf84;
extern u8 *data_02160204;
extern u8 *data_02160120;
extern void func_0210968c(s32,s32,s32);
extern void func_02109790(s32);
extern void func_02108e54(s32);
extern void func_02098a28(void);
extern void func_02109264(s32);
extern void func_021089e8(s32,s32,s32);
extern void func_0210dc88(void);
extern void func_02108eec(s32,s32);
extern void func_02099480(void);
extern void func_020bd608(void);
extern void func_0205295c(void);
extern s32 func_020de3d8(void *);
extern void func_020b7350(s32);
extern u8 *data_02160a74;
extern void func_020e9384(void *);

typedef struct {
    u16 f0;
    u16 f1;
} Pair16;

extern s16 *data_0216011c;
extern Pair16 data_02141fdc[6];
extern Pair16 data_0214200c[8];
extern Pair16 data_0214202c[10];

/* Apply command restrictions for the current tutorial step and restore them on completion. */
void func_02098268(void) {
u8 *tutorial=(u8 *)data_0216011c;
switch(*(u16 *)(tutorial+BATTLE_TUTORIAL_STEP)) {
case 0: break;
case 1: tutorial[0x44]=1; *(u16 *)(tutorial+BATTLE_TUTORIAL_SELECTION_GATE)=5; *(u16 *)(tutorial+BATTLE_TUTORIAL_GATE_TIMER)=0; break;
case 2: *(u16 *)(tutorial+BATTLE_TUTORIAL_SELECTION_GATE)=1; *(u16 *)(data_02160a74+BATTLE_COMMAND_CONFIGURED_MASK)=2; break;
case 3: *(u16 *)(tutorial+BATTLE_TUTORIAL_SELECTION_GATE)=2; *(u16 *)(data_02160a74+0x1b8)=1; break;
case 4: *(u16 *)(tutorial+BATTLE_TUTORIAL_SELECTION_GATE)=3; *(u16 *)(data_02160a74+0x1ba)=2; break;
case 5: *(u16 *)(tutorial+BATTLE_TUTORIAL_SELECTION_GATE)=5; tutorial[0x45]=2; break;
case 6:
*(u16 *)(data_02160a74+BATTLE_COMMAND_CONFIGURED_MASK)=0xffff;
*(u16 *)(data_02160a74+BATTLE_COMMAND_ENABLED_MASK)=*(u16 *)(data_02160a74+BATTLE_COMMAND_CONFIGURED_MASK);
*(u16 *)(data_02160a74+0x1b8)=255;
*(u16 *)(data_02160a74+0x1ba)=7;
*(u32 *)(data_02160a74+0x58)&=~0x40000;
*(u16 *)(tutorial+BATTLE_TUTORIAL_SELECTION_GATE)=0;
*(u16 *)(data_02160244+0xf4)=0;
break;
}
}

/* Apply this tutorial step's command restrictions and restore them when it ends. */
void func_020983ac(void) {
u8 *tutorial=(u8 *)data_0216011c;
u8 **battleState=&data_02160a74;
switch(*(u16 *)(tutorial+BATTLE_TUTORIAL_STEP)) {
case 0: break;
case 1: *(u16 *)(tutorial+BATTLE_TUTORIAL_SELECTION_GATE)=2; *(u16 *)(*battleState+0x1b8)=1; (*battleState)[0x1c8]=2; break;
case 2: *(u16 *)(tutorial+BATTLE_TUTORIAL_SELECTION_GATE)=3; *(u16 *)(*battleState+0x1ba)=2; break;
case 3: *(u16 *)(tutorial+BATTLE_TUTORIAL_SELECTION_GATE)=1; *(u16 *)(*battleState+BATTLE_COMMAND_CONFIGURED_MASK)=1; break;
case 4: *(u16 *)(tutorial+BATTLE_TUTORIAL_SELECTION_GATE)=3; *(u16 *)(*battleState+0x1ba)=2; break;
case 5: *(u16 *)(tutorial+BATTLE_TUTORIAL_SELECTION_GATE)=4; *(u16 *)(tutorial+BATTLE_TUTORIAL_GATE_TIMER)=0; break;
case 6:
*(u16 *)(*battleState+BATTLE_COMMAND_CONFIGURED_MASK)=0xffff;
*(u16 *)(*battleState+BATTLE_COMMAND_ENABLED_MASK)=*(u16 *)(*battleState+BATTLE_COMMAND_CONFIGURED_MASK);
func_020e9384(***(void ****)(*battleState+BATTLE_SEARCH_UI_TURN));
*(u16 *)(*battleState+0x1b8)=255;
*(u16 *)(*battleState+0x1ba)=7;
(*battleState)[0x1c8]=0;
*(u16 *)(tutorial+BATTLE_TUTORIAL_SELECTION_GATE)=0;
break;
}
}

extern u8 *func_020ddb90(u16);
/* Apply selection-step command filters, restoring party actor flags when selection finishes. */
void func_020984e4(void) {
u8 **battleState=&data_02160a74;
s16 partySlot;
u8 *selectionState=(u8 *)data_0216011c;
switch(*(u16 *)(selectionState+0x2c)) {
case 0: break;
case 1: *(u16 *)(*battleState+BATTLE_COMMAND_CONFIGURED_MASK)=4; *(u16 *)(selectionState+0x38)=7; *(u16 *)(*battleState+0x1b8)=1; selectionState[0x46]=1; (*battleState)[BATTLE_SEARCH_UI_ACTOR_FILTER]=1; break;
case 2: *(u16 *)(selectionState+0x38)=1; *(u16 *)(*battleState+BATTLE_COMMAND_CONFIGURED_MASK)=4; break;
case 3: *(u16 *)(selectionState+0x38)=7; selectionState[0x46]=2; *(s8 *)(*battleState+BATTLE_SEARCH_UI_ACTOR_FILTER)=-1; break;
case 4: *(u16 *)(selectionState+0x38)=1; *(u16 *)(*battleState+0x1ba)=4; break;
case 5: *(u16 *)(selectionState+0x38)=4; *(u16 *)(selectionState+0x42)=0; selectionState[0x46]=0; *(u16 *)(*battleState+0x9c)=26; break;
case 6:
*(u16 *)(*battleState+0x9c)=2;
*(u16 *)(*battleState+BATTLE_COMMAND_CONFIGURED_MASK)=0xffff;
*(u16 *)(*battleState+BATTLE_COMMAND_ENABLED_MASK)=*(u16 *)(*battleState+BATTLE_COMMAND_CONFIGURED_MASK);
func_020e9384(***(void ****)(*battleState+BATTLE_SEARCH_UI_TURN));
*(u16 *)(*battleState+0x1b8)=255;
*(u16 *)(*battleState+0x1ba)=7;
(*battleState)[0x1c8]=0;
(*battleState)[BATTLE_SEARCH_UI_ACTOR_FILTER]=0;
*(u16 *)(selectionState+0x38)=0;
for(partySlot=0;partySlot<3;partySlot++) {
u8 *actor=func_020ddb90((u16)partySlot);
if(actor && (*(u32 *)(actor+BATTLE_ACTOR_FLAGS)&0x800)) *(u32 *)(actor+BATTLE_ACTOR_FLAGS)&=~0x800;
}
break;
}
}

void func_02098694(u32 step) {
    /* Load this tutorial step's value pair, leaving steps four and six unchanged. */
    u8 *tutorial = (u8 *)data_0216011c;
    BattleTutorialStepValues stepValues = *(const BattleTutorialStepValues *)data_0214200c;
    if (step == 4 || step == 6) {
        return;
    }
    u16 valueIndex = step * 2;
    s16 stepValue3A = stepValues.values[valueIndex];
    s16 stepValue3C = stepValues.values[valueIndex + 1];
    *(s16 *)(tutorial + BATTLE_TUTORIAL_STEP_VALUE_3A) = stepValue3A;
    *(s16 *)(tutorial + BATTLE_TUTORIAL_STEP_VALUE_3C) = stepValue3C;
}

/* Load this tutorial step's pair of values from the ten-step table. */
void func_02098710(u16 step) {
    u8 *tutorial = (u8 *)data_0216011c;
    BattleTutorialTenStepValues stepValues = *(const BattleTutorialTenStepValues *)data_0214202c;
    u16 valueIndex = step * 2;
    s16 stepValue3A = stepValues.values[valueIndex];
    s16 stepValue3C = stepValues.values[valueIndex + 1];
    *(s16 *)(tutorial + BATTLE_TUTORIAL_STEP_VALUE_3A) = stepValue3A;
    *(s16 *)(tutorial + BATTLE_TUTORIAL_STEP_VALUE_3C) = stepValue3C;
}

/* Load this tutorial step's pair of configuration values. */
void func_0209877c(u16 step) {
    u8 *tutorial = (u8 *)data_0216011c;
    BattleTutorialSixStepValues stepValues = *(const BattleTutorialSixStepValues *)data_02141fdc;
    u16 valueIndex = step * 2;
    s16 stepValue3A = stepValues.values[valueIndex];
    s16 stepValue3C = stepValues.values[valueIndex + 1];
    *(s16 *)(tutorial + BATTLE_TUTORIAL_STEP_VALUE_3A) = stepValue3A;
    *(s16 *)(tutorial + BATTLE_TUTORIAL_STEP_VALUE_3C) = stepValue3C;
}

extern Pair16 data_02141ff4[6];
/* Load this tutorial step's pair of values from the six-step table. */
void func_020987e8(u16 step) {
    u8 *tutorial = (u8 *)data_0216011c;
    struct StepValues { s16 values[12]; } stepValues = *(const struct StepValues *)data_02141ff4;
    u16 valueIndex = step * 2;
    s16 stepValue3A = stepValues.values[valueIndex];
    s16 stepValue3C = stepValues.values[valueIndex + 1];
    *(s16 *)(tutorial + BATTLE_TUTORIAL_STEP_VALUE_3A) = stepValue3A;
    *(s16 *)(tutorial + BATTLE_TUTORIAL_STEP_VALUE_3C) = stepValue3C;
}

extern Pair16 data_02141fc4[6];
/* Load this tutorial step's pair of configuration values. */
void func_02098854(u16 step) {
    u8 *tutorial = (u8 *)data_0216011c;
    BattleTutorialSixStepValues stepValues = *(const BattleTutorialSixStepValues *)data_02141fc4;
    u16 valueIndex = step * 2;
    s16 stepValue3A = stepValues.values[valueIndex];
    s16 stepValue3C = stepValues.values[valueIndex + 1];
    *(s16 *)(tutorial + BATTLE_TUTORIAL_STEP_VALUE_3A) = stepValue3A;
    *(s16 *)(tutorial + BATTLE_TUTORIAL_STEP_VALUE_3C) = stepValue3C;
}

void func_020988c0(void) {
    /* Reset main BG3 scrolling and enable all backgrounds and sprites. */
    *(volatile u32 *)GX_REG_BG3_SCROLL = 0;
    *(volatile u32 *)GX_REG_DISPCNT = (*(volatile u32 *)GX_REG_DISPCNT & ~GX_DISPLAY_PLANES_MASK) | GX_DISPLAY_PLANES_MASK;
}

/* Run the battle results scene with music transitions, then select the next scene. */
s32 func_020988e8(void) {
    s32 nextScene = 0;
    s32 screenMask = 3, enabled = 1;
    data_02162868 = enabled; data_0216bf84 = nextScene;
    func_0210968c(screenMask, -16, enabled);
    func_02109790(screenMask);
    func_02108e54(enabled);
    func_02098a28();
    data_02160204[0x123] = nextScene;
    func_02109264(enabled);
    func_021089e8(enabled, 0x15, enabled);
    func_0210968c(screenMask, nextScene, enabled);
    func_02109790(screenMask);
    for (;;) { if (*(u32 *)(data_02160120 + BATTLE_RESULTS_FINISHED) != 0) break; func_0210dc88(); }
    {
        s32 screenMask = 3, enabled = 1;
        func_0210968c(screenMask, -16, enabled);
        func_02109790(screenMask);
        func_02108eec(enabled, 0x1000);
    }
    func_02099480();
    func_0210dc88();
    func_020bd608();
    func_0205295c();
    if (data_02160204[BATTLE_RESULTS_OUTCOME] == 1) nextScene = 5;
    else if (data_02160204[BATTLE_RESULTS_OUTCOME] == 0) nextScene = 2;
    if (*(void **)(data_02160204 + BATTLE_RESULTS_PENDING_ACTORS) != 0 && func_020de3d8(*(void **)(data_02160204 + BATTLE_RESULTS_PENDING_ACTORS))) {
        func_020b7350(nextScene); nextScene = 30;
    }
    data_02162868 = 0;
    return nextScene;
}

