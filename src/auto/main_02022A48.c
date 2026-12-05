/* 9 functions from 0x02022A48 to 0x0202318C (main), found by ds-decomp. */
#include "common.h"
#include "battle_art_level.h"

extern void *data_02155c3c;
extern void *func_0210c594(s32, void *);
extern void func_021167ac(void *, s32);
extern void func_021167f0(void *, void *);
extern void linked_list_remove(void *, void *);
extern void func_0210c5dc(void *);

int func_02030630(void *,int);
void func_020305b0(void *,int);
void *func_020ddb90(u16);
void func_020d2f44(void);
void func_020c3020(void *);
void func_020226ec(u8 *,u32);
/* Clear one battle status-flag icon on an actor, then show the next remaining flag. */
void func_02022a48(u8 *actor, u32 mask) {
    u16 i;
    u32 status_flags;
    u16 *icon = *(u16 **)(*(u8 **)(actor + 0x118) + 0xa0);
    u16 lookup_id;
    void *overlay;
    int force_refresh = 0;

    switch (mask) {
    case 0x1u:
        if (icon[1] == 0x53) {
            icon[0] = 0;
            icon[1] = 0;
        }
        func_020305b0(icon, func_02030630(icon, 0x53));
        mask = 0xbba;
        break;
    case 0x2u:
        if (icon[1] == 0x54) {
            icon[0] = 0;
            icon[1] = 0;
        }
        func_020305b0(icon, func_02030630(icon, 0x54));
        mask = 0xbbb;
        break;
    case 0x4u:
        if (icon[1] == 0x55) {
            icon[0] = 0;
            icon[1] = 0;
        }
        func_020305b0(icon, func_02030630(icon, 0x55));
        mask = 0xbbc;
        break;
    case 0x8u:
        if (icon[1] == 0x56) {
            icon[0] = 0;
            icon[1] = 0;
        }
        func_020305b0(icon, func_02030630(icon, 0x56));
        mask = 0xbbd;
        break;
    case 0x10u:
        if (icon[1] == 0x57) {
            icon[0] = 0;
            icon[1] = 0;
        }
        func_020305b0(icon, func_02030630(icon, 0x57));
        mask = 0xbbe;
        break;
    case 0x20u:
        if (icon[1] == 0x58) {
            icon[0] = 0;
            icon[1] = 0;
        }
        func_020305b0(icon, func_02030630(icon, 0x58));
        mask = 0xbbf;
        force_refresh = 1;
        break;
    case 0x80u:
    case 0x200u:
    case 0x800u:
    case 0x2000u:
    case 0x8000u:
    case 0x20000u:
    case 0x80000u:
    case 0x100000u:
    case 0x200000u:
    case 0x800000u:
    case 0x1000000u:
    case 0x2000000u:
    case 0x20000000u:
    case 0x40000000u:
    case 0x80000000u:
        if (icon[1] == 0x59) {
            icon[0] = 0;
            icon[1] = 0;
        }
        func_020305b0(icon, func_02030630(icon, 0x59));
        mask = 0xbc1;
        break;
    case 0x40u:
    case 0x100u:
    case 0x400u:
    case 0x1000u:
    case 0x4000u:
    case 0x10000u:
    case 0x40000u:
    case 0x400000u:
        if (icon[1] == 0x5a) {
            icon[0] = 0;
            icon[1] = 0;
        }
        func_020305b0(icon, func_02030630(icon, 0x5a));
        mask = 0xbc2;
        break;
    case 0x4000000u:
        if (icon[1] == 0x5b) {
            icon[0] = 0;
            icon[1] = 0;
        }
        func_020305b0(icon, func_02030630(icon, 0x5b));
        mask = 0xbc3;
        break;
    case 0x8000000u:
        if (icon[1] == 0x5c) {
            icon[0] = 0;
            icon[1] = 0;
        }
        func_020305b0(icon, func_02030630(icon, 0x5c));
        mask = 0xbc4;
        break;
    case 0x10000000u:
        if (icon[1] == 0x5d) {
            icon[0] = 0;
            icon[1] = 0;
        }
        func_020305b0(icon, func_02030630(icon, 0x5d));
        mask = 0xbc5;
        break;
    }

    {
        int cleared = 0;
        if (mask) {
            u8 side = **(u8 **)(actor + 0x118);
            if (side == 0)
                lookup_id = *(u16 *)(actor + 0x90) + 0x190;
            else if (side == 1)
                lookup_id = *(u16 *)(actor + 0x90) + 0x135;
            overlay = func_020ddb90(lookup_id);
            if (overlay) {
                func_020d2f44();
                func_020c3020(overlay);
                cleared = 1;
            }
        }
        if (cleared || force_refresh) {
            status_flags = *(u32 *)(*(u8 **)(actor + 0x118) + 0x78);
            i = 0;
            for (; i < 32; i++) {
                if (status_flags & (1 << i)) {
                    func_020226ec(actor, 1 << i);
                    return;
                }
            }
        }
    }
}

