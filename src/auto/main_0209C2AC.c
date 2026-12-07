/* 16 functions from 0x0209C2AC to 0x0209D0F0 (main), found by ds-decomp. */
#include "common.h"
#include "battle_search_ui.h"
#include "field_save_snapshot.h"
#include "battle_reward_result.h"
typedef BattleResultsRowTemplates Unk258;
extern const Unk258 data_021420ec;
extern int data_0216011c;
void func_020d3c98(int);
void func_02095f68(void *);
void func_020df224(void *,int);
void func_020961f8(void *);
void func_020e25fc(int,int,int);
void func_020a5ce4(void *);
void func_020df38c(int,int);
void func_020e86c0(int);
extern char data_02148940[];
extern char data_02148928[];
extern void func_02005e80(char *, const char *, ...);
extern void *func_021092d8(char *);
extern s32 func_02092994(void *,s32);
extern s32 func_02109444(void *);
extern void func_021093b0(void *);
extern void *data_02155c3c;
extern void *func_0210c594(s32, void *);
extern void func_021167f0(void *, void *);
extern u32 func_0209cb98();
extern void func_020220b0(u16,u16);
extern void func_020de374(void *,void *);
extern void func_020de404(void *);
extern u8 *data_02160110;
extern u8 *data_02160a74;
extern s32 func_020e84c0(s32);
extern void func_020df3f4(s32, s32);
extern s32 func_020e8410(s32, s32, s32);
extern void func_020e8504(s32);
extern void func_020a9544(void *);
extern void battle_ui_setup_panel(void *, s32);
extern void func_020e24bc(void *, s32, s32, s32);
extern void func_0209cbac(void);
u8 **func_02032254(u16);
void func_020a8810(u32, s32);

typedef struct {
    u16 unk[10];
} Unk20;

extern Unk20 data_02142bb4;
extern u8 *data_02160204;
extern void linked_list_remove(void *, void *);
extern void func_0210c5dc(void *);
extern u8 *func_0209ac14(void);
extern s32 func_020bd490(s32, u8);
extern u8 *func_02021f10(s32);
extern void func_02022100(void *);
extern void func_0203bc34(u32, void *, u32, u32, u32, u32);
extern void func_020a899c(void *);
extern void func_020a30c4(u32);
extern void func_021098ac(void *);

extern u8 *data_02160120;
extern u32 func_021136b0(void);
extern void func_0209c94c();
typedef struct {
    u8 pad[0x3c];
    u32 flag;
} S_0209c920;

void func_0209c2ac(s32 rowIndex) {
    /* Append the 25 result-screen templates for one party row, shifting row-specific entries. */
BattleResultsRowTemplates templates=data_021420ec;
u8 *results=data_02160120;
void *entries;
s16 rowOffset;
u16 templateIndex;
if(!results)return;
entries=*(void **)(results+BATTLE_RESULTS_ENTRY_LIST);
rowOffset=rowIndex*BATTLE_RESULTS_ROW_HEIGHT;
for(templateIndex=0;templateIndex<BATTLE_RESULTS_ROW_TEMPLATE_COUNT;templateIndex++){
u16 templateOffset=templateIndex*BATTLE_RESULTS_TEMPLATE_STRIDE;
u8 *entry=func_0210c594(BATTLE_RESULTS_ENTRY_SIZE,data_02155c3c);
*(s16 *)(entry+6)=templates.data[templateOffset];
*(s16 *)(entry+8)=templates.data[templateOffset+1];
*(s16 *)(entry+10)=templates.data[templateOffset+2];
*(s16 *)(entry+12)=templates.data[templateOffset+3];
*(s32 *)(entry+16)=templates.data[templateOffset+4];
*(s32 *)(entry+20)=templates.data[templateOffset+5];
*(s32 *)(entry+24)=templates.data[templateOffset+6];
*(s16 *)(entry+28)=templates.data[templateOffset+7];
*(s16 *)(entry+30)=templates.data[templateOffset+8];
*(s16 *)(entry+4)=templates.data[templateOffset+9];
*(s16 *)(entry+0)=templates.data[templateOffset+10];
*(s16 *)(entry+2)=templates.data[templateOffset+11];
entry[BATTLE_RESULTS_ENTRY_ALPHA]=31;
switch(*(u16 *)entry) {
case 2: break;
case 4:case 7:case 10:case 13:case 16:case 19:case 22:case 25:case 28:case 31:case 34:case 37:case 40:case 43:case 46:case 49:case 52:case 55:case 58:case 61:case 64:case 67:
*(s32 *)(entry+20)+=rowOffset;
break;
}
*(u16 *)entry+=rowIndex;
func_021167f0(entries,entry);
}
}

