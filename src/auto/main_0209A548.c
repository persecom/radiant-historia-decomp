/* 10 functions from 0x0209A548 to 0x0209B328 (main), found by ds-decomp. */
#include "common.h"
typedef BattleUiTexturedQuad Draw20;
typedef BattleUiColorQuad Draw14;
typedef LevelUpStatGains StatUpdate_0209acdc;
extern const Draw20 data_02142074;
extern const Draw20 data_02142088;
extern const Draw14 data_02142064;
void *func_0209ac14(void);
void func_0209ba4c(s16, s16, s16, s16, s32, s32);
void func_0209b974(s32, s32, s16, s16, void *, s32);
extern const Draw14 data_02142054;
u8 *func_0209c8dc(u8);
void func_0209ca84(u16, s16, s16, s32);
void func_0209bfa0(u16, s16, s16, s32, u8);
void func_0209beb8(s16, s16, s16, s32);
void func_0209bca0(s16, s16, s16, void *, s32, s32);
s32 func_0209cb14(s32, s32);
void func_020a3c54(u16);
void func_020a3bbc(u16);
void func_021098ac(void *);
void func_021099f8(void *);

typedef LevelUpNotification Node_0209b108;

typedef struct Mgr_0209a548 {
    u8 pad_00[0x60];
    u16 unk_60;
    u8 pad_62[0x636];
    s16 unk_698;
    u8 unk_69a;
    u8 pad_69b;
    u16 unk_69c;
    u8 pad_69e[0x36];
    void *unk_6d4;
    u8 pad_6d8[0x14];
    Node_0209b108 *unk_6ec;
} Mgr_0209a548;

extern Mgr_0209a548 *data_02160120;
extern const char data_021488e0[];
extern const char data_021488f8[];
extern u8 *func_02021f10(s32);
extern u16 func_02065884(s32, u16);
void func_0209b108(u8, u16);
void func_02109444(void *);
extern s32 data_02155c3c;

s32 func_020bd490(s32, u8);
void func_02005e80(char *, const char *, ...);
void *func_021092d8(char *);
s32 func_02092ab0(void *, s32);
s32 func_02092994(void *, s32);
void func_021093b0(void *);
Node_0209b108 *func_0210c594(s32, s32);
void func_021167f0(Node_0209b108 **, Node_0209b108 *);

