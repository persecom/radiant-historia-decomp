/* 17 functions from 0x0208480C to 0x02085328 (main), found by ds-decomp. */
#include "common.h"
#include "ui_sprite_node.h"
#include "quad_renderer.h"
#include "bounded_step.h"
extern const Init_02084828 data_02140ca0;
void func_0210d27c(s32);
void func_020a994c(void *);
void func_02080dc4(void);
void func_02089bb0(s32,s32);
void func_02092010(s32,u16);
void func_0207d3d8(void);
void func_02080b58(u8);
void func_02085f50(void);
void func_02085240(void);
void func_02087e90(void);
void func_0208a4f8(void);
u32 func_02085128(u32);
extern char data_02148588[];
void *func_021092d8(const char *);
s32 func_02092994(void *,s32);
s32 func_02109444(void *);
void func_021093b0(void *);
u8 *func_020bd438(u8);
u8 *func_02021f10(s32);
void func_021167f0(void *,void *);
void func_02084fd0(void);
typedef struct { u8 a,b; u32 value; } Entry_02084fd0;
typedef struct { u8 bytes[7]; } Order_02084fd0;
extern const u8 data_02140c70[7];

extern void func_02085328(void);
extern u8 *data_0216010c;
extern s16 *func_02116984(void *, u16);
extern void *data_02155c3c;
extern u8 data_021485a0[8];
extern void *func_0210c594(s32, void *);
extern void func_020a9544(void *);
extern void *func_020a94b8(void *);
extern void func_02080d30(void);
extern void func_0210c5dc(void *);
extern void func_02089a98(void);
extern void func_020a3bbc(s32);
extern void func_021098ac(void *);



typedef struct {
    u8 pad[0x44];
    void *field_44;
    u8 pad2[0x10];
    void *field_58;
} G_020852a0;
void func_0208480c(void) {
    data_0216010c[0x50b4] = 1;
}

void func_02084828(void) {
    /* Create initial sprites and duplicate 32 grid cells into both sprite lists. */
Init_02084828 records=data_02140ca0;
UnkNode_02084a70 *sprite;
u8 spriteIndex;
for(spriteIndex=0;spriteIndex<3;spriteIndex++) {
sprite=func_0210c594(0x34,data_02155c3c);
s16 recordOffset=spriteIndex*12;
sprite->unk04=records.v[recordOffset];sprite->unk06=records.v[recordOffset+1];sprite->unk08=records.v[recordOffset+2];sprite->unk0a=records.v[recordOffset+3];
sprite->unk10=records.v[recordOffset+4];sprite->unk12=records.v[recordOffset+5];sprite->unk0c=records.v[recordOffset+6];sprite->unk0e=records.v[recordOffset+7];
sprite->unk24=records.v[recordOffset+8]+140;
sprite->unk02=1;
*(s16*)sprite=records.v[recordOffset+11];
sprite->unk03=records.v[recordOffset+9];
sprite->unk26=31;
if(records.v[recordOffset+10]==1) func_021167f0(data_0216010c+0x5f0,sprite);
else if(records.v[recordOffset+10]==2) func_021167f0(data_0216010c+0x5fc,sprite);
if(spriteIndex<=2) sprite->unk24=50;
}
for(spriteIndex=0;spriteIndex<32;spriteIndex++) {
UnkNode_02084a70 *sprite=func_0210c594(0x34,data_02155c3c);
UnkNode_02084a70 *mirrorSprite=func_0210c594(0x34,data_02155c3c);
sprite->unk04=1;sprite->unk06=1;sprite->unk08=46;sprite->unk0a=44;
sprite->unk0c=spriteIndex%6*42;sprite->unk0e=spriteIndex/6*44;
sprite->unk10=46;sprite->unk12=44;sprite->unk24=51;sprite->unk02=1;
*(s16*)sprite=spriteIndex+0xbb8;sprite->unk03=1;sprite->unk26=31;
*mirrorSprite=*sprite;
func_021167f0(data_0216010c+0x5f0,sprite);
func_021167f0(data_0216010c+0x5fc,mirrorSprite);
}
}

