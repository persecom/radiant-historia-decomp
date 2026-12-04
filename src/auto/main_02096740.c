/* 7 functions from 0x02096740 to 0x02097358 (main), found by ds-decomp. */
#include "common.h"
#include "battle_ui_palette.h"
#include "battle_tutorial.h"
extern u32 data_02155c3c;
extern u8 *data_02160a74,*data_02160244;
extern void func_02097358(void);
extern void func_02097fb4(void);
extern void *func_0210c594(u32,u32);
extern void func_0210d9e4(void *);
extern void func_0210db70(void *);
extern void battle_ui_setup_panel(void *,int);
extern u8 *data_02160110;
extern u8 *func_020936f8(u16, int, int, int, int, int, int);
extern void func_020938b0(void *, int, int);
extern void func_020934ac(void *);
extern u8 *data_02160090;
extern void func_0209368c(u16, u8, int);

typedef struct {
    u8 pad[0x14];
    u8 *unk14;
    u8 pad18[0x18];
    void *unk30;
    void *unk34;
} Unk_0206011c;

extern Unk_0206011c *data_0216011c;
extern void func_0210da14(void *);
extern void func_0210dba0(void *);
extern void func_0210c5dc(void *);

/* Dim or restore matching combatant displays after the first matching display. */
void func_02096740(u8 *entry, int paletteMode) {
    u8 *combatant = *(u8 **)entry;
    u16 displayId;
    u16 seen = 0;
    if (!entry) entry = *(u8 **)(data_02160090 + 8);
    while (entry) {
        u8 *display = *(u8 **)(entry + BATTLE_PALETTE_ENTRY_DISPLAY);
        if (display) {
            if (*(u8 **)entry == combatant && seen == 0) seen++;
            else if (*(u8 **)entry == combatant && seen == 1) {
                displayId = **(u16 **)(display + 8);
                if (paletteMode == 0) {
                    func_0209368c(displayId,5,13); func_0209368c(displayId,5,2); func_0209368c(displayId,5,124); func_0209368c(displayId,5,125);
                    func_0209368c(displayId,combatant[BATTLE_PALETTE_COMBATANT_SLOT]+6,6);
                } else if (paletteMode == 1) {
                    func_0209368c(displayId,0,13); func_0209368c(displayId,0,2); func_0209368c(displayId,0,124); func_0209368c(displayId,0,125);
                    func_0209368c(displayId,combatant[BATTLE_PALETTE_COMBATANT_SLOT]+13,6);
                }
            }
        }
        entry = *(u8 **)(entry+BATTLE_PALETTE_ENTRY_NEXT);
    }
}

/* Update combatant display palettes for normal, party-dimmed, or selected-combatant mode, skipping the first entry. */
void func_02096880(u8 *entry, u32 paletteMode, u8 *selectedCombatant) {
    u8 *combatant;
    u16 displayId;
    u16 entryIndex = 0;

    if (entry == NULL) {
        entry = *(u8 **)(data_02160090 + 8);
    }

    while (entry != NULL) {
        u8 *display = *(u8 **)(entry + BATTLE_PALETTE_ENTRY_DISPLAY);
        if (display != NULL && entryIndex != 0) {
            if (paletteMode == BATTLE_PALETTE_PARTY_DIM || paletteMode == BATTLE_PALETTE_NORMAL) {
                combatant = *(u8 **)entry;
                if (**(u8 **)(combatant + BATTLE_PALETTE_COMBATANT_DATA) == 0) {
                    displayId = **(u16 **)(display + 8);
                    if (paletteMode == BATTLE_PALETTE_PARTY_DIM) {
                        func_0209368c(displayId, 5, 0xd);
                        func_0209368c(displayId, 5, 2);
                        func_0209368c(displayId, 5, 0x7c);
                        func_0209368c(displayId, 5, 0x7d);
                        func_0209368c(displayId, *(u8 *)(combatant + BATTLE_PALETTE_COMBATANT_SLOT) + 6, 6);
                    } else if (paletteMode == BATTLE_PALETTE_NORMAL) {
                        func_0209368c(displayId, 0, 0xd);
                        func_0209368c(displayId, 0, 2);
                        func_0209368c(displayId, 0, 0x7c);
                        func_0209368c(displayId, 0, 0x7d);
                        func_0209368c(displayId, *(u8 *)(combatant + BATTLE_PALETTE_COMBATANT_SLOT) + 0xd, 6);
                    }
                } else if (**(u8 **)(combatant + BATTLE_PALETTE_COMBATANT_DATA) == 1) {
                    u16 enemyDisplayId = **(u16 **)(display + 8);
                    if (paletteMode == BATTLE_PALETTE_NORMAL) {
                        func_0209368c(enemyDisplayId, 0, 4);
                        func_0209368c(enemyDisplayId, 0, 5);
                        func_0209368c(enemyDisplayId, 0, 0x7c);
                        func_0209368c(enemyDisplayId, 0, 0x7d);
                    }
                }
            } else if (paletteMode == BATTLE_PALETTE_SELECTED_DIM) {
                u8 combatantType;
                combatant = *(u8 **)entry;
                combatantType = **(u8 **)(combatant + BATTLE_PALETTE_COMBATANT_DATA);
                if (combatantType == 1 || combatant == selectedCombatant) {
                    displayId = **(u16 **)(display + 8);
                    if (combatantType == 0) {
                        func_0209368c(displayId, 5, 0xd);
                        func_0209368c(displayId, 5, 2);
                        func_0209368c(displayId, 5, 0x7c);
                        func_0209368c(displayId, 5, 0x7d);
                        func_0209368c(displayId, *(u8 *)(combatant + BATTLE_PALETTE_COMBATANT_SLOT) + 6, 6);
                    } else if (combatantType == 1) {
                        func_0209368c(displayId, 5, 4);
                        func_0209368c(displayId, 5, 5);
                        func_0209368c(displayId, 5, 0x7c);
                        func_0209368c(displayId, 5, 0x7d);
                    }
                }
            }
        }
        entryIndex++;
        entry = *(u8 **)(entry + BATTLE_PALETTE_ENTRY_NEXT);
    }
}

