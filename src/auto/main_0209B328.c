/* 13 functions from 0x0209B328 to 0x0209C2AC (main), found by ds-decomp. */
#include "common.h"
#include "quad_renderer.h"
typedef struct { u16 unk[10]; } Unk20;
typedef struct { s16 data[1080]; } Unk870;
extern const Unk20 data_0214209c;
extern const Unk20 data_021420c4;
extern const Unk20 data_021420d8;
extern const Unk870 data_02142344;
extern void func_021167f0(void *, void *);
extern void func_020a3bbc(s32);
extern void func_021098ac(void *);

extern u32 data_02155c3c;
extern u8 *data_02160120;
extern void *func_0210c594(u32, u32);
extern void func_021167ac(void *, s32);
extern void func_0209b194(s32);
extern void func_0210d27c(s32);
extern u8 *func_0209ac14(void);
extern void *func_0209c14c(u16);
extern void func_0209acdc(void *, s32);

extern void linked_list_remove(void *, void *);
extern void func_0210c5dc(void *);
extern u16 func_0209ac28(void *, u16);
extern void func_0210d448(void);
#pragma opt_propagation off
/* Animate experience awards, level gains, and learned skills, then advance the results phase. */
void func_0209b328(void) {
    u8 *results = data_02160120;
    u8 *member = func_0209ac14();

    while (member != NULL) {
        s16 level = *(s16 *)(member + RESULT_LEVEL);
        if (level > 50) {
            *(s32 *)(member + RESULT_EXP_ANIMATED) += level * 8;
        } else if (level > 10) {
            *(s32 *)(member + RESULT_EXP_ANIMATED) += level * 4;
        } else {
            *(s32 *)(member + RESULT_EXP_ANIMATED) += level * 2;
        }

        {
            s32 pendingExperience = *(volatile s32 *)(member + RESULT_EXP_PENDING);
            if (*(s32 *)(member + RESULT_EXP_ANIMATED) >= pendingExperience) {
                *(u32 *)(member + RESULT_EXP_TOTAL) += *(u32 *)(member + RESULT_EXP_PENDING);
                *(s32 *)(member + RESULT_EXP_PENDING) = 0;
                *(s32 *)(member + RESULT_EXP_ANIMATED) = 0;
                if (*(s32 *)(member + RESULT_EXP_DEFERRED) == 0) {
                    *(s16 *)(results + BATTLE_RESULTS_PHASE_COUNTER) += 1;
                }
            }
        }

        if (member[RESULT_FLASH_STATE] == 0) {
            member[RESULT_FLASH_STATE] |= 1;
        } else if (member[RESULT_FLASH_STATE] & 1) {
            *(s16 *)(member + RESULT_FLASH_INTENSITY) += 5;
            if (*(s16 *)(member + RESULT_FLASH_INTENSITY) > 17) {
                member[RESULT_FLASH_STATE] = 0;
                member[RESULT_FLASH_STATE] |= 2;
                *(s16 *)(member + RESULT_FLASH_INTENSITY) = 31;
            }
        } else if (member[RESULT_FLASH_STATE] & 2) {
            *(s16 *)(member + RESULT_FLASH_INTENSITY) -= 2;
            if (*(s16 *)(member + RESULT_FLASH_INTENSITY) < 1) {
                *(s16 *)(member + RESULT_FLASH_INTENSITY) = 0;
                *(s32 *)(member + RESULT_EXP_PENDING) += *(s32 *)(member + RESULT_EXP_DEFERRED);
                *(s32 *)(member + RESULT_EXP_DEFERRED) = 0;
            }
        }

        {
            s16 currentLevel = *(s16 *)(member + RESULT_LEVEL);
            if ((u32)(*(s32 *)(member + RESULT_EXP_TOTAL) + *(s32 *)(member + RESULT_EXP_ANIMATED)) >= *(u32 *)(results + (member[0] * BATTLE_RESULTS_MAX_LEVEL + currentLevel) * 4 + BATTLE_RESULTS_EXP_THRESHOLDS)) {
                if (currentLevel < BATTLE_RESULTS_MAX_LEVEL) {
                    u16 skill;
                    *(s16 *)(member + RESULT_LEVEL) = currentLevel + 1;
                    *(u16 *)(member + RESULT_LEVEL_FLAGS) |= 1;
                    skill = func_0209ac28(member, *(u16 *)(member + RESULT_LEVEL));
                    if (skill != 0) {
                        u16 *skillNode = (u16 *)func_0210c594(0xc, data_02155c3c);
                        *skillNode = skill;
                        func_021167f0(member + 0x3c, skillNode);
                        *(u16 *)(member + RESULT_LEVEL_FLAGS) |= 2;
                    }
                }
            }
        }

        member = *(u8 **)(member + RESULT_NEXT);
    }

    if (results[BATTLE_RESULTS_PARTY_COUNT] == *(s16 *)(results + BATTLE_RESULTS_PHASE_COUNTER)) {
        s16 leveledCount = 0;
        u8 *leveledMember = func_0209ac14();
        func_0210d448();
        while (leveledMember != NULL) {
            if (*(u16 *)(leveledMember + RESULT_LEVEL_FLAGS) & 1) {
                u8 *levelLabel = (u8 *)func_0209c14c((u16)(leveledMember[0] + 0x34));
                *(u16 *)(levelLabel + 2) |= 1;
                leveledCount++;
            }
            leveledMember = *(u8 **)(leveledMember + RESULT_NEXT);
        }
        if (leveledCount != 0) {
            func_0209b194(4);
            func_0210d27c(0x9a);
        } else {
            func_0209b194(7);
        }
    }
    *(s16 *)(results + BATTLE_RESULTS_PHASE_COUNTER) = 0;
}
#pragma opt_propagation on
void func_0209b570(void) {
    /* Animate the level-up transition and advance to applying levels after its delay. */
    u8 *results = data_02160120;
    *(s8 *)(results + BATTLE_RESULTS_LEVEL_FRAME) += 1;
    *(s8 *)(results + BATTLE_RESULTS_LEVEL_FRAME) %= BATTLE_RESULTS_LEVEL_FRAME_COUNT;
    *(s16 *)(results + BATTLE_RESULTS_LEVEL_PROGRESS) += BATTLE_RESULTS_LEVEL_PROGRESS_STEP;
    if (*(s16 *)(results + BATTLE_RESULTS_LEVEL_PROGRESS) > BATTLE_RESULTS_LEVEL_PROGRESS_MAX) {
        *(s16 *)(results + BATTLE_RESULTS_LEVEL_PROGRESS) = BATTLE_RESULTS_LEVEL_PROGRESS_MAX;
        if (*(s16 *)(results + BATTLE_RESULTS_UNK_5A) == 0) {
            *(s16 *)(results + BATTLE_RESULTS_UNK_5A) = 1;
        }
    }
    *(s16 *)(results + BATTLE_RESULTS_PHASE_COUNTER) += 2;
    if (*(s16 *)(results + BATTLE_RESULTS_PHASE_COUNTER) > BATTLE_RESULTS_LEVEL_DELAY) {
        func_0209b194(BATTLE_RESULTS_PHASE_APPLY_LEVELS);
    }
}

