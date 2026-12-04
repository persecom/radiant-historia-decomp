/* 7 functions from 0x02056D10 to 0x02057AE4 (main), found by ds-decomp. */
#include "common.h"
extern u8 data_0214656c[], data_0214658c[], data_021465b4[], data_021465dc[], data_02146608[], data_0214662c[];
extern void *func_021092d8(void *);
extern int func_020f685c(void *, int);
extern int func_02109444(void *);
extern void func_021093b0(void *);
extern void func_02005e80(void *, void *, ...);
extern void func_020f2524(void *, void *, int, void *, void *);

extern u8 *data_021600ac;
extern u8 *func_02057764(u16, s32, s16, s16, s16, s8, u16, u8, s32);
extern void linked_list_remove(void **, void *);
extern void func_0210c5dc(void *);
extern void func_020f4f04(void *);
extern void func_02056fbc(void);
extern s32 func_020a2c5c(s32, s32, s32, s32, s32);
extern s32 func_020a8844(s32, s32, s32, s32);
extern void func_020a9830(void *, void *, s32, s32, s32, s32);
extern void func_020a9610(void *, s32, s32, s32, s32, s32);
extern void func_02044820(u32);
extern void func_021167ac(void *, s32);
extern u8 *func_020bd438(s32);
extern u8 *func_02021f10(s32);
extern void func_02057244(void);
extern u32 data_02160204;
extern u32 data_02160078;
extern u32 data_02155c3c;
extern u8 data_02146568;
extern u8 *func_0210c594(s32, s32);
extern u8 *func_020f4d40(s32);
extern u8 *func_020f4c2c(s32);
extern u8 *func_020f4ec4(void);
extern s32 func_020f50bc(void *, void *, void *, ...);
typedef struct { s32 v[5]; } SpriteParams_02057244;
typedef struct { s32 v[546]; } SpriteTable_02057244;
extern const SpriteParams_02057244 data_0213f3c4;
extern const SpriteTable_02057244 data_0213f3d8;
extern f32 func_0201f8cc(u32),func_0201f884(s32);
extern f32 func_02020888(f32,f32),func_020201f4(f32,f32),func_02020604(f32,f32);
extern s32 func_0201ff0c(f32);
extern void func_0208c788(s32,s32,s32 *,s32 *);
extern void func_020f5114(void *, s32);
extern void func_021167f0(void *, void *);

/* Initialize the field HUD location text, party statistics, sprites, and gold display. */
void func_02056d10(void) {
    u8 partyIndex;
    s32 visible;
    func_02056fbc();
    partyIndex = 0;
    if (func_020a2c5c(5, 0xe, partyIndex, 0x7d0, 7) == 0) {
        return;
    }
    *(u32 *)(data_021600ac + FIELD_HUD_TEXT_RENDERER) = func_020a8844(0x20, 0x1c0, 0x20, 2);
    func_020a9830(data_021600ac + FIELD_HUD_TEXT_TASK, data_021600ac + FIELD_HUD_TEXT_STATE, partyIndex, partyIndex, partyIndex, partyIndex);
    func_020a9610(data_021600ac + FIELD_HUD_TEXT_STATE, *(u32 *)(data_021600ac + FIELD_HUD_TEXT_RESOURCE), 1, *(u32 *)(data_021600ac + FIELD_HUD_TEXT_RENDERER), partyIndex, partyIndex);
    func_02044820(*(u16 *)((u8 *)data_02160204 + FIELD_SUBSCREEN_MAP_ID));
    func_021167ac(data_021600ac + FIELD_HUD_SPRITE_LIST, FIELD_HUD_SPRITE_LINK);
    func_021167ac(data_021600ac + FIELD_HUD_NUMBER_LIST, 0x20);
    for (; partyIndex < FIELD_SUBSCREEN_PARTY_SIZE; partyIndex++) {
        u8 *partySlot = func_020bd438(partyIndex);
        if (partySlot == 0) {
            continue;
        }
        if ((*(u16 *)partySlot & 1) == 0) {
            continue;
        }
        u8 *partyMember = func_02021f10(*(u8 *)(partySlot + 2));
        func_02057764(partyIndex * 0x64 + 0xc9, partyMember[FIELD_HUD_PARTY_LEVEL], partyIndex * 0x51 + 0x4f, 0x88, 1, 5, 0x160, 1, 1);
        func_02057764(partyIndex * 0x64 + 0xca, *(u16 *)(partyMember + PARTY_CURRENT_HP), partyIndex * 0x51 + 0x4f, 0x91, 1, 5, 0x160, 1, 1);
        func_02057764(partyIndex * 0x64 + 0xcb, *(u16 *)(partyMember + PARTY_CURRENT_MP), partyIndex * 0x51 + 0x4f, 0x9e, 1, 5, 0x160, 1, 1);
    }
    visible = 1;
    func_02057244();
    func_02057764(0x3e8 - visible, *(s32 *)((u8 *)data_02160078 + FIELD_HUD_GOLD), 0xe2, 0x75, visible, 8, 0x120, visible, 0);
}