/* Set combatant display palettes for dimmed or normal mode, skipping the first entry and optionally the selected combatant. */
void func_02096ad4(u8 *entry, u8 *selectedCombatant, s32 paletteMode) {
    u8 *combatant;
    u16 displayId;
    u16 entryIndex = 0;

    if (entry == NULL) {
        entry = *(u8 **)(data_02160090 + 8);
    }

    while (entry != NULL) {
        u8 *display = *(u8 **)(entry + BATTLE_PALETTE_ENTRY_DISPLAY);
        if (display != NULL && entryIndex != 0) {
            combatant = *(u8 **)entry;
            if (**(u8 **)(combatant + BATTLE_PALETTE_COMBATANT_DATA) == 0) {
                displayId = **(u16 **)(display + 8);
                if (paletteMode == BATTLE_PALETTE_PARTY_DIM && selectedCombatant != combatant) {
                    func_0209368c(displayId, 5, 0xd);
                    func_0209368c(displayId, 5, 2);
                    func_0209368c(displayId, 5, 0x7c);
                    func_0209368c(displayId, 5, 0x7d);
                    func_0209368c(displayId, *(u8 *)(combatant + BATTLE_PALETTE_COMBATANT_SLOT) + 6, 6);
                } else if (paletteMode == BATTLE_PALETTE_NORMAL) {
                    func_0209368c(displayId, 0, 0xd);
                    func_0209368c(displayId, 0, 2);
                    func_0209368c(displayId, 0, 0x7c);
                    func_0209368c(displayId, 0, 0x7d);
                    func_0209368c(displayId, *(u8 *)(combatant + BATTLE_PALETTE_COMBATANT_SLOT) + 0xd, 6);
                } else if (paletteMode == BATTLE_PALETTE_SELECTED_DIM) {
                    func_0209368c(displayId, 5, 0xd);
                    func_0209368c(displayId, 5, 2);
                    func_0209368c(displayId, 5, 0x7c);
                    func_0209368c(displayId, 5, 0x7d);
                    func_0209368c(displayId, *(u8 *)(combatant + BATTLE_PALETTE_COMBATANT_SLOT) + 6, 6);
                }
            } else if (**(u8 **)(combatant + BATTLE_PALETTE_COMBATANT_DATA) == 1) {
                u16 enemyDisplayId = **(u16 **)(display + 8);
                if (paletteMode == BATTLE_PALETTE_PARTY_DIM) {
                    func_0209368c(enemyDisplayId, 5, 4);
                    func_0209368c(enemyDisplayId, 5, 5);
                    func_0209368c(enemyDisplayId, 5, 0x7c);
                    func_0209368c(enemyDisplayId, 5, 0x7d);
                } else if (paletteMode == BATTLE_PALETTE_NORMAL) {
                    func_0209368c(enemyDisplayId, 0, 4);
                    func_0209368c(enemyDisplayId, 0, 5);
                    func_0209368c(enemyDisplayId, 0, 0x7c);
                    func_0209368c(enemyDisplayId, 0, 0x7d);
                }
            }
        }
        entryIndex++;
        entry = *(u8 **)(entry + BATTLE_PALETTE_ENTRY_NEXT);
    }
}