/* Apply level gains, then switch result widgets to learned skills after the transition delay. */
void func_0209b5fc(void) {
    u8 *results = data_02160120;
    u8 membersWithSkills;
    u8 *member;

    if ((*(u16 *)(results + BATTLE_RESULTS_LEVEL_TRANSITION_FLAGS) & 1) == 0) {
        *(u16 *)(results + BATTLE_RESULTS_LEVEL_TRANSITION_FLAGS) |= 1;
        *(u16 *)(results + BATTLE_RESULTS_LEVEL_TRANSITION_FLAGS) |= 2;
        member = func_0209ac14();
        while (member != NULL) {
            if (*(u16 *)(member + RESULT_LEVEL_FLAGS) & 1) {
                func_0209acdc(member, 0);
            }
            member = *(u8 **)(member + RESULT_NEXT);
        }
    }
    *(s16 *)(results + BATTLE_RESULTS_PHASE_COUNTER) += 4;
    if (*(s16 *)(results + BATTLE_RESULTS_PHASE_COUNTER) <= 30) {
        return;
    }
    membersWithSkills = 0;
    member = func_0209ac14();
    while (member != NULL) {
        if (*(u16 *)(member + RESULT_LEVEL_FLAGS) & 2) {
            *(u16 *)((u8 *)func_0209c14c((u16)(member[0] + 0x37)) + 2) |= 1;
            *(u16 *)((u8 *)func_0209c14c((u16)(member[0] + 0x3a)) + 2) |= 1;
            *(u16 *)((u8 *)func_0209c14c((u16)(member[0] + 0x3d)) + 2) |= 1;
            *(u16 *)((u8 *)func_0209c14c((u16)(member[0] + 0x40)) + 2) |= 1;
            *(u16 *)((u8 *)func_0209c14c((u16)(member[0] + 0x2b)) + 2) &= ~1;
            *(u16 *)((u8 *)func_0209c14c((u16)(member[0] + 0x2e)) + 2) &= ~1;
            *(u16 *)((u8 *)func_0209c14c((u16)(member[0] + 0x34)) + 2) &= ~1;
            *(u16 *)((u8 *)func_0209c14c((u16)(member[0] + 0x31)) + 2) &= ~1;
            membersWithSkills++;
            *(u16 *)(member + RESULT_LEVEL_FLAGS) |= 8;
        }
        member = *(u8 **)(member + RESULT_NEXT);
    }
    if (membersWithSkills != 0) {
        func_0209b194(6);
    } else {
        func_0209b194(7);
    }
}