/* Allocate an empty intrusive list whose links lie at offset 0x18 in each object. */
void *func_02022ee0(void) {
    void *list = func_0210c594(0xc, data_02155c3c);
    func_021167ac(list, 0x18);
    return list;
}

/* Allocate a zeroed battle entry, initialize its IDs and mode, and append it to the list. */
void func_02022f0c(void *list, u16 firstId, u16 secondId, u8 mode) {
    u8 *entry = func_0210c594(0x20, data_02155c3c);
    *(u16 *)(entry + 0x0) = firstId;
    *(u16 *)(entry + 0x2) = secondId;
    *(u8 *)(entry + 0xe) = mode;
    *(u16 *)(entry + 0x6) = 0;
    *(u16 *)(entry + 0x8) = 0;
    *(u16 *)(entry + 0xa) = 0;
    func_021167f0(list, entry);
}

void func_02022f60(void **list) {
    /* Unlink and free every list entry, then free the list header. */
    void *entry;
    while ((entry = *list) != NULL) {
        linked_list_remove(list, entry);
        if (entry != NULL) {
            func_0210c5dc(entry);
        }
    }
    if (list != NULL) {
        func_0210c5dc(list);
    }
}

extern char data_02145ff0[];
extern void func_02005e80(char *, const char *);
extern void *func_021092d8(char *);
extern s32 func_02092ab0(void *, u16);
extern s32 func_02092994(void *, s32);
extern void func_021093b0(void *);
/* Load the matching art ID and level's five parameters from _ArtsLevel.csv. */
s32 func_02022fb0(u8 *artLevel) {
    char path[BATTLE_ART_LEVEL_PATH_CAPACITY];
    void *csv;
    u16 requestedLevel;
    u16 rowLevel;
    s32 searching;
    u16 artId;

    artId = *(u16 *)(artLevel + BATTLE_ART_LEVEL_ART_ID);
    requestedLevel = *(u16 *)(artLevel + BATTLE_ART_LEVEL_LEVEL);
    func_02005e80(path, data_02145ff0);
    csv = func_021092d8(path);
    searching = 1;
    do {
        rowLevel = 0;
        if (func_02092ab0(csv, artId) != -1) {
            rowLevel = (u16)func_02092994(csv, 0);
            if (requestedLevel == rowLevel) {
                searching = 0;
            }
        } else {
            searching = 0;
        }
    } while (searching != 0);

    if (rowLevel != 0) {
        *(u16 *)(artLevel + 6) = (u16)func_02092994(csv, 0);
        *(u16 *)(artLevel + 8) = (u16)func_02092994(csv, 0);
        *(u16 *)(artLevel + 10) = (u16)func_02092994(csv, 0);
        *(u16 *)(artLevel + 0x10) = (u16)func_02092994(csv, 0);
        *(s32 *)(artLevel + 0x14) = func_02092994(csv, 0);
        if (csv != NULL) {
            func_021093b0(csv);
        }
        return 1;
    }
    if (csv != NULL) {
        func_021093b0(csv);
    }
    return 0;
}

extern void func_0202318c(u32, u8 *, u32, u32);
u8 *func_020230c8(u8 **effectList, u16 effectId) {
    /* Return the first battle effect record with the requested ID. */
    u8 *effect;
    if (effectList == NULL) {
        return NULL;
    }
    effect = *effectList;
    while (effect != NULL) {
        if (*(u16 *)effect == effectId) {
            return effect;
        }
        effect = *(u8 **)(effect + BATTLE_EFFECT_RECORD_NEXT);
    }
    return NULL;
}

void *func_02023100(void **arg0) {
    return *arg0;
}

/* Find the first unit-type damage bonus effect, checking IDs in ascending order. */
u8 *func_02023108(u8 **effectList) {
    u8 typeIndex;
    for (typeIndex = 0; typeIndex < BATTLE_TYPE_BONUS_EFFECT_COUNT; typeIndex++) {
        u8 *effect = func_020230c8(effectList, (u16)(typeIndex + BATTLE_TYPE_BONUS_EFFECT_FIRST));
        if (effect != NULL) {
            return effect;
        }
    }
    return NULL;
}

/* Apply each effect record to the source and target using the selected context mode. */
void func_02023148(u8 **effectList, u32 source, u32 target, u32 contextMode) {
    u8 *effect;
    if (effectList != NULL) {
        effect = *effectList;
        while (effect != NULL) {
            func_0202318c(contextMode, effect, source, target);
            effect = *(u8 **)(effect + BATTLE_EFFECT_RECORD_NEXT);
        }
    }
}