/* Draw each visible sprite, including its shared diagonal offset and animated dimensions. */
void func_02084a70(UnkNode_02084a70 *firstSprite) {
    UnkNode_02084a70 *sprite;
    s16 quad[10];

    sprite = firstSprite;
    if (sprite == NULL) {
        return;
    }
    do {
        if (sprite->unk02 != 0 && sprite->unk26 != 0) {
            *(volatile u32 *)QUAD_GX_POLYGON_ATTR = (u32)(sprite->unk26 << 16) | QUAD_POLYGON_CULL_NONE;
            func_020a3bbc(sprite->unk03);
            quad[QUAD_DESC_FLAGS] = QUAD_DESC_EXPLICIT_DISPLAY_SIZE;
            quad[QUAD_DESC_TEXTURE_X] = sprite->unk04;
            quad[QUAD_DESC_TEXTURE_Y] = sprite->unk06;
            quad[QUAD_DESC_TEXTURE_WIDTH] = sprite->unk08;
            quad[QUAD_DESC_TEXTURE_HEIGHT] = sprite->unk0a;
            quad[QUAD_DESC_POSITION_X] = sprite->unk0c + (sprite->unk14 >> 12) + sprite->unk2a;
            quad[QUAD_DESC_POSITION_Y] = sprite->unk0e + (sprite->unk18 >> 12) + sprite->unk2a;
            quad[QUAD_DESC_POSITION_Z] = sprite->unk24;
            quad[QUAD_DESC_DISPLAY_WIDTH] = sprite->unk10 + (sprite->unk1c >> 12);
            quad[QUAD_DESC_DISPLAY_HEIGHT] = sprite->unk12 + (sprite->unk20 >> 12);
            func_021098ac(quad);
        }
        sprite = sprite->next;
    } while (sprite != NULL);
}

/* Open the page selected in the main menu grid and reset its text and party selection. */
void func_02084b54(void) {
    u8 *menuState = data_0216010c;
    s32 reload = 1;
    menuState[MAIN_MENU_PAGE] =
        ((s8)menuState[MAIN_MENU_CURSOR_ROW] * 2 + 1) + (s8)menuState[MAIN_MENU_CURSOR_COLUMN];
    data_0216010c[MAIN_MENU_PARTY_SELECTION] = 0;
    func_0210d27c(11);
    func_020a994c(data_0216010c + MAIN_MENU_TEXT_FIRST);
    func_020a994c(data_0216010c + MAIN_MENU_TEXT_SECOND);
    func_020a994c(data_0216010c + MAIN_MENU_TEXT_THIRD);
    if (data_0216010c[MAIN_MENU_PAGE] == 1) {
        if (!*(u32 *)(data_0216010c + MAIN_MENU_PAGE_STATE))
            func_02080dc4();
        func_02089bb0(0, reload);
        func_02092010(reload, (u16)((s8)menuState[MAIN_MENU_CURSOR_COLUMN] +
                                    (s8)menuState[MAIN_MENU_CURSOR_ROW] * 2));
    } else if (data_0216010c[MAIN_MENU_PAGE] == 2) {
        if (!*(u32 *)(data_0216010c + MAIN_MENU_PAGE_STATE))
            func_0207d3d8();
        func_02080b58((u8)func_02085128(data_0216010c[MAIN_MENU_PARTY_SELECTION]));
        func_02092010(1, (u16)((s8)menuState[MAIN_MENU_CURSOR_COLUMN] +
                               (s8)menuState[MAIN_MENU_CURSOR_ROW] * 2));
    } else if (data_0216010c[MAIN_MENU_PAGE] == 3) {
        if (!*(u32 *)(data_0216010c + MAIN_MENU_PAGE_STATE))
            func_02085f50();
        func_02080b58((u8)func_02085128(data_0216010c[MAIN_MENU_PARTY_SELECTION]));
        func_02092010(1, (u16)((s8)menuState[MAIN_MENU_CURSOR_COLUMN] +
                               (s8)menuState[MAIN_MENU_CURSOR_ROW] * 2));
    } else if (data_0216010c[MAIN_MENU_PAGE] == 4) {
        if (!*(u32 *)(data_0216010c + MAIN_MENU_PAGE_STATE))
            func_02085240();
        func_02080b58((u8)func_02085128(data_0216010c[MAIN_MENU_PARTY_SELECTION]));
        func_02092010(1, (u16)((s8)menuState[MAIN_MENU_CURSOR_COLUMN] +
                               (s8)menuState[MAIN_MENU_CURSOR_ROW] * 2));
    } else if (data_0216010c[MAIN_MENU_PAGE] == 5) {
        if (!*(u32 *)(data_0216010c + MAIN_MENU_PAGE_STATE))
            func_02087e90();
        func_02080b58((u8)func_02085128(data_0216010c[MAIN_MENU_PARTY_SELECTION]));
        func_02092010(1, (u16)((s8)menuState[MAIN_MENU_CURSOR_COLUMN] +
                               (s8)menuState[MAIN_MENU_CURSOR_ROW] * 2));
    } else if (data_0216010c[MAIN_MENU_PAGE] == 6)
        func_0208a4f8();
}