/* Rebuild the temporary three-sprite overlay for the specified combatant. */
void func_02096cfc(u8 *combatant){
u8 *spriteGroup;
if(*(u8 **)(data_02160110+BATTLE_OVERLAY_ACTIVE_GROUP)==0){
spriteGroup=func_020936f8(14,BATTLE_OVERLAY_GROUP_KEY,0,0,3,2,13);
func_020938b0(spriteGroup,1,13);
spriteGroup=func_020936f8(16,BATTLE_OVERLAY_GROUP_KEY,0,0,4,4,2);
func_020938b0(spriteGroup,1,2);
spriteGroup=func_020936f8((u16)(combatant[BATTLE_PALETTE_COMBATANT_SLOT]+1),BATTLE_OVERLAY_GROUP_KEY,0,0,2,4,6);
func_020938b0(spriteGroup,1,6);
*(u8 **)(spriteGroup+BATTLE_OVERLAY_COMBATANT)=combatant;
*(u8 **)(data_02160110+BATTLE_OVERLAY_ACTIVE_GROUP)=spriteGroup;
}else{
func_020934ac(*(u8 **)(data_02160110+BATTLE_OVERLAY_ACTIVE_GROUP));
spriteGroup=func_020936f8(14,BATTLE_OVERLAY_GROUP_KEY,0,0,3,2,13);
func_020938b0(spriteGroup,1,13);
spriteGroup=func_020936f8(16,BATTLE_OVERLAY_GROUP_KEY,0,0,4,4,2);
func_020938b0(spriteGroup,1,2);
spriteGroup=func_020936f8((u16)(combatant[BATTLE_PALETTE_COMBATANT_SLOT]+1),BATTLE_OVERLAY_GROUP_KEY,0,0,2,4,6);
func_020938b0(spriteGroup,1,6);
*(u8 **)(spriteGroup+BATTLE_OVERLAY_COMBATANT)=combatant;
*(u8 **)(data_02160110+BATTLE_OVERLAY_ACTIVE_GROUP)=spriteGroup;
}
}

extern void *func_02093658(int);
extern void func_02093424(void *, int);
void func_02096e94(void) {
    /* Build and position the twelve parts of battle UI group 30, initially hidden. */
    void *group;
    group = func_020936f8(0x13, BATTLE_UI_GROUP_30, 0, 0, 1, BATTLE_UI_PART_PRIMARY, 0x60);
    func_020938b0(group, BATTLE_UI_LAYOUT_15, 0x60);
    group = func_020936f8(0x14, BATTLE_UI_GROUP_30, 0, 0, 1, BATTLE_UI_PART_SECONDARY, 0x61);
    func_020938b0(group, BATTLE_UI_LAYOUT_15, 0x61);
    group = func_020936f8(0x15, BATTLE_UI_GROUP_30, 0, 0, 2, BATTLE_UI_PART_PRIMARY, 0x62);
    func_020938b0(group, BATTLE_UI_LAYOUT_15, 0x62);
    group = func_020936f8(0x17, BATTLE_UI_GROUP_30, 0, 0, 2, BATTLE_UI_PART_PRIMARY, 0x66);
    func_020938b0(group, BATTLE_UI_LAYOUT_15, 0x66);
    group = func_020936f8(0x15, BATTLE_UI_GROUP_30, 0, 0, 2, BATTLE_UI_PART_SECONDARY, 0x63);
    func_020938b0(group, BATTLE_UI_LAYOUT_15, 0x63);
    group = func_020936f8(0x17, BATTLE_UI_GROUP_30, 0, 0, 2, BATTLE_UI_PART_SECONDARY, 0x67);
    func_020938b0(group, BATTLE_UI_LAYOUT_15, 0x67);
    group = func_020936f8(0x15, BATTLE_UI_GROUP_30, 0, 0, 2, BATTLE_UI_PART_SECONDARY, 0x64);
    func_020938b0(group, BATTLE_UI_LAYOUT_15, 0x64);
    group = func_020936f8(0x17, BATTLE_UI_GROUP_30, 0, 0, 2, BATTLE_UI_PART_SECONDARY, 0x68);
    func_020938b0(group, BATTLE_UI_LAYOUT_15, 0x68);
    group = func_020936f8(0x16, BATTLE_UI_GROUP_30, 0, 0, 2, BATTLE_UI_PART_SECONDARY, 0x65);
    func_020938b0(group, BATTLE_UI_LAYOUT_15, 0x65);
    group = func_020936f8(0x18, BATTLE_UI_GROUP_30, 0, 0, 2, BATTLE_UI_PART_SECONDARY, 0x69);
    func_020938b0(group, BATTLE_UI_LAYOUT_15, 0x69);
    group = func_020936f8(0x1e, BATTLE_UI_GROUP_30, 0, 0, 0, BATTLE_UI_PART_SECONDARY, 0x74);
    func_020938b0(group, BATTLE_UI_LAYOUT_15, 0x74);
    group = func_020936f8(0x1f, BATTLE_UI_GROUP_30, 0, 0, 0, BATTLE_UI_PART_SECONDARY, 0x75);
    func_020938b0(group, BATTLE_UI_LAYOUT_15, 0x75);
    group = func_02093658(BATTLE_UI_GROUP_30);
    func_02093424(group, 0);
}