void func_0209c510(s32 partySlot, s32 setupId) {
    /* Load cumulative level experience thresholds from a character setup CSV. */
    char path[32];
    void *csv;
    s32 thresholdOffset;
    u8 level;
    func_02005e80(path,data_02148928,setupId);
    csv=func_021092d8(path);
    if(!csv)return;
    *(u32 *)(data_02160120+BATTLE_RESULTS_EXP_THRESHOLDS)=0;
    *(u32 *)(data_02160120+0x1f0)=0;
    *(u32 *)(data_02160120+0x37c)=0;
    thresholdOffset=partySlot*BATTLE_RESULTS_MAX_LEVEL;
    for(level=1;level<BATTLE_RESULTS_MAX_LEVEL;level++){
        s32 experience;
        func_02092994(csv,0);
        func_02092994(csv,0);
        func_02092994(csv,0);
        func_02092994(csv,0);
        func_02092994(csv,0);
        func_02092994(csv,0);
        func_02092994(csv,0);
        func_02092994(csv,0);
        func_02092994(csv,0);
        func_02092994(csv,0);
        experience=func_02092994(csv,0);
        *(s32 *)(data_02160120+thresholdOffset*4+level*4+BATTLE_RESULTS_EXP_THRESHOLDS)=experience+*(s32 *)(data_02160120+thresholdOffset*4+level*4+0x60);
        func_02109444(csv);
    }
    if(csv)func_021093b0(csv);
}

/* Load cumulative experience thresholds from the alternate character setup CSV. */
void func_0209c64c(s32 partySlot,s32 setupId){
char path[32];
void *csv;
s32 thresholdOffset;
u8 level;
func_02005e80(path,data_02148940,setupId);
csv=func_021092d8(path);
if(!csv)return;
thresholdOffset=partySlot*BATTLE_RESULTS_MAX_LEVEL;
*(u32 *)(data_02160120+0x508)=0;
for(level=1;level<BATTLE_RESULTS_MAX_LEVEL;level++){
s32 experience;
func_02092994(csv,0);
func_02092994(csv,0);
func_02092994(csv,0);
func_02092994(csv,0);
func_02092994(csv,0);
func_02092994(csv,0);
func_02092994(csv,0);
func_02092994(csv,0);
func_02092994(csv,0);
func_02092994(csv,0);

experience=func_02092994(csv,0);
*(s32 *)(data_02160120+thresholdOffset*4+level*4+BATTLE_RESULTS_EXP_THRESHOLDS)=experience+*(s32 *)(data_02160120+thresholdOffset*4+level*4+0x60);
func_02109444(csv);
}
if(csv)func_021093b0(csv);
}

/* Copy pending reward items to the results list, grant them, then dispose of the pending list. */
void func_0209c778(void) {
    u8 *results = data_02160120;
    u8 *pendingItems = *(u8 **)(data_02160204 + BATTLE_REWARD_PENDING_ITEMS);
    u8 *item;
    u16 displayIndex;
    if (!pendingItems) return;
    item = *(u8 **)pendingItems;
    displayIndex = 0;
    while (item) {
        if (item) {
            u8 *displayItem = func_0210c594(BATTLE_REWARD_RESULT_SIZE, data_02155c3c);
            *(u16 *)displayItem = displayIndex;
            *(u16 *)(displayItem + 2) = *(u16 *)(item + BATTLE_REWARD_ITEM_ID);
            *(u16 *)(displayItem + 4) = *(u16 *)(item + BATTLE_REWARD_ITEM_COUNT);
            displayItem[6] = item[BATTLE_REWARD_ITEM_FLAGS];
            ++*(u16 *)(results + BATTLE_REWARD_RESULT_COUNT);
            func_021167f0(results + BATTLE_RESULTS_LIST_708, displayItem);
            displayIndex++;
        }
        item = *(u8 **)(item + 4);
    }
    item = *(u8 **)pendingItems;
    while (item) {
        u8 *nextItem = *(u8 **)(item + 4);
        if (!func_0209cb98(*(u16 *)(item + BATTLE_REWARD_ITEM_ID))) {
            func_020220b0(*(u16 *)(item + BATTLE_REWARD_ITEM_ID), *(u16 *)(item + BATTLE_REWARD_ITEM_COUNT));
            func_020de374(pendingItems, item);
        }
        item = nextItem;
    }
    func_020de404(pendingItems);
    *(u32 *)(data_02160204 + BATTLE_REWARD_PENDING_ITEMS) = 0;
}