extern u8 *func_0209ac14(void);
extern void *func_020bd490(s32, u8);
extern s32 func_02065884(void *, u16);
extern s32 func_02065958(void *, u16);
extern void func_0209ca18(void *, void *, s32, s32, s16, s32);
extern void *func_0209c14c(u16);
extern void func_0210d27c(s32);
extern void func_0209c94c(void *, void *);
/* Display learned skills one at a time for each party member, then advance the results phase. */
void func_0209b7e4(void) {
    u8 *results = data_02160120;
    u8 *member;
    u8 *skill;
    u16 finishedMembers = 0;

    member = func_0209ac14();
    while (member != NULL) {
        skill = *(u8 **)(member + RESULT_LEARNED_SKILLS);
        if (skill != NULL) {
            if (*(s16 *)(skill + 2) == 0) {
                s32 skillGraphic = func_02065884(func_020bd490(1, member[0]), *(u16 *)skill);
                s32 skillCategory = func_02065958(func_020bd490(1, member[0]), *(u16 *)skill);
                u8 *categoryWidget;
                func_0209ca18(*(void **)(member + BATTLE_RESULTS_PARTY_WIDGET), *(void **)(results + BATTLE_RESULTS_MAIN_PANEL), skillGraphic, 0x94, (s16)(member[0] * BATTLE_RESULTS_ROW_HEIGHT + 0x34), 100);
                categoryWidget = (u8 *)func_0209c14c((u16)(member[0] + 0x43));
                *(u16 *)(categoryWidget + 2) |= 1;
                if (skillCategory == 0) {
                    *(u16 *)(categoryWidget + 4) = 10;
                } else if (skillCategory == 1) {
                    *(u16 *)(categoryWidget + 4) = 11;
                } else if (skillCategory == 2) {
                    *(u16 *)(categoryWidget + 4) = 12;
                } else if (skillCategory == 3) {
                    *(u16 *)(categoryWidget + 4) = 13;
                }
                func_0210d27c(0x9a);
            }
            *(s16 *)(skill + 2) += 6;
            if (*(s16 *)(skill + 2) > 50) {
                *(s16 *)(skill + 2) = 50;
                func_0209c94c(member, skill);
            }
        } else {
            finishedMembers++;
        }
        member = *(u8 **)(member + RESULT_NEXT);
    }
    if (finishedMembers != results[BATTLE_RESULTS_PARTY_COUNT]) {
        return;
    }
    *(s16 *)(results + BATTLE_RESULTS_PHASE_COUNTER) += 10;
    if (*(s16 *)(results + BATTLE_RESULTS_PHASE_COUNTER) <= 50) {
        return;
    }
    func_0209b194(7);
}