/* Create the battle tutorial overlay, its two-choice prompt, and message panels. */
void func_02097114(void) {
    u8 *choices;
    u16 choiceIndex;
    if (data_0216011c) return;
    data_0216011c = func_0210c594(0x48, data_02155c3c);
    *(void (**)(void))data_0216011c = func_02097358;
    *(u32 *)((u8 *)data_0216011c + 4) = 0x3f3;
    func_0210d9e4(data_0216011c);
    *(void (**)(void))((u8 *)data_0216011c + 0x14) = func_02097fb4;
    *(u32 *)((u8 *)data_0216011c + 0x18) = 0x3e9;
    func_0210db70((u8 *)data_0216011c + 0x14);
    *(u16 *)((u8 *)data_0216011c + 0x2a) = BATTLE_TUTORIAL_PROMPT;
    *(u16 *)((u8 *)data_0216011c + 0x2c) = 0;
    choices = func_0210c594(0x9c, data_02155c3c);
    for (choiceIndex = 0; choiceIndex < 2; choiceIndex++) {
        choices[3 + choiceIndex] = 1;
        choices[0]++;
    }
    data_0216011c->unk30 = choices;
    data_0216011c->unk34 = func_0210c594(0xa4, data_02155c3c);
    battle_ui_setup_panel(*(void **)(data_02160a74 + 0x88), 3);
    battle_ui_setup_panel(*(void **)(data_02160a74 + 0x8c), 3);
    switch (*(u16 *)(data_02160244 + 0xf4)) {
    case 3:
        battle_ui_setup_panel(*(void **)(data_02160a74 + 0x90), 15);
        battle_ui_setup_panel(*(void **)(data_02160a74 + 0x84), 7);
        break;
    case 4:
        battle_ui_setup_panel(*(void **)(data_02160a74 + 0x90), 16);
        battle_ui_setup_panel(*(void **)(data_02160a74 + 0x84), 8);
        break;
    case 5:
        battle_ui_setup_panel(*(void **)(data_02160a74 + 0x90), 17);
        battle_ui_setup_panel(*(void **)(data_02160a74 + 0x84), 9);
        break;
    }
    *(u32 *)(data_02160a74 + 0x58) |= BATTLE_TUTORIAL_PROMPT_VISIBLE;
}

/* Unregister the tutorial tasks and release the overlay's choices and message buffers. */
void func_020972cc(void) {
    BattleTutorialOverlay **overlay = (BattleTutorialOverlay **)&data_0216011c;
    if (*overlay == NULL) {
        return;
    }
    func_0210da14(*overlay);
    func_0210dba0((u8 *)*overlay + BATTLE_TUTORIAL_DRAW_TASK);
    if ((*overlay)->choices != NULL) {
        func_0210c5dc((*overlay)->choices);
        (*overlay)->choices = NULL;
    }
    overlay = (BattleTutorialOverlay **)&data_0216011c;
    if ((*overlay)->messagePanel != NULL) {
        func_0210c5dc((*overlay)->messagePanel);
        (*overlay)->messagePanel = NULL;
    }
    overlay = (BattleTutorialOverlay **)&data_0216011c;
    if (*overlay != NULL) {
        func_0210c5dc(*overlay);
        *overlay = NULL;
    }
}