/* Load cumulative experience thresholds and initialize the active party's menu summaries. */
void func_02084d70(void) {
    s16 index;
    void *setupCsv=func_021092d8(data_02148588);
    if(setupCsv) {
        *(s32 *)(data_0216010c+MENU_EXPERIENCE_TABLE)=0;
        for(index=0;index<MENU_EXPERIENCE_ROW_COUNT;index++){
            s32 experienceIncrement;
            func_02092994(setupCsv,0);
            func_02092994(setupCsv,0);
            func_02092994(setupCsv,0);
            func_02092994(setupCsv,0);
            func_02092994(setupCsv,0);
            func_02092994(setupCsv,0);
            func_02092994(setupCsv,0);
            func_02092994(setupCsv,0);
            func_02092994(setupCsv,0);
            func_02092994(setupCsv,0);
            experienceIncrement=func_02092994(setupCsv,0);
            *(s32 *)(data_0216010c+index*4+MENU_EXPERIENCE_NEXT)=experienceIncrement+*(s32 *)(data_0216010c+index*4+MENU_EXPERIENCE_TABLE);
            if(!func_02109444(setupCsv))break;
        }
        if(setupCsv)func_021093b0(setupCsv);
    }
    for(index=0;index<MENU_CHARACTER_COUNT;index++){
        u8 *partyEntry=func_020bd438((u8)index);
        if(partyEntry){
            u8 *character=func_02021f10(partyEntry[2]);
            if(!(*(u16 *)partyEntry&1)){
                data_0216010c[index*8+MENU_CHARACTER_ID]=0;
                data_0216010c[index*8+MENU_CHARACTER_SUMMARY_BYTE]=0;
            }
            else{
                u8 *summary=func_0210c594(16,data_02155c3c);
                summary[0]=partyEntry[2];summary[1]=character[0x42];
                *(s32 *)(summary+4)=*(s32 *)(data_0216010c+character[0x43]*4+MENU_EXPERIENCE_TABLE);
                data_0216010c[index*8+MENU_CHARACTER_ID]=partyEntry[2];
                data_0216010c[index*8+MENU_CHARACTER_SUMMARY_BYTE]=character[0x42];
                *(s32 *)(data_0216010c+index*8+MENU_CHARACTER_NEXT_EXPERIENCE)=*(s32 *)(data_0216010c+character[0x43]*4+MENU_EXPERIENCE_TABLE);
                func_021167f0(data_0216010c+MENU_CHARACTER_LIST,summary);
                data_0216010c[MENU_CHARACTER_LIST_COUNT]++;
            }
        }
    }
    func_02084fd0();
}

/* Return the character ID at the requested position in the menu character list. */
u8 func_02084f80(u16 characterIndex) {
    return ((u8 *)func_02116984(data_0216010c + MENU_CHARACTER_LIST, characterIndex))[0];
}

/* Return the summary byte for the character at the requested menu-list position. */
u8 func_02084fa8(u16 characterIndex) {
    return ((u8 *)func_02116984(data_0216010c + MENU_CHARACTER_LIST, characterIndex))[1];
}

/* Sort character summaries by the menu order and compact nonempty records. */
void func_02084fd0(void) {
    s16 orderIndex,sourceIndex,sortedCount=0;
    MenuCharacterOrder order=*(const MenuCharacterOrder *)data_02140c70; MenuCharacterSummary sorted[7];
    u8 *menu;
    s16 writeIndex;

    menu=data_0216010c;
    for(orderIndex=0;orderIndex<7;orderIndex++) {
        for(sourceIndex=0;sourceIndex<7;sourceIndex++) {
            u8 *summary=data_0216010c+(u32)sourceIndex*8;
            if(order.bytes[(u32)orderIndex]==summary[MENU_CHARACTER_ID]+1) {
                sorted[(u32)sortedCount].characterId=summary[MENU_CHARACTER_ID]; sorted[(u32)sortedCount].summaryByte=summary[MENU_CHARACTER_SUMMARY_BYTE]; sorted[(u32)sortedCount].nextExperience=*(u32 *)(summary+MENU_CHARACTER_NEXT_EXPERIENCE); sortedCount++;
            }
        }
    }
    writeIndex=0;
    for(orderIndex=0;orderIndex<7;orderIndex++) {
        if(sorted[(u32)orderIndex].characterId || sorted[(u32)orderIndex].summaryByte) {
            data_0216010c[(u32)writeIndex*8+MENU_CHARACTER_ID]=sorted[(u32)orderIndex].characterId;
            data_0216010c[(u32)writeIndex*8+MENU_CHARACTER_SUMMARY_BYTE]=sorted[(u32)orderIndex].summaryByte;
            *(u32 *)(data_0216010c+(u32)writeIndex*8+MENU_CHARACTER_NEXT_EXPERIENCE)=sorted[(u32)orderIndex].nextExperience;
            writeIndex++;
        }
    }
}

