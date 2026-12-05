/* 12 functions from 0x02065298 to 0x02065E78 (main), found by ds-decomp. */
#include "common.h"
#include "battle_trick_special.h"
extern char data_02146670[];
extern s32 func_020230c8(void *, s32);
extern void func_021167f0(void *, void *);
extern void func_02005e80(char *, const char *, ...);
extern void *func_021092d8(char *);
extern void func_021093b0(void *);
extern s32 func_02092ab0(void *, s32);
extern s32 func_02092994(void *, s32);
extern void func_02109444(void *);
extern void func_021091b4(void);
extern void *func_02022ee0(void);
extern void func_02022f0c(void *, s32, s32, s32);

extern u8 data_021600e0;
extern void **data_021600c8[6];
extern s32 data_02155c3c;
extern void func_02064c18(void *);
extern void func_0210c5dc(void *);
extern void **func_0210c594(s32, s32);
extern void *func_02064be8(void);
extern void func_02064ce4(void *, s32, s32, s32);

/* Load an enemy trick and its effects, or create the default trick, and append it to the collection. */
void *func_02065298(u8 *trickCollection,s32 enemyId,s32 trickVariant,s32 useDefaultTrick,u8 *enemy) {
    char csvPath[64];
    s32 foundId;
    void *csv;
    u8 *enemyContext=0;
    u8 *trick=0;
    s32 rowVariant;
    if(enemy)enemyContext=enemy;
    func_02005e80(csvPath,data_02146670);
    if(!useDefaultTrick){
        csv=func_021092d8(csvPath);
        foundId=func_02092ab0(csv,enemyId);
        if(foundId!=-1){
            rowVariant=(u16)func_02092994(csv,0);
            while(rowVariant!=trickVariant){
                func_02109444(csv);
                foundId=func_02092ab0(csv,enemyId);
                if(foundId==-1)break;
                rowVariant=(u16)func_02092994(csv,0);
            }
        }
        if(foundId==enemyId && rowVariant==trickVariant){
            s32 effectId, effectAmount, packedExtraEffect;
            trick=(u8 *)func_0210c594(BATTLE_TRICK_SIZE,data_02155c3c);
            trick[0]=func_02092994(csv,0);
            *(u16 *)(trick+2)=func_02092994(csv,0);
            trick[6]=func_02092994(csv,0);
            trick[7]=func_02092994(csv,0);
            *(u16 *)(trick+24)=func_02092994(csv,0);
            trick[26]=func_02092994(csv,0);
            *(u16 *)(trick+28)=func_02092994(csv,0);
            trick[20]=func_02092994(csv,0);
            *(u16 *)(trick+22)=0;
            trick[30]=func_02092994(csv,0);
            trick[36]=func_02092994(csv,0);
            effectId=(u16)func_02092994(csv,0);
            effectAmount=(s16)func_02092994(csv,0);
            packedExtraEffect=(u16)func_02092994(csv,0);
            *(u16 *)(trick+56)=func_02092994(csv,0);
            trick[58]=func_02092994(csv,0);
            *(u16 *)(trick+32)=func_02092994(csv,0);
            func_02092994(csv,0);
            *(u16 *)(trick+34)=1;
            *(u16 *)(trick+4)=100;
            trick[1]=trickVariant;
            if(effectId){
                void *effects=func_02022ee0();*(void **)(trick+BATTLE_TRICK_EFFECT_LIST)=effects;
                func_02022f0c(effects,(u16)effectId,effectAmount,0);
                if(packedExtraEffect)func_02022f0c(*(void **)(trick+BATTLE_TRICK_EFFECT_LIST),(u16)((u8)(packedExtraEffect/10)+210),(u8)(packedExtraEffect%10),5);
                if(func_020230c8(*(void **)(trick+BATTLE_TRICK_EFFECT_LIST),216) && enemyContext) *(u32 *)(enemyContext+140)|=4;
                if(func_020230c8(*(void **)(trick+BATTLE_TRICK_EFFECT_LIST),217) && enemyContext) *(u32 *)(enemyContext+140)|=8;
            }
            if(trickCollection)func_021167f0(trickCollection+4,trick);
        }
        if(csv)func_021093b0(csv);
        return trick;
    }
    trick=(u8 *)func_0210c594(BATTLE_TRICK_SIZE,data_02155c3c);
    trick[0]=1;*(u16 *)(trick+2)=0;*(u32 *)(trick+8)=0;*(u16 *)(trick+18)=11;
    trick[6]=0;*(u16 *)(trick+24)=91;trick[26]=0;*(u16 *)(trick+28)=0;
    trick[20]=1;*(u16 *)(trick+22)=0;trick[36]=1;*(u16 *)(trick+32)=5;
    *(u16 *)(trick+4)=100;trick[1]=trickVariant;*(u16 *)(trick+56)=0;trick[58]=0;
    func_021167f0(trickCollection+4,trick);
    return trick;
}