/* Find a battle reward by item ID or by its assigned display index. */
void *func_0209c888(u32 lookupMode, u32 key) {
    BattleRewardResult *reward = *(BattleRewardResult **)(data_02160120 + BATTLE_RESULTS_LIST_708);
    if (reward != NULL) {
        do {
            if (lookupMode == BATTLE_REWARD_BY_ITEM_ID && reward->itemId == key) return reward;
            if (lookupMode == BATTLE_REWARD_BY_DISPLAY_INDEX && reward->displayIndex == key) return reward;
            reward = reward->next;
        } while (reward != NULL);
    }
    return NULL;
}

/* Return the battle reward at the requested zero-based position in the display list. */
void *func_0209c8dc(u32 position) {
    BattleRewardResult *reward = *(BattleRewardResult **)(data_02160120 + BATTLE_RESULTS_LIST_708);
    u8 index = 0;
    if (reward != NULL) {
        do {
            if (index == position) return reward;
            reward = reward->next;
            index++;
        } while (reward != NULL);
    }
    return NULL;
}

unsigned int func_0209c920(u8 *member)
{
  /* Remove and free every learned-skill entry belonging to this result member. */
  u8 *learnedSkills;
  learnedSkills = member + RESULT_LEARNED_SKILLS;
  if ((*((u32 *) learnedSkills)) == 0)
  {
    return;
  }
  do
  {
    if (1)
    {
    }
    func_0209c94c(member);
  }
  while ((*((u32 *) learnedSkills)) != 0);
}

/* Unlink and free one learned-skill entry from a battle result member. */
void func_0209c94c(u8 *member, void *learnedSkill) {
    linked_list_remove(member + RESULT_LEARNED_SKILLS, learnedSkill);
    if (learnedSkill != NULL) {
        func_0210c5dc(learnedSkill);
    }
}

void func_0209c970(void) {
    /* Commit each character's battle result fields and add the battle's money reward. */
    u8 *resultEntry = func_0209ac14();
    while (resultEntry != NULL) {
        u8 *partyBody;
        if (func_020bd490(PARTY_SLOT_QUERY_OVERRIDE, *resultEntry) != 0) {
            partyBody = func_02021f10(func_020bd490(PARTY_SLOT_QUERY_CHARACTER_ID, *resultEntry) - 1);
        } else {
            partyBody = func_02021f10(func_020bd490(PARTY_SLOT_QUERY_CHARACTER_INDEX, *resultEntry));
        }
        if (partyBody != NULL) {
            *(u32 *)(partyBody + PARTY_BODY_UNK_04) = *(u32 *)(resultEntry + BATTLE_RESULT_BODY_WORD_04);
            *(u32 *)(partyBody + PARTY_BODY_UNK_08) = 0;
            if (func_020bd490(PARTY_SLOT_QUERY_FLAG_04, *resultEntry) == 0) {
                partyBody[PARTY_BODY_UNK_44] = 1;
            } else {
                partyBody[PARTY_BODY_UNK_44] = 0;
            }
        }
        resultEntry = *(u8 **)(resultEntry + BATTLE_RESULT_CHARACTER_NEXT);
    }
    func_02022100(*(void **)(data_02160204 + BATTLE_RESULT_MONEY_DELTA));
}