/* Destroy every field HUD number display and all of its digit sprites. */
void func_02056f2c(void) {
    u8 *number = *(u8 **)(data_021600ac + FIELD_HUD_NUMBER_LIST);
    while (number != NULL) {
        u8 *digit = *(u8 **)(number + FIELD_HUD_NUMBER_DIGITS);
        u8 *nextNumber = *(u8 **)(number + FIELD_HUD_NUMBER_NEXT);
        while (digit != NULL) {
            void *sprite = *(void **)(digit + FIELD_HUD_DIGIT_SPRITE);
            u8 *nextDigit = *(u8 **)(digit + FIELD_HUD_DIGIT_NEXT);
            func_020f4f04(sprite);
            linked_list_remove((void **)(number + FIELD_HUD_NUMBER_DIGITS), digit);
            if (digit != NULL) func_0210c5dc(digit);
            digit = nextDigit;
        }
        linked_list_remove((void **)(data_021600ac + FIELD_HUD_NUMBER_LIST), number);
        if (number != NULL) func_0210c5dc(number);
        number = nextNumber;
    }
}

/* Load area and active-party sprite resources for the field subscreen. */
void func_02056fbc(void) {
void *characterResources[3], *paletteResources[3];
u8 index;
u8 areaId=0;
u8 *resource;
void *areaTable;
func_021167ac(characterResources,FIELD_SUBSCREEN_RESOURCE_LINK);
func_021167ac(paletteResources,FIELD_SUBSCREEN_RESOURCE_LINK);
resource=func_0210c594(FIELD_SUBSCREEN_RESOURCE_SIZE,data_02155c3c);
areaTable=func_021092d8(data_0214656c);
if (!areaTable) return;
for(index=0;index<(*(u16 *)((u8 *)data_02160204+FIELD_SUBSCREEN_MAP_ID)-1)/FIELD_SUBSCREEN_MAPS_PER_AREA+1;index++){
areaId=func_020f685c(areaTable,0);
if(!func_02109444(areaTable)) break;
}
func_021093b0(areaTable);
if(areaId){
func_02005e80(resource,data_0214658c,areaId);
*(u16 *)(resource+FIELD_SUBSCREEN_PALETTE_SLOT)=12;
func_021167f0(characterResources,resource);
}else if(resource) func_0210c5dc(resource);
for(index=0;index<FIELD_SUBSCREEN_PARTY_SIZE;index++){
u8 *partyEntry=func_020bd438(index);
u8 *partyResource;
if(!partyEntry) continue;
if(!(*(u16 *)partyEntry&1)) continue;
partyResource=func_0210c594(FIELD_SUBSCREEN_RESOURCE_SIZE,data_02155c3c);
func_02005e80(partyResource,data_021465b4,partyEntry[2]);
*(u16 *)(partyResource+FIELD_SUBSCREEN_CHARACTER_SLOT)=index*5+1;
func_021167f0(characterResources,partyResource);
partyResource=func_0210c594(FIELD_SUBSCREEN_RESOURCE_SIZE,data_02155c3c);
func_02005e80(partyResource,data_021465dc,partyEntry[2]);
*(u16 *)(partyResource+FIELD_SUBSCREEN_PALETTE_SLOT)=index+13;
func_021167f0(paletteResources,partyResource);
}
func_020f2524(data_02146608,data_0214662c,2,characterResources,paletteResources);
while((resource=characterResources[0])!=0){linked_list_remove(characterResources,resource);if(resource)func_0210c5dc(resource);}
while((resource=paletteResources[0])!=0){linked_list_remove(paletteResources,resource);if(resource)func_0210c5dc(resource);}
}