/* Draw result sprites, character levels, experience totals, and progress toward the next level. */
void func_0209a548(void) {
    u8 *drawEntry;
    u8 *result;
    u8 characterIndex;
    u8 *results=(u8 *)data_02160120;
    s32 rowY;
    BattleUiTexturedQuad texturedQuad=data_02142088;
    BattleUiColorQuad colorQuad=data_02142064;
    drawEntry=**(u8 ***)(results+0x704);
    while(drawEntry) {
        if((*(u16 *)(drawEntry+2)&8)&&(*(u16 *)(drawEntry+2)&1)) {
            *(volatile u32 *)0x40004a4=(*(s8 *)(drawEntry+0x20)<<16)|0x80;
            if(!(*(u16 *)(drawEntry+2)&4)) {
                if(*(u16 *)(drawEntry+2)&2) func_020a3c54(*(u16 *)(drawEntry+4));
                else func_020a3bbc(*(u16 *)(drawEntry+4));
                texturedQuad.v[1]=*(s16 *)(drawEntry+6);
                texturedQuad.v[2]=*(s16 *)(drawEntry+8);
                texturedQuad.v[3]=*(s16 *)(drawEntry+10);
                texturedQuad.v[4]=*(s16 *)(drawEntry+12);
                texturedQuad.v[5]=*(s32 *)(drawEntry+16);
                texturedQuad.v[6]=*(s32 *)(drawEntry+20);
                texturedQuad.v[7]=*(s32 *)(drawEntry+24);
                texturedQuad.v[8]=*(s16 *)(drawEntry+28);
                texturedQuad.v[9]=*(s16 *)(drawEntry+30);
                func_021098ac(&texturedQuad);
            } else {
                colorQuad.v[1]=*(s32 *)(drawEntry+16);
                colorQuad.v[2]=*(s32 *)(drawEntry+20);
                colorQuad.v[3]=*(s32 *)(drawEntry+24);
                colorQuad.v[4]=*(s16 *)(drawEntry+28);
                colorQuad.v[5]=*(s16 *)(drawEntry+30);
                colorQuad.v[6]=*(u16 *)(drawEntry+4);
                func_021099f8(&colorQuad);
            }
        }
        drawEntry=*(u8 **)(drawEntry+40);
    }
    result=func_0209ac14();
    if(!result) return;
    do {
        characterIndex=result[0];
        if(*(u16 *)(results+0x60)>=1) {
            rowY=characterIndex*BATTLE_RESULTS_ROW_HEIGHT;
            func_0209ba4c(118,(s16)(rowY+47),22,*(s16 *)(result+16),0,31);
            if(!(*(u16 *)(result+18)&8)) func_0209ba4c(239,(s16)(rowY+37),22,(s16)(*(s32 *)(result+8)-*(s32 *)(result+20)),1,31);
            if(*(s32 *)(result+12)) {
                if(result[42]&1) func_0209ba4c((s16)(256-*(s16 *)(result+44)),(s16)(rowY+37),23,(s16)*(s32 *)(result+12),2,31);
                else if(result[42]&2) func_0209ba4c(239,(s16)(rowY+37),23,(s16)*(s32 *)(result+12),2,*(s16 *)(result+44)&255);
            }
        }
        if(!(*(u16 *)(result+18)&8)) {
            s16 earnedExperience,requiredExperience;
            s16 level;
            if((u16)(*(u16 *)(results+0x60)+65535)<=1) {
                level=*(s16 *)(result+16);
                s32 *levelThresholds=(s32 *)(results+(result[0]*99+level)*4);
                earnedExperience=*(s32 *)(result+20)+(*(s32 *)(result+4)-levelThresholds[24]);
                requiredExperience=levelThresholds[25]-levelThresholds[24];
            } else {
                level=*(s16 *)(result+16);
                s32 *levelThresholds=(s32 *)(results+(result[0]*99+level)*4);
                earnedExperience=*(s32 *)(result+4)-levelThresholds[24];
                requiredExperience=levelThresholds[25]-levelThresholds[24];
            }
            if(level==BATTLE_RESULTS_MAX_LEVEL) func_0209b974(157,characterIndex*BATTLE_RESULTS_ROW_HEIGHT+58,1,1,&colorQuad,0);
            else func_0209b974(157,characterIndex*BATTLE_RESULTS_ROW_HEIGHT+58,earnedExperience,requiredExperience,&colorQuad,*(u16 *)(result+18)&1);
        }
        result=*(u8 **)(result+56);
    } while(result);
}