/* Clear and print text, upload its texture, and set the renderer's fixed-point position. */
void func_0209ca18(u8 *renderer, u32 textTable, u32 textId, s16 positionX, s16 positionY, s16 positionZ) {
    s32 x, y, z;
    (*(void (**)(u8 *))(renderer + 4))(renderer);
    func_0203bc34(textTable, renderer, textId, 0, 0, 0);
    func_020a899c(renderer);
    x = positionX << 12;
    y = positionY << 12;
    z = positionZ << 12;
    *(s32 *)(renderer + TEXT_RENDERER_POSITION_X) = x;
    *(s32 *)(renderer + TEXT_RENDERER_POSITION_Y) = y;
    *(s32 *)(renderer + TEXT_RENDERER_POSITION_Z) = z;
}

void func_0209ca84(u32 textureId, u16 x, u16 y, u16 z) {
    /* Bind a texture and draw an opaque 16-by-16 quad at the requested position. */
    Unk20 quad = data_02142bb4;
    REG_G3_POLYGON_ATTR = 0x001f0080;
    func_020a30c4(textureId);
    quad.unk[UI_QUAD_SOURCE_X] = 0;
    quad.unk[UI_QUAD_SOURCE_Y] = 0;
    quad.unk[UI_QUAD_WIDTH] = 0x10;
    quad.unk[UI_QUAD_HEIGHT] = 0x10;
    quad.unk[UI_QUAD_TEXTURE_WIDTH] = 0x10;
    quad.unk[UI_QUAD_TEXTURE_HEIGHT] = 0x10;
    quad.unk[UI_QUAD_X] = x;
    quad.unk[UI_QUAD_Y] = y;
    quad.unk[UI_QUAD_Z] = z;
    func_021098ac(&quad);
}

u32 func_0209cb14(s32 operation, u32 mask) {
    /* Reset, update, or test the battle results selection flags. */
    u8 *results = data_02160120;
    if (operation == BATTLE_RESULTS_FLAGS_RESET) { *(u16 *)(results + BATTLE_RESULTS_SELECTION_FLAGS) = 0; }
    else if (operation == BATTLE_RESULTS_FLAGS_SET) { *(u16 *)(results + BATTLE_RESULTS_SELECTION_FLAGS) |= (u16)mask; }
    else if (operation == BATTLE_RESULTS_FLAGS_CLEAR) { *(u16 *)(results + BATTLE_RESULTS_SELECTION_FLAGS) &= (u16)~mask; }
    else if (operation == BATTLE_RESULTS_FLAGS_TEST) { if (*(u16 *)(results + BATTLE_RESULTS_SELECTION_FLAGS) & mask) return 1; }
    return 0;
}

u32 func_0209cb98(void) {
    u32 v = func_021136b0();
    if ((v & 2) == 0) return 0;
    return v;
}

/* Enable the turn-order change prompt only for an eligible destination actor. */
void func_0209cbac(void) {
    u8 *prompt = *(u8 **)(data_02160a74 + BATTLE_SEARCH_UI_PROMPT_PANEL);
    u8 **currentEntry = func_02032254((u16)(*(s16 *)(data_02160110 + BATTLE_SEARCH_CURRENT_TURN_INDEX) - 1));
    u8 **destinationEntry = func_02032254((u16)(*(s16 *)(data_02160110 + BATTLE_SEARCH_DESTINATION_INDEX) + 1));
    data_02160a74[BATTLE_SEARCH_UI_DISABLED] = 0;
    if (data_02160a74[BATTLE_SEARCH_UI_MODE] == BATTLE_SEARCH_MODE_ENEMY) {
        if (**(u8 **)(*destinationEntry + BATTLE_SEARCH_ACTOR_UNIT) == BATTLE_SEARCH_UNIT_PARTY) {
            data_02160a74[BATTLE_SEARCH_UI_DISABLED] = 1;
            func_020a8810(*(u32 *)(prompt + BATTLE_SEARCH_PROMPT_SPRITE), BATTLE_SEARCH_PROMPT_DISABLED);
        } else func_020a8810(*(u32 *)(prompt + BATTLE_SEARCH_PROMPT_SPRITE), BATTLE_SEARCH_PROMPT_ENABLED);
    } else if (data_02160a74[BATTLE_SEARCH_UI_MODE] == BATTLE_SEARCH_MODE_PARTY) {
        u8 *currentActor = *currentEntry;
        u8 *destinationActor = *destinationEntry;
        if (**(u8 **)(destinationActor + BATTLE_SEARCH_ACTOR_UNIT) == BATTLE_SEARCH_UNIT_ENEMY || currentActor == destinationActor) {
            data_02160a74[BATTLE_SEARCH_UI_DISABLED] = 1;
            func_020a8810(*(u32 *)(prompt + BATTLE_SEARCH_PROMPT_SPRITE), BATTLE_SEARCH_PROMPT_DISABLED);
        } else func_020a8810(*(u32 *)(prompt + BATTLE_SEARCH_PROMPT_SPRITE), BATTLE_SEARCH_PROMPT_ENABLED);
    }
}