s32 func_0201fd28(s32,s32);
void func_021099f8(void *);
/* Draw the experience fill, blinking it during a level gain. */
void func_0209b974(s32 x, s32 y, s32 earnedExperience, s32 requiredExperience, u16 *quad, u8 blink) {
    u16 fillWidth;
    *(volatile u32 *)QUAD_GX_POLYGON_ATTR = RESULTS_EXP_BAR_POLYGON_ATTR;
    fillWidth = func_0201fd28(earnedExperience * RESULTS_EXP_BAR_WIDTH, requiredExperience);
    if (blink == 0) {
        quad[SOLID_QUAD_WIDTH] = fillWidth; quad[SOLID_QUAD_HEIGHT] = RESULTS_EXP_BAR_HEIGHT; quad[SOLID_QUAD_COLOR] = RESULTS_EXP_BAR_COLOR; quad[SOLID_QUAD_X] = x + 1; quad[SOLID_QUAD_Y] = y + 1; quad[SOLID_QUAD_Z] = RESULTS_EXP_BAR_Z;
        func_021099f8(quad);
    } else if (*(s8 *)(data_02160120 + RESULTS_EXP_BAR_BLINK_PHASE) < 2) {
        quad[SOLID_QUAD_WIDTH] = fillWidth; quad[SOLID_QUAD_HEIGHT] = RESULTS_EXP_BAR_HEIGHT; quad[SOLID_QUAD_COLOR] = RESULTS_EXP_BAR_COLOR; quad[SOLID_QUAD_X] = x + 1; quad[SOLID_QUAD_Y] = y + 1; quad[SOLID_QUAD_Z] = RESULTS_EXP_BAR_Z;
        func_021099f8(quad);
    }
}