void func_0209a8d0(void) {
/* Draw reward sprites, item quantities, scrollbar, and currency totals. */
u8 *drawNode; u16 rewardIndex; s16 visibleRow; s32 rowY; u8 *results=(u8 *)data_02160120;
BattleUiTexturedQuad texturedQuad=data_02142074;
BattleUiColorQuad colorQuad=data_02142054;
drawNode=**(u8 ***)(results+0x704);
while(drawNode) {
 if((*(u16 *)(drawNode+2)&0x10)&&(*(u16 *)(drawNode+2)&1)) {
 *(volatile u32 *)0x40004a4=(*(s8 *)(drawNode+0x20)<<16)|0x80;
 if(!(*(u16 *)(drawNode+2)&4)) {
 if(*(u16 *)(drawNode+2)&2) func_020a3c54(*(u16 *)(drawNode+4)); else func_020a3bbc(*(u16 *)(drawNode+4));
 texturedQuad.v[1]=*(s16 *)(drawNode+6); texturedQuad.v[2]=*(s16 *)(drawNode+8); texturedQuad.v[3]=*(s16 *)(drawNode+10); texturedQuad.v[4]=*(s16 *)(drawNode+12);
 texturedQuad.v[5]=*(s32 *)(drawNode+16); texturedQuad.v[6]=*(s32 *)(drawNode+20); texturedQuad.v[7]=*(s32 *)(drawNode+24); texturedQuad.v[8]=*(s16 *)(drawNode+28); texturedQuad.v[9]=*(s16 *)(drawNode+30);
 func_021098ac(&texturedQuad);
 } else {
 colorQuad.v[1]=*(s32 *)(drawNode+16); colorQuad.v[2]=*(s32 *)(drawNode+20); colorQuad.v[3]=*(s32 *)(drawNode+24); colorQuad.v[4]=*(s16 *)(drawNode+28); colorQuad.v[5]=*(s16 *)(drawNode+30); colorQuad.v[6]=*(u16 *)(drawNode+4);
 func_021099f8(&colorQuad);
 }
 }
 drawNode=*(u8 **)(drawNode+40);
}
for(rewardIndex=*(u16 *)(results+0x734),visibleRow=0;rewardIndex<*(u16 *)(results+0x714);rewardIndex++) {
 u8 *reward=func_0209c8dc((u8)rewardIndex);
 if(reward) {
 rowY=visibleRow*BATTLE_REWARD_ROW_HEIGHT;
 func_0209ca84(*(u16 *)(reward+2),33,(s16)(rowY+32),16);
 if(*(u16 *)(reward+4)>=BATTLE_REWARD_MAX_DISPLAY_COUNT) func_0209bfa0(BATTLE_REWARD_MAX_DISPLAY_COUNT,196,(s16)(rowY+40),16,reward[6]); else func_0209bfa0(*(u16 *)(reward+4),196,(s16)(rowY+40),16,reward[6]);
 if(++visibleRow>=BATTLE_REWARD_VISIBLE_ROWS) break;
 }
}
if(*(u16 *)(results+0x714)<=BATTLE_REWARD_VISIBLE_ROWS) func_0209beb8(208,49,95,23);
else if(func_0209cb14(3,16)) func_0209beb8(208,(s16)(*(s16 *)(results+0x73c)+49),*(s16 *)(results+0x73e),24);
else func_0209beb8(208,(s16)(*(s16 *)(results+0x73c)+49),*(s16 *)(results+0x73e),23);
func_0209bca0(205,16,16,*(void **)(results+0x780),0,31);
if(!*(void **)(results+0x784)) return;
if(results[0x788]&1) func_0209bca0((s16)(256-*(s16 *)(results+0x78a)),16,32,*(void **)(results+0x784),1,31);
else if(results[0x788]&2) func_0209bca0(205,16,32,*(void **)(results+0x784),1,*(s16 *)(results+0x78a)&255);
}

void *func_0209ac14(void) {
    return data_02160120->unk_6d4;
}

/* Read the learned skill after the eight stat fields in a character's level row. */
u16 func_0209ac28(u8 *levelResult, s32 level) {
    char csvPath[0x20];
    void *setupCsv;
    u16 learnedSkill;

    func_02005e80(csvPath, data_021488e0, func_020bd490(1, *levelResult));
    setupCsv = func_021092d8(csvPath);
    if (setupCsv == NULL) {
        return 0;
    }

    learnedSkill = 0;
    if (func_02092ab0(setupCsv, level) != -1) {
        u16 statIndex;
        for (statIndex = 0; statIndex < 8; statIndex++) {
            func_02092994(setupCsv, 0);
        }
        learnedSkill = func_02092994(setupCsv, 0);
    }

    if (setupCsv != NULL) {
        func_021093b0(setupCsv);
    }
    return learnedSkill;
}