/* Open the battle turn-order search UI and initialize its panels and selection. */
void func_0209cca0(u8 searchMode) {
    s32 unusedZero;
    u8 *panel;
    u8 *turnSlot;
    u8 *turnEntry;
    s32 activeActorAddress;
    s32 unusedResult;

    unusedZero = 0;
    panel = *(u8 **)(data_02160a74 + BATTLE_SEARCH_UI_PROMPT_PANEL);
    *(u8 *)(data_02160a74 + BATTLE_SEARCH_UI_MODE) = searchMode;
    *(u16 *)(data_02160110 + 0xde) = 0;
    turnSlot = *(u8 **)(data_02160a74 + BATTLE_SEARCH_UI_TURN);
    *(u32 *)(data_02160110 + 0xe4) = *(u32 *)turnSlot;
    turnEntry = *(u8 **)turnSlot;
    activeActorAddress = func_020e84c0(0);
    func_020df3f4(activeActorAddress, 1);
    if (*(u8 *)(data_02160a74 + BATTLE_SEARCH_UI_MODE) == 0) {
        *(u8 *)(data_02160110 + 0xdc) |= 8;
    } else if (*(u8 *)(data_02160a74 + BATTLE_SEARCH_UI_MODE) == 1) {
        *(u8 *)(data_02160110 + 0xdc) |= 0x40;
        *(u32 *)(data_02160110 + 0x100) = *(u32 *)turnEntry;
    }
    {
        *(u32 *)(data_02160a74 + BATTLE_SEARCH_UI_FLAGS) |= 0x200000;
        *(u16 *)(data_02160110 + 0xec) = 0;
        *(u8 *)(data_02160a74 + BATTLE_SEARCH_UI_DISABLED) = 0;
        func_020a9544(*(void **)*(void ***)(data_02160a74 + BATTLE_SEARCH_UI_HELP_PANEL));
        battle_ui_setup_panel(*(void **)(data_02160a74 + BATTLE_SEARCH_UI_HELP_PANEL), BATTLE_PANEL_COMMAND_HELP);
        if (func_020e8410(0, 3, 0)) {
            if (data_02160a74[BATTLE_SEARCH_UI_MODE]==0) {
                *(u32 *)(data_02160a74+BATTLE_SEARCH_UI_FLAGS)|=0x4000;
                func_020e8504(8);
            } else if (data_02160a74[BATTLE_SEARCH_UI_MODE]==1) {
                *(u32 *)(data_02160a74+BATTLE_SEARCH_UI_FLAGS)|=0x4000;
                func_020e8504(9);
            }
        } else {
            *(u32 *)(data_02160a74+BATTLE_SEARCH_UI_FLAGS) &= ~0x4000;
            func_020e8504(0);
        }
    }
after_mode:
    if (*(s16 *)(data_02160110 + 0xde) < *(s16 *)(data_02160110 + 0xe2)) {
        *(s16 *)(data_02160110 + 0xde) = *(s16 *)(data_02160110 + 0xe2);
    }
    *(u32 *)(data_02160a74 + BATTLE_SEARCH_UI_FLAGS) &= ~0x100;
    *(u32 *)(data_02160a74 + BATTLE_SEARCH_UI_FLAGS) &= ~1;
    *(u16 *)(data_02160a74 + 0x1b8) &= 0xffbf;
    func_020a5ce4(panel);
    func_020a9544(*(void **)panel);
    battle_ui_setup_panel(panel, BATTLE_PANEL_SEARCH_HELP);
    func_020a8810(*(void **)(panel + 4), 0x14);
    if (*(u8 *)(data_02160a74 + BATTLE_SEARCH_UI_MODE) == 0) {
        ((void (*)(void *, s32, s32, s32, s32))func_020e24bc)(panel, 0x2a, 0x42, 0xd, 0);
    } else if (*(u8 *)(data_02160a74 + BATTLE_SEARCH_UI_MODE) == 1) {
        ((void (*)(void *, s32, s32, s32, s32))func_020e24bc)(panel, 0x2a, 0x42, 0xe, 0);
    }
    panel=*(u8 **)(data_02160a74+BATTLE_SEARCH_UI_LABEL_INFO);
    func_020a8810(*(void **)(*(u8 **)(data_02160a74 + BATTLE_SEARCH_UI_TITLE_PANEL) + 4), 0x13);
    ((void (*)(void *, s32, s32, s32, s32))func_020e24bc)(*(void **)(data_02160a74 + BATTLE_SEARCH_UI_TITLE_PANEL), 0, 0, *(u16 *)(panel + 0x20), 0);
    *(u16 *)(data_02160a74 + BATTLE_SEARCH_UI_LABEL_X) = 4;
    *(u16 *)(data_02160a74 + BATTLE_SEARCH_UI_LABEL_Y) = 0x18;
    *(u32 *)(*(void **)(*(u8 **)(data_02160a74 + BATTLE_SEARCH_UI_TITLE_PANEL) + 4) + 0x44) = (*(s16 *)(data_02160a74 + BATTLE_SEARCH_UI_LABEL_X) + 0x15) << 12;
    *(u32 *)(*(void **)(*(u8 **)(data_02160a74 + BATTLE_SEARCH_UI_TITLE_PANEL) + 4) + 0x48) = (*(s16 *)(data_02160a74 + BATTLE_SEARCH_UI_LABEL_Y) + 1) << 12;
    *(u32 *)(data_02160a74 + BATTLE_SEARCH_UI_FLAGS) |= 0x80000;
    func_0209cbac();
    func_020e86c0(0x12);
}