/* Draw a right-aligned decimal number using large, small, or small suffixed digits. */
void func_0209ba4c(u16 rightX, u16 y, u16 depth, s32 value, s32 numberStyle, u8 alpha) {
 Unk20 digitQuad = data_021420c4;
 s32 smallDigitHeight=9;
 s16 digitWidth;
 REG_G3_POLYGON_ATTR = (alpha << 16) | 0x80;
 func_020a3bbc(smallDigitHeight);
 digitQuad.unk[QUAD_DESC_POSITION_Z] = depth;
 digitWidth = 0;
 if(numberStyle==0) {
 digitQuad.unk[QUAD_DESC_TEXTURE_X]=digitWidth; digitQuad.unk[QUAD_DESC_TEXTURE_Y]=digitWidth; digitWidth=12; digitQuad.unk[QUAD_DESC_TEXTURE_WIDTH]=digitWidth; digitQuad.unk[QUAD_DESC_TEXTURE_HEIGHT]=17; digitQuad.unk[QUAD_DESC_DISPLAY_WIDTH]=digitWidth; digitQuad.unk[QUAD_DESC_DISPLAY_HEIGHT]=17; 
 } else if(numberStyle==1) {
 digitQuad.unk[QUAD_DESC_TEXTURE_X]=digitWidth; digitQuad.unk[QUAD_DESC_TEXTURE_Y]=17; digitWidth=7; digitQuad.unk[QUAD_DESC_TEXTURE_WIDTH]=digitWidth; digitQuad.unk[QUAD_DESC_TEXTURE_HEIGHT]=smallDigitHeight; digitQuad.unk[QUAD_DESC_DISPLAY_WIDTH]=digitWidth; digitQuad.unk[QUAD_DESC_DISPLAY_HEIGHT]=smallDigitHeight;
 } else if(numberStyle==2) {
 func_020a3bbc(26);
 digitQuad.unk[QUAD_DESC_TEXTURE_X]=digitWidth; digitQuad.unk[QUAD_DESC_TEXTURE_Y]=17; digitWidth=7; digitQuad.unk[QUAD_DESC_TEXTURE_WIDTH]=digitWidth; digitQuad.unk[QUAD_DESC_TEXTURE_HEIGHT]=smallDigitHeight; digitQuad.unk[QUAD_DESC_DISPLAY_WIDTH]=digitWidth; digitQuad.unk[QUAD_DESC_DISPLAY_HEIGHT]=smallDigitHeight;
 }
 if(numberStyle==0) {
 digitQuad.unk[QUAD_DESC_POSITION_X]=rightX-digitWidth*2; digitQuad.unk[QUAD_DESC_POSITION_Y]=y; digitQuad.unk[QUAD_DESC_TEXTURE_X]=digitWidth*(s16)((value/10)%10); func_021098ac(&digitQuad);
 digitQuad.unk[QUAD_DESC_POSITION_X]=rightX-digitWidth; digitQuad.unk[QUAD_DESC_POSITION_Y]=y; digitQuad.unk[QUAD_DESC_TEXTURE_X]=digitWidth*(s16)(value%10); func_021098ac(&digitQuad);
 } else {
 s16 placeValue=1;
 s16 digitIndex=0;
 do {
 digitQuad.unk[QUAD_DESC_POSITION_X]=rightX-(digitIndex+1)*digitWidth; digitQuad.unk[QUAD_DESC_POSITION_Y]=y; digitQuad.unk[QUAD_DESC_TEXTURE_X]=(s16)((value/placeValue)%10)*digitWidth; func_021098ac(&digitQuad);
 placeValue*=10; digitIndex++;
 }while((s16)(value/placeValue)!=0);
 if(numberStyle==2) {
 digitQuad.unk[QUAD_DESC_TEXTURE_X]=70; digitQuad.unk[QUAD_DESC_TEXTURE_Y]=18; digitQuad.unk[QUAD_DESC_TEXTURE_WIDTH]=7; digitQuad.unk[QUAD_DESC_TEXTURE_HEIGHT]=7; digitQuad.unk[QUAD_DESC_DISPLAY_WIDTH]=7; digitQuad.unk[QUAD_DESC_DISPLAY_HEIGHT]=7; digitQuad.unk[QUAD_DESC_POSITION_X]=rightX-(digitIndex*7+6); digitQuad.unk[QUAD_DESC_POSITION_Y]=y+1; func_021098ac(&digitQuad);
 }
 }
}