/* Load the requested trick ID and variant from CSV, including its optional effect. */
void *func_02065624(u16 trickId, s32 variant, void *csv) {
    u8 *trick = 0;
    s32 rowIdOrEffectId, rowVariantOrEffectAmount;
    ((u32 *)csv)[2] = ((u32 *)csv)[0];
    rowIdOrEffectId = func_02092ab0(csv, trickId);
    if (rowIdOrEffectId != -1) {
        rowVariantOrEffectAmount = func_02092994(csv, 0);
        while (rowVariantOrEffectAmount != variant) {
            func_02109444(csv);
            rowIdOrEffectId = func_02092ab0(csv, trickId);
            if (rowIdOrEffectId == -1)
                break;
            rowVariantOrEffectAmount = (u16)func_02092994(csv, 0);
        }
    }
    if (rowIdOrEffectId == trickId && rowVariantOrEffectAmount == variant) {
        trick = (u8 *)func_0210c594(BATTLE_TRICK_SIZE, data_02155c3c);
        func_021091b4();
        *(u8 *)(trick + 0) = func_02092994(csv, 0);
        *(u16 *)(trick + 2) = func_02092994(csv, 0);
        *(u16 *)(trick + 4) = func_02092994(csv, 0);
        *(u8 *)(trick + 6) = func_02092994(csv, 0);
        *(u8 *)(trick + 7) = func_02092994(csv, 0);
        *(u16 *)(trick + 22) = func_02092994(csv, 0);
        *(u16 *)(trick + 24) = func_02092994(csv, 0);
        *(u8 *)(trick + 26) = func_02092994(csv, 0);
        *(u16 *)(trick + 28) = func_02092994(csv, 0);
        *(u8 *)(trick + 20) = func_02092994(csv, 0);
        *(u32 *)(trick + 8) = func_02092994(csv, 0);
        rowIdOrEffectId = (u16)func_02092994(csv, 0);
        rowVariantOrEffectAmount = (s16)func_02092994(csv, 0);
        *(u8 *)(trick + 30) = func_02092994(csv, 0);
        *(u8 *)(trick + 36) = func_02092994(csv, 0);
        *(u16 *)(trick + 32) = func_02092994(csv, 0);
        *(u16 *)(trick + 34) = func_02092994(csv, 0);
        *(u16 *)(trick + 38) = func_02092994(csv, 0);
        *(u16 *)(trick + 56) = 0;
        trick[58] = 0;
        trick[BATTLE_TRICK_INDEX] = trickId;
        if (rowIdOrEffectId != 0) {
            void *effects = func_02022ee0();
            *(void **)(trick + BATTLE_TRICK_EFFECT_LIST) = effects;
            func_02022f0c(effects, rowIdOrEffectId, rowVariantOrEffectAmount, 0);
        }
    }
    return trick;
}

/* Test whether mode zero uses the trick categories that also affect the primary target. */
s32 func_02065840(s32 mode, u32 trickCategory) {
    if (mode == 0) {
        switch (trickCategory) {
        case 2:
        case 5:
        case 6:
        case 7:
            return 1;
        }
    }
    return 0;
}

extern char data_02146690[];
extern void func_02005e80(char *, const char *, ...);
extern void *func_021092d8(char *);
extern s32 func_02092ab0(void *, s32);
extern s32 func_02092994(void *, s32);
extern void func_02109444(void *);
extern void func_021093b0(void *);
/* Read the graphic field for the requested user trick ID and variant. */
u16 func_02065884(u8 *trickId, s32 variant) {
    char csvPath[BATTLE_TRICK_CSV_PATH_BYTES];
    void *csv;
    s32 fieldIndex;
    s32 graphic;
    s32 rowVariant;

    func_02005e80(csvPath, data_02146690);
    csv = func_021092d8(csvPath);
    if (func_02092ab0(csv, (s32)trickId) != -1) {
        rowVariant = func_02092994(csv, 0);
        if (rowVariant != variant) {
            do {
                func_02109444(csv);
                if (func_02092ab0(csv, (s32)trickId) == -1) {
                    return 0;
                }
                rowVariant = func_02092994(csv, 0);
            } while (rowVariant != variant);
        }
        for (fieldIndex = 0; fieldIndex < USER_TRICK_GRAPHIC_FIELD_COUNT; fieldIndex++) {
            graphic = func_02092994(csv, 0);
        }
    }
    if (csv != NULL) {
        func_021093b0(csv);
    }
    return (u16)graphic;
}