/* Apply CSV level-up stat gains and learned skills through the result entry's target level. */
void func_0209acdc(u8 *levelResult,s32 mode){
    char csvPath[32];
    u8 *characterData=0;
    void *growthCsv;
    s32 characterId=0, characterIndex;
    u16 skillSlot=0, statIndex, learnedSkill;
    if(mode==0){
        if(func_020bd490(2,levelResult[0])){
            characterData=func_02021f10(func_020bd490(1,levelResult[0])-1);
            characterId=characterData[CHARACTER_GROWTH_ID];
        }
        else{
            characterIndex=func_020bd490(3,levelResult[0]);
            characterId=func_020bd490(1,levelResult[0]);
            characterData=func_02021f10(characterIndex);
        }
    }
    else if(mode==1){
        characterData=func_02021f10(levelResult[0]);
        characterId=characterData[CHARACTER_GROWTH_ID];
    }
    func_02005e80(csvPath,data_021488f8,characterData[CHARACTER_GROWTH_ID]);
    growthCsv=func_021092d8(csvPath);
    if(!growthCsv)return;
    for(statIndex=0;statIndex<8;statIndex++)*(s16 *)(levelResult+0x1a+statIndex*2)=skillSlot;
    while(*(s16 *)(levelResult+0x10)!=characterData[CHARACTER_GROWTH_LEVEL]){
        if(func_02092ab0(growthCsv,(u16)(characterData[CHARACTER_GROWTH_LEVEL]+1))==-1)break;
        if(mode==1)func_0209b108(characterData[CHARACTER_GROWTH_ID],0);
        for(statIndex=0;statIndex<8;statIndex++){
            ((LevelUpStatGains *)levelResult)->gain[statIndex]+=(s16)(u16)func_02092994(growthCsv,0);
        }
        skillSlot=0;
        learnedSkill=(u16)func_02092994(growthCsv,0);
        if(learnedSkill){
            if(learnedSkill<=100){
                do {
                    if(characterData[CHARACTER_GROWTH_SKILLS + skillSlot]==0){
                        characterData[CHARACTER_GROWTH_SKILLS + skillSlot]=learnedSkill;
                        break;
                    }
                    skillSlot++;
                }
                while(skillSlot<CHARACTER_GROWTH_SKILL_CAPACITY);
            }
            else if(learnedSkill>=101){
                do {
                    if(characterData[CHARACTER_GROWTH_SPECIAL_SKILLS+skillSlot]==0){
                        characterData[CHARACTER_GROWTH_SPECIAL_SKILLS+skillSlot]=learnedSkill;
                        break;
                    }
                    skillSlot++;
                }
                while(skillSlot<CHARACTER_GROWTH_SPECIAL_CAPACITY);
            }
            if(learnedSkill<=100){
                learnedSkill-=11;
                *(u32 *)(characterData+0xc)|=1<<learnedSkill;
                *(u16 *)(levelResult+0x18)=func_02065884(characterId,(u16)(learnedSkill+11));
            }
            else{
                learnedSkill-=101;
                *(u16 *)(characterData+0x36)|=(u16)(1<<learnedSkill);
                *(u16 *)(levelResult+0x18)=func_02065884(characterId,(u16)(learnedSkill+101));
            }
            if(mode==1)func_0209b108(characterData[CHARACTER_GROWTH_ID],*(u16 *)(levelResult+0x18));
        }
        func_02109444(growthCsv);
        characterData[CHARACTER_GROWTH_LEVEL]++;
    }
    *(u16 *)(characterData+0x10)+=*(u16 *)(levelResult+0x1a);
    *(u16 *)(characterData+0x12)+=*(u16 *)(levelResult+0x1a);
    if(*(u16 *)(characterData+0x10)>*(u16 *)(characterData+0x12))*(u16 *)(characterData+0x10)=*(u16 *)(characterData+0x12);
    *(u16 *)(characterData+0x14)+=*(u16 *)(levelResult+0x1c);
    *(u16 *)(characterData+0x16)+=*(u16 *)(levelResult+0x1c);
    if(*(u16 *)(characterData+0x14)>*(u16 *)(characterData+0x16))*(u16 *)(characterData+0x14)=*(u16 *)(characterData+0x16);
    *(u16 *)(characterData+24)+=*(u16 *)(levelResult+30);
    *(u16 *)(characterData+26)+=*(u16 *)(levelResult+32);
    *(u16 *)(characterData+28)+=*(u16 *)(levelResult+34);
    *(u16 *)(characterData+30)+=*(u16 *)(levelResult+36);
    *(u16 *)(characterData+32)+=*(u16 *)(levelResult+38);
    *(u16 *)(characterData+34)+=*(u16 *)(levelResult+40);
    if(growthCsv)func_021093b0(growthCsv);
}