void func_0209cf68(void) {
    /* Close the search UI, apply its adjustment, and resume command selection. */
void *promptPanel=*(void **)(data_02160a74+BATTLE_SEARCH_UI_PROMPT_PANEL);
*(u32 *)(data_02160a74+BATTLE_SEARCH_UI_FLAGS)&=~0x80000;
*(u32 *)(data_02160a74+BATTLE_SEARCH_UI_FLAGS)&=~0x80;
*(u32 *)(data_02160a74+BATTLE_SEARCH_UI_FLAGS)&=~0x100;
*(u32 *)(data_02160a74+BATTLE_SEARCH_UI_FLAGS)&=~0x10;
func_020d3c98(0);
data_02160110[0xdc]|=0x20;
if(data_02160a74[BATTLE_SEARCH_UI_MODE]==0) {
u8 *turn=**(u8 ***)(data_02160a74+BATTLE_SEARCH_UI_TURN);
u8 *actorStats=*(u8 **)(*(u8 **)turn+0x118);
*(s16 *)(actorStats+0x5a)+=100;
func_02095f68(*(void **)(turn+0x14));
} else if(data_02160a74[BATTLE_SEARCH_UI_MODE]==1) {
u8 *turn=**(u8 ***)(data_02160a74+BATTLE_SEARCH_UI_TURN);
func_020df224(*(void **)turn,*(int *)(data_02160a74+BATTLE_SEARCH_UI_LABEL_INFO));
func_02095f68(*(void **)(turn+0x14));
func_020961f8(turn);
}
*(u32 *)(data_02160a74+BATTLE_SEARCH_UI_FLAGS)&=~0x200000;
*(u32 *)(data_02160a74+BATTLE_SEARCH_UI_FLAGS)&=~0x4000;
func_020e25fc(8,0,0);
*(u32 *)(data_02160a74+BATTLE_SEARCH_UI_FLAGS)&=~0x100;
func_020a5ce4(*(void **)(data_02160a74+BATTLE_SEARCH_UI_TITLE_PANEL));
func_020a5ce4(promptPanel);
func_020df38c(2,1);
if(data_0216011c==0) *(u16 *)(data_02160a74+0x1b8)|=0x40;
data_02160a74[BATTLE_SEARCH_UI_MODE]=0;
*(u32 *)(data_02160a74+BATTLE_SEARCH_UI_FLAGS)|=0x2000;
func_020e86c0(3);
}