extern char data_021466ac[];
/* Read the category field for the requested user trick ID and variant. */
u16 func_02065958(u8 *trickId, s32 variant) {
    char csvPath[BATTLE_TRICK_CSV_PATH_BYTES];
    void *csv;
    s32 fieldIndex;
    s32 category;
    s32 rowVariant;

    func_02005e80(csvPath, data_021466ac);
    csv = func_021092d8(csvPath);
    if (func_02092ab0(csv, (s32)trickId) != -1) {
        rowVariant = func_02092994(csv, 0);
        if (rowVariant != variant) {
            do {
                func_02109444(csv);
                if (func_02092ab0(csv, (s32)trickId) == -1) {
                    return 0;
                }
                rowVariant = func_02092994(csv, 0);
            } while (rowVariant != variant);
        }
        for (fieldIndex = 0; fieldIndex < USER_TRICK_CATEGORY_FIELD_COUNT; fieldIndex++) {
            category = (u16)func_02092994(csv, 0);
        }
    }
    if (csv != NULL) {
        func_021093b0(csv);
    }
    return (u16)category;
}

extern u64 func_02007904(void);
extern void func_021167ac(void *, s32);
extern void func_021091b4(void);
extern char data_021466c8[];
extern void *func_02065624(u16, s32, void *);
extern void func_021167f0(void *, void *);
extern void func_02064c80(void *);
extern void linked_list_remove(void *, void *);
/* Load item tricks from CSV and append enabled entries in their configured sort order. */
void func_02065a30(void) {
    IntrusiveObjectList pendingTricks;
    u64 currentTick;
    u8 *trickCollection;
    u8 *trick;
    u8 *next;
    u16 trickId;
    s16 sortOrder;
    void *csv;

    currentTick = func_02007904();
    *(u64 *)((u8 *)data_021600c8 + 0x10) = currentTick;
    *(u64 *)((u8 *)data_021600c8 + 0x8) = currentTick;
    func_021167ac(&pendingTricks, ITEM_TRICK_LINK_OFFSET);
    data_021600c8[0] = func_0210c594(4, data_02155c3c);
    func_021091b4();
    *data_021600c8[0] = func_02064be8();
    trickCollection = *data_021600c8[0];
    csv = func_021092d8(data_021466c8);
    for (trickId = 1; trickId < ITEM_TRICK_ID_LIMIT; trickId++) {
        trick = func_02065624(trickId, ITEM_TRICK_VARIANT, csv);
        if (trick != NULL) {
            if (*(s16 *)(trick + ITEM_TRICK_SORT_ORDER) != 0) {
                func_021167f0(&pendingTricks, trick);
            } else {
                func_02064c80(trick);
            }
        }
    }
    if (csv != NULL) {
        func_021093b0(csv);
    }
    sortOrder = 0;
    while (pendingTricks.count != 0) {
        for (trick = pendingTricks.head; trick != NULL; trick = next) {
            next = *(u8 **)(trick + ITEM_TRICK_NEXT);
            if (*(s16 *)(trick + ITEM_TRICK_SORT_ORDER) == sortOrder) {
                linked_list_remove(&pendingTricks, trick);
                func_021167f0(trickCollection + 4, trick);
                break;
            }
        }
        sortOrder++;
    }
}

/* Destroy the item-trick collection and free its owning pointer. */
void func_02065b80(void) {
    if (data_021600c8[BATTLE_ITEM_TRICK_COLLECTION_SLOT] != NULL) {
        func_02064c18(*data_021600c8[BATTLE_ITEM_TRICK_COLLECTION_SLOT]);
        if (data_021600c8[BATTLE_ITEM_TRICK_COLLECTION_SLOT] != NULL) {
            func_0210c5dc(data_021600c8[BATTLE_ITEM_TRICK_COLLECTION_SLOT]);
            data_021600c8[BATTLE_ITEM_TRICK_COLLECTION_SLOT] = NULL;
        }
    }
}