extern const char data_02148910[];
/* Load the experience scaling table from _Exp2.csv, clearing unused entries. */
void func_0209b03c(void) {
    char path[0x20];
    void *csv;
    u16 entryIndex, rowIndex;
    func_02005e80(path, data_02148910);
    csv = func_021092d8(path);
    if (csv == NULL) {
        return;
    }
    for (entryIndex = 0; entryIndex < 30; entryIndex++) {
        *(u16 *)((u8 *)data_02160120 + 0x742 + entryIndex * 2) = 0;
    }
    for (rowIndex = 0; rowIndex < 11; rowIndex++) {
        func_02092994(csv, 0);
        *(u16 *)((u8 *)data_02160120 + 0x742 + rowIndex * 2) = func_02092994(csv, 0);
        func_02109444(csv);
    }
    if (csv != NULL) {
        func_021093b0(csv);
    }
}

/* Queue a character's level-up or learned-skill notification unless already queued. */
void func_0209b108(u8 characterId, u16 skillMessageId) {
    LevelUpNotification *cur = data_02160120->unk_6ec;
    s32 found = 0;

    while (cur != NULL) {
        if (cur->characterId == characterId && cur->skillMessageId == skillMessageId) {
            found = 1;
            break;
        }
        cur = cur->next;
    }

    if (found == 0) {
        LevelUpNotification *node = func_0210c594(0xc, data_02155c3c);
        node->characterId = characterId;
        node->skillMessageId = skillMessageId;
        func_021167f0(&data_02160120->unk_6ec, node);
    }
}

/* Change the battle-results phase, resetting its progress counters when it changes. */
void func_0209b194(u16 phase) {
    Mgr_0209a548 *results = data_02160120;
    if (results->unk_60 != phase) {
        results->unk_698 = 0;
        results->unk_69a = 0;
        results->unk_69c = 0;
    }
    results->unk_60 = phase;
}

extern u8 *data_02160a6c;
void actor_set_anim_state(void *, s32, s32);
/* Slide party actors into their result-screen rows, then advance the results phase after 50 frames. */
void func_0209b1c4(void) {
    Mgr_0209a548 *results = data_02160120;
    u8 *actor = *(u8 **)(data_02160a6c + 0xac);

    while (actor != NULL) {
        *(s32 *)actor -= 10;
        if (*(s32 *)actor < 50) {
            *(s32 *)actor = 50;
            *(s32 *)(actor + 0x64) = *(u16 *)(actor + BATTLE_ACTOR_ID_OFFSET) * 40 + 500;
            if (*(u8 *)(actor + ACTOR_ANIMATION_STATE) == 1) {
                actor_set_anim_state(actor, 8, 0);
            }
            if (*(u8 *)(actor + ACTOR_ANIMATION_STATE) != 8) {
                actor_set_anim_state(actor, 12, 0);
            }
        }
        *(s32 *)(actor + 4) = *(u16 *)(actor + BATTLE_ACTOR_ID_OFFSET) * 56 + 68;
        actor = *(u8 **)(actor + BATTLE_ACTOR_NEXT_AC);
    }

    results->unk_698++;
    if (results->unk_698 > 50) {
        func_0209b194(1);
    }
}

/* After a 30-frame pause, start the experience sound if needed and advance the results phase. */
void func_0209b2b4(void) {
    Mgr_0209a548 *results = data_02160120;
    results->unk_698++;
    if (results->unk_698 > 30) {
        s32 hasPendingExperience = 0;
        u8 *partyResult = func_0209ac14();
        while (partyResult != NULL) {
            if (*(s32 *)(partyResult + RESULT_EXP_PENDING) > 0) {
                hasPendingExperience = 1;
            }
            partyResult = *(u8 **)(partyResult + RESULT_NEXT);
        }
        if (hasPendingExperience != 0) {
            func_0210d27c(0x99);
        }
        func_0209b194(2);
    }
}