extern const Unk20 data_021420b0;
/* Draw a right-aligned decimal value with either normal digits or compact digits and a suffix. */
void func_0209bca0(u16 rightX, u16 y, u16 depth, s32 value, u8 style, u8 alpha) {
    Unk20 quad = data_021420b0;
    *(volatile u32 *)QUAD_GX_POLYGON_ATTR = (alpha << 16) | 0x80;
    func_020a3bbc(0x14);
    quad.unk[QUAD_DESC_POSITION_Z] = depth;
    if (style == 0) {
        s32 placeValue;
        s32 digitIndex;
        quad.unk[QUAD_DESC_TEXTURE_X] = 0;
        quad.unk[QUAD_DESC_TEXTURE_Y] = 1;
        quad.unk[QUAD_DESC_TEXTURE_WIDTH] = 8;
        quad.unk[QUAD_DESC_TEXTURE_HEIGHT] = 9;
        quad.unk[QUAD_DESC_DISPLAY_WIDTH] = 8;
        quad.unk[QUAD_DESC_DISPLAY_HEIGHT] = 9;
        digitIndex = 0;
        placeValue = 1;
        do {
            quad.unk[QUAD_DESC_POSITION_X] = rightX - (digitIndex + 1) * 8;
            quad.unk[QUAD_DESC_POSITION_Y] = y;
            quad.unk[QUAD_DESC_TEXTURE_X] = ((value / placeValue) % 10) * 8;
            func_021098ac(&quad);
            placeValue *= 10;
            digitIndex++;
            if (value < placeValue) {
                return;
            }
        } while (placeValue < 1000000);
    } else if (style == 1) {
        s32 placeValue;
        s32 digitIndex;
        func_020a3bbc(0x1a);
        quad.unk[QUAD_DESC_TEXTURE_X] = 0;
        quad.unk[QUAD_DESC_TEXTURE_Y] = 0x11;
        quad.unk[QUAD_DESC_TEXTURE_WIDTH] = 7;
        quad.unk[QUAD_DESC_TEXTURE_HEIGHT] = 9;
        quad.unk[QUAD_DESC_DISPLAY_WIDTH] = 7;
        quad.unk[QUAD_DESC_DISPLAY_HEIGHT] = 9;
        digitIndex = 0;
        placeValue = 1;
        do {
            quad.unk[QUAD_DESC_POSITION_X] = rightX - (digitIndex + 1) * 7;
            quad.unk[QUAD_DESC_POSITION_Y] = y;
            quad.unk[QUAD_DESC_TEXTURE_X] = ((value / placeValue) % 10) * 7;
            func_021098ac(&quad);
            placeValue *= 10;
            digitIndex++;
            if (value < placeValue) {
                break;
            }
        } while (placeValue < 1000000);
        quad.unk[QUAD_DESC_TEXTURE_X] = 0x46;
        quad.unk[QUAD_DESC_TEXTURE_Y] = 0x12;
        quad.unk[QUAD_DESC_TEXTURE_WIDTH] = 7;
        quad.unk[QUAD_DESC_TEXTURE_HEIGHT] = 7;
        quad.unk[QUAD_DESC_DISPLAY_WIDTH] = 7;
        quad.unk[QUAD_DESC_DISPLAY_HEIGHT] = 7;
        quad.unk[QUAD_DESC_POSITION_X] = rightX - (digitIndex * 7 + 6);
        quad.unk[QUAD_DESC_POSITION_Y] = y + 1;
        func_021098ac(&quad);
    }
}

/* Draw a fourteen-pixel-wide panel using top, stretched middle, and bottom texture strips. */
void func_0209beb8(s32 x, s32 y, s32 height, s32 textureIndex) {
    Unk20 quad = data_0214209c;
    *(volatile u32 *)QUAD_GX_POLYGON_ATTR = 0x1f0080;
    func_020a3bbc(textureIndex);
    quad.unk[QUAD_DESC_TEXTURE_X] = 0; quad.unk[QUAD_DESC_TEXTURE_Y] = 0; quad.unk[QUAD_DESC_TEXTURE_WIDTH] = 14; quad.unk[QUAD_DESC_TEXTURE_HEIGHT] = 3;
    quad.unk[QUAD_DESC_DISPLAY_WIDTH] = 14; quad.unk[QUAD_DESC_DISPLAY_HEIGHT] = 3; quad.unk[QUAD_DESC_POSITION_X] = x; quad.unk[QUAD_DESC_POSITION_Y] = y;
    func_021098ac(&quad);
    quad.unk[QUAD_DESC_TEXTURE_X] = 0; quad.unk[QUAD_DESC_TEXTURE_Y] = 2; quad.unk[QUAD_DESC_TEXTURE_HEIGHT] = 1; quad.unk[QUAD_DESC_DISPLAY_HEIGHT] = height; quad.unk[QUAD_DESC_POSITION_Y] = y + 3;
    func_021098ac(&quad);
    quad.unk[QUAD_DESC_TEXTURE_X] = 0; quad.unk[QUAD_DESC_TEXTURE_Y] = 13; quad.unk[QUAD_DESC_TEXTURE_HEIGHT] = 3; quad.unk[QUAD_DESC_DISPLAY_HEIGHT] = 3; quad.unk[QUAD_DESC_POSITION_Y] = y + height + 3;
    func_021098ac(&quad);
}

#pragma push
#pragma opt_lifetimes off