void func_02057244(void) {
    /* Spawn battle HUD sprites for each active party slot (HP/MP/EXP bars). */
    SpriteParams_02057244 params = data_0213f3c4;
    SpriteTable_02057244 table = data_0213f3d8;
    s32 zero = 0;
    u8 *sprite, *tex, *member;
    u16 slot;
    u32 kind;
    f32 ratio, value;
    for (slot = 0; slot < 3; slot++) {
        u8 *entry = func_020bd438((u8)slot);
        if (!entry)
            continue;
        if (!(*(u16 *)entry & 1))
            continue;
        for (kind = 0; kind < 23; kind = (u16)(kind + 1)) {
            u16 index = (kind + slot * 23) * 7;
            s32 bonus, maximum;
            sprite = func_020f4ec4();
            *(s32 *)(sprite + 8) = table.v[index];
            *(s32 *)(sprite + 12) = table.v[index + 1];
            *(u16 *)(sprite + 0x44) = table.v[index + 4];
            *(s32 *)(sprite + 0x48) = table.v[index + 6];
            params.v[1] = table.v[index + 2];
            params.v[2] = table.v[index + 3];
            params.v[3] = table.v[index + 5];
            member = func_02021f10(entry[2]);
            switch (kind) {
            case 7:
                tex = func_020f4d40(slot + 1);
                if (!tex) {
                    tex = func_020f4c2c(slot + 1);
                    *(s32 *)(tex + 0x20) = 0x1000;
                    *(s32 *)(tex + 0x24) = 0x1000;
                }
                if (*(u16 *)(member + 0x10) == 0) {
                    *(s32 *)(sprite + 0x20) = zero;
                    break;
                }
                value = func_0201f8cc(*(u16 *)(member + 0x10));
                maximum = *(u16 *)(member + 0x12);
                bonus = *(s16 *)(member + 0x24);
                goto stat_ratio;
            case 8:
                tex = func_020f4d40(slot + 4);
                if (!tex) {
                    tex = func_020f4c2c(slot + 4);
                    *(s32 *)(tex + 0x20) = 0x1000;
                    *(s32 *)(tex + 0x24) = 0x1000;
                }
                if (*(u16 *)(member + 0x14) == 0) {
                    *(s32 *)(sprite + 0x20) = zero;
                    break;
                }
                value = func_0201f8cc(*(u16 *)(member + 0x14));
                maximum = *(u16 *)(member + 0x16);
                bonus = *(s16 *)(member + 0x26);
            stat_ratio:
                ratio = func_02020888(value, func_0201f884(maximum + bonus));
                *(s32 *)(tex + 0x20) = func_0201ff0c(func_020201f4(4096.0f, ratio));
                value = func_0201f884(slot * 81 + 52);
                *(s32 *)(sprite + 8) = func_0201ff0c(func_02020604(value, func_02020888(func_02020604(32.0f, func_020201f4(32.0f, ratio)), 2.0f)));
                break;
            case 20: {
                s32 needed, previous;
                tex = func_020f4d40(slot + 7);
                if (!tex) {
                    tex = func_020f4c2c(slot + 7);
                    *(s32 *)(tex + 0x20) = 0x1000;
                    *(s32 *)(tex + 0x24) = 0x1000;
                }
                needed = zero;
                previous = zero;
                func_0208c788(member[0x42], member[0x43], &needed, &previous);
                if (*(u32 *)(member + 4) != 0) {
                    value = func_0201f8cc(*(u32 *)(member + 4) - previous);
                    ratio = func_02020888(value, func_0201f884(needed));
                    if (member[0x43] == 99)
                        ratio = 1.0f;
                    if (0.0f == ratio) {
                        *(s32 *)(sprite + 0x20) = zero;
                        break;
                    }
                    *(s32 *)(tex + 0x20) = func_0201ff0c(func_020201f4(4096.0f, ratio));
                    value = func_0201f884(slot * 81 + 29);
                    *(s32 *)(sprite + 8) = func_0201ff0c(func_02020604(value, func_02020888(func_02020604(64.0f, func_020201f4(64.0f, ratio)), 2.0f)));
                } else
                    *(s32 *)(sprite + 0x20) = zero;
                break;
            }
            default:
                tex = func_020f4d40(zero);
                if (!tex) {
                    tex = func_020f4c2c(zero);
                    *(s32 *)(tex + 0x20) = 0x1000;
                    *(s32 *)(tex + 0x24) = 0x1000;
                }
                break;
            }
            if (kind >= 9 && kind <= 19) {
                if (*((u8 *)data_02160204 + 0x11c)) {
                    s32 mana = *(u16 *)(member + 0x34);
                    if (mana == 100)
                        *(s32 *)(sprite + 0x20) = 1;
                    else if ((s32)kind - 9 < (mana % 100) / 9)
                        *(s32 *)(sprite + 0x20) = 1;
                    else
                        *(s32 *)(sprite + 0x20) = zero;
                } else
                    *(s32 *)(sprite + 0x20) = zero;
            }
            if (*((u8 *)data_02160204 + 0x11c) == 0) {
                if (kind == 21)
                    *(s32 *)(sprite + 0x20) = 1;
                if (kind == 22)
                    *(s32 *)(sprite + 0x20) = 1;
            } else {
                if (kind == 21)
                    *(s32 *)(sprite + 0x20) = zero;
                if (kind == 22)
                    *(s32 *)(sprite + 0x20) = zero;
            }
            if (!func_020f50bc(sprite, &params, tex))
                return;
            func_020f5114(sprite, *(s32 *)(sprite + 0x20));
            func_021167f0(data_021600ac + 0x8c4, sprite);
        }
    }
    {
        u8 *tex = func_020f4d40(0);
        u16 kind;
        for (kind = 69; kind < 78; kind = (u16)(kind + 1)) {
            u16 index = kind * 7;
            u8 *sprite = func_020f4ec4();
            *(s32 *)(sprite + 8) = table.v[index];
            *(s32 *)(sprite + 12) = table.v[index + 1];
            *(u16 *)(sprite + 0x44) = table.v[index + 4];
            *(s32 *)(sprite + 0x48) = table.v[index + 6];
            params.v[1] = table.v[index + 2];
            params.v[2] = table.v[index + 3];
            params.v[3] = table.v[index + 5];
            if (!func_020f50bc(sprite, &params, tex))
                return;
            func_020f5114(sprite, 1);
            func_021167f0(data_021600ac + 0x8c4, sprite);
        }
    }
}

#pragma scheduling on