/* Create the shared special-trick collection and load its ownerless record 99. */
void func_02065bbc(void) {
    data_021600c8[BATTLE_SPECIAL_TRICK_COLLECTION_SLOT] = func_0210c594(sizeof(void *), data_02155c3c);
    *data_021600c8[BATTLE_SPECIAL_TRICK_COLLECTION_SLOT] = func_02064be8();
    func_02064ce4(*data_021600c8[BATTLE_SPECIAL_TRICK_COLLECTION_SLOT], BATTLE_SPECIAL_TRICK_RECORD_KIND, BATTLE_SPECIAL_TRICK_INDEX, BATTLE_SPECIAL_TRICK_NO_OWNER);
}

void func_02065c08(void) {
    /* Destroy the shared special-trick collection and its owning pointer. */
    if (data_021600c8[BATTLE_SPECIAL_TRICK_COLLECTION_SLOT] != NULL) {
        func_02064c18(*data_021600c8[BATTLE_SPECIAL_TRICK_COLLECTION_SLOT]);
        if (data_021600c8[BATTLE_SPECIAL_TRICK_COLLECTION_SLOT] != NULL) {
            func_0210c5dc(data_021600c8[BATTLE_SPECIAL_TRICK_COLLECTION_SLOT]);
            data_021600c8[BATTLE_SPECIAL_TRICK_COLLECTION_SLOT] = NULL;
        }
    }
}

s32 func_02065c44(void *skill) {
    /* Classify a skill's category into action groups 0, 1, or 2; reject unsupported categories. */
    if (skill == NULL) {
        return -1;
    }
    switch (*(u8 *)((u8 *)skill + BATTLE_SKILL_CATEGORY)) {
    case 8:
        return -1;
    case 1:
    case 2:
    case 3:
    case 4:
        return 1;
    case 5:
    case 6:
    case 9:
    case 11:
        return 0;
    case 7:
        return 2;
    default:
        return -1;
    }
}

void func_02065cb8(u8 arg0) {
    data_021600e0 = arg0;
}

extern u32 data_02162868, data_0216bf84, data_02162870;
extern u8 *data_02160204;
extern void func_0210968c(s32,s32,s32);
extern void func_02109790(s32);
extern void func_02108e54(s32);
extern void func_020212ec(void);
extern void func_02065e78(void);
extern void func_02109264(s32);
extern void func_021089e8(s32,s32,s32);
extern void func_0210dc88(void);
extern void func_020a5f14(void *,u16);
extern void func_02108f58(s32,s32);
extern void func_0206643c(void);
u8 func_02065cc8(void) {
    /* Run the map screen through its fade-in, refresh requests, exit, and cleanup. */
    s32 bothScreens = 3;
    s32 enabled = 1;
    data_02162868 = enabled;
    data_0216bf84 = 0;
    func_0210968c(bothScreens, -16, enabled);
    func_02109790(bothScreens);
    func_02108e54(enabled);
    if ((&data_021600e0)[1] == 0) func_02108e54(0);
    if ((&data_021600e0)[1]) data_02162870 = 1;
    else { func_020212ec(); }
    func_02065e78();
    {
        u32 resumeScreen = *(volatile u8 *)(&data_021600e0 + 1);
        *(volatile u32 *)&data_02162870 = 0;
        if (!resumeScreen) { func_02109264(0); func_021089e8(0, 12, 3); }
    }
    (&data_021600e0)[1] = 0;
    func_0210968c(3, 0, 30);
    func_02109790(3);
    for (;;) {
        u8 *screen = *(u8 **)((&data_021600e0) + 4);
        if (!*(u32 *)(screen + 48) && !*(u32 *)(screen + 52)) { func_0210dc88(); continue; }
        if (*(u32 *)(screen + 52)) {
            **(u32 **)screen = 0;
            screen = *(u8 **)((&data_021600e0) + 4);
            func_020a5f14(screen + 0x124, *(u16 *)(screen + 0xd4));
            *(u32 *)(*(u8 **)((&data_021600e0) + 4) + 52) = 0;
        }
        if (*(u32 *)(*(u8 **)((&data_021600e0) + 4) + 48)) break;
    }
    func_0210968c(3, -16, 30);
    func_02109790(3);
    if ((&data_021600e0)[0] != 11) {
        data_02162870 = 0;
        data_02160204[0x137] |= 1;
        func_02108f58(0, 1);
    } else if ((&data_021600e0)[0] == 11) (&data_021600e0)[1] = 1;
    func_0206643c(); func_0210dc88();
    *(volatile u32 *)&data_02162868 = 0; *(volatile u32 *)&data_0216bf84 = 0;
    return *(volatile u8 *)(&data_021600e0);
}