u8 func_02085110(u32 arg0) {
    u8 *ptr = data_0216010c + arg0 * 8;
    return ptr[0x618];
}

u32 func_02085128(u32 arg0) {
    u8 *ptr = data_0216010c + arg0 * 8;
    return ptr[0x619];
}

u32 func_02085140(u32 arg0) {
    u8 *ptr = data_0216010c + arg0 * 8;
    return *(u32 *)(ptr + 0x61c);
}

s32 func_02085158(u32 characterId) {
    /* Look up the next experience threshold in the character's menu summary. */
    s16 summaryIndex;
    for (summaryIndex = 0; summaryIndex < *(u8 *)(data_0216010c + MENU_CHARACTER_LIST_COUNT); summaryIndex++) {
        if (func_02085110((u8)summaryIndex) == characterId) return func_02085140((u8)(summaryIndex & 0xff));
    }
    return 0;
}

/* Add a step, clamping or replacing the value when it exceeds the upper bound. */
s32 func_020851bc(s32 value, s32 step, s32 upperBound, s32 replacement, u8 mode) {
    s32 nextValue = value + step;
    s32 result;
    if (mode == BOUNDED_STEP_UNCHECKED) return (s16)nextValue;
    if (upperBound < nextValue) {
        result = upperBound;
        if (mode != BOUNDED_STEP_CLAMP) result = replacement;
        return result;
    } else {
        return (s16)nextValue;
    }
}

/* Subtract a step, clamping or wrapping when the result falls below the minimum. */
s32 func_020851f8(s32 value, s32 step, s32 minimum, s32 wrapValue, u8 boundaryMode) {
    s32 difference = value - step;
    if (boundaryMode == MENU_STEP_UNBOUNDED) {
        return (s16)difference;
    }
    if (minimum > difference) {
        return (boundaryMode == MENU_STEP_CLAMP) ? minimum : wrapValue;
    }
    return (s16)difference;
}

void func_02085234(void) {
    func_02085328();
}

void func_02085240(void) {
    /* Allocate scratch state and replace the name-ID archive when its data is loaded. */
    s32 unusedIndex = 0;
    u8 unused[4];
    *(void **)(data_0216010c + NAME_ID_STATE_SCRATCH) = func_0210c594(NAME_ID_SCRATCH_BYTES, data_02155c3c);
    if (*(void **)(data_0216010c + NAME_ID_STATE_ARCHIVE)) {
        if (**(void ***)(data_0216010c + NAME_ID_STATE_ARCHIVE)) {
            func_020a9544(*(void **)(data_0216010c + NAME_ID_STATE_ARCHIVE));
        }
    }
    *(void **)(data_0216010c + NAME_ID_STATE_ARCHIVE) = func_020a94b8(data_021485a0);
}

/* Close menu page four, releasing its archive, portraits, page state and text. */
void func_020852a0(void) {
    G_020852a0 **menuState = (G_020852a0 **)&data_0216010c;
    if ((*menuState)->field_58 != NULL && *(void **)(*menuState)->field_58 != NULL) {
        func_020a9544((*menuState)->field_58);
        (*menuState)->field_58 = NULL;
    }
    func_02080d30();
    menuState = (G_020852a0 **)&data_0216010c;
    if ((*menuState)->field_44 != NULL) {
        if ((*menuState)->field_44 != NULL) {
            func_0210c5dc((*menuState)->field_44);
            (*menuState)->field_44 = NULL;
        }
        ((G_020852a0 *)data_0216010c)->field_44 = NULL;
    }
    *(u8 *)(data_0216010c + MAIN_MENU_PAGE) = 0;
    func_02089a98();
}

