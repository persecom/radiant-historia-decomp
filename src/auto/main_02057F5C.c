/* 4 functions from 0x02057AE4 to 0x02058A08 (main), found by ds-decomp. */
#include "common.h"
extern u8 *func_020bd438(u32);
extern u8 *func_02021f10(u8);
extern void func_02057a18(u16,u32,s32);
extern void *func_020f4d40(s32);
extern f32 func_0201f884(s32),func_0201f8cc(u32);
extern f32 func_020201f4(f32,f32),func_02020888(f32,f32),func_02020604(f32,f32);
extern s32 func_0201ff0c(f32);
void *func_0205817c(u32);


extern u8 *data_021600ac;
extern u8 *data_02160078;
extern u8 *data_0216020c;
extern u8 *data_02160204;
extern s32 data_02162884[], data_02162814[];
extern u32 gLcgState[];
extern void func_020477dc(void *, s32, s32);
extern void func_020468e0(u8);
extern u8 *func_02044f70(void);
extern void func_0208c788(u8, u8, s32 *, s32 *);
#pragma optimization_level 4
#pragma optimizewith strength_reduction off

/* Refresh party HP/MP numbers and the size and position of their HUD bars. */
void func_02057f5c(void) {
    u8 *bar, *widget;
    s32 hpVisible = 1;
    u8 *partyMember;
    u32 partyIndex;
    s32 widgetBaseId, numberBaseId;
    f32 currentValue, fillRatio, barRightEdge;
    s32 mpVisible = 1;
    for (partyIndex = 0; partyIndex < 3; partyIndex = (u8)(partyIndex + 1)) {
        u8 *slot = func_020bd438(partyIndex);
        if (!slot || !(*(u16 *)slot & 1))
            continue;
        partyMember = func_02021f10(slot[2]);
        numberBaseId = partyIndex * 100;
        func_02057a18((u16)(numberBaseId + 202), *(u16 *)(partyMember + PARTY_CURRENT_HP),
                      hpVisible);
        func_02057a18((u16)(numberBaseId + 203), *(u16 *)(partyMember + PARTY_CURRENT_MP),
                      hpVisible);
        widgetBaseId = partyIndex * 23;
        widget = func_0205817c((u16)(widgetBaseId + 7));
        if (widget && partyMember) {
            bar = func_020f4d40(partyIndex + 1);
            if (!*(u16 *)(partyMember + PARTY_CURRENT_HP))
                *(s32 *)(widget + PARTY_HUD_WIDGET_VISIBLE) = 0;
            else {
                currentValue = func_0201f8cc(*(u16 *)(partyMember + PARTY_CURRENT_HP));
                fillRatio = func_02020888(currentValue,
                                          func_0201f884(*(u16 *)(partyMember + PARTY_MAX_HP) +
                                                        *(s16 *)(partyMember + PARTY_BONUS_HP)));
                *(s32 *)(bar + PARTY_HUD_BAR_SCALE) =
                    func_0201ff0c(func_020201f4(4096.0f, fillRatio));
                barRightEdge = func_0201f884(partyIndex * 81 + 52);
                *(s32 *)(widget + PARTY_HUD_WIDGET_X) = func_0201ff0c(func_02020604(
                    barRightEdge,
                    func_02020888(func_02020604(32.0f, func_020201f4(32.0f, fillRatio)), 2.0f)));
                *(s32 *)(bar + PARTY_HUD_BAR_VISIBLE) = hpVisible;
                *(s32 *)(widget + PARTY_HUD_WIDGET_VISIBLE) = hpVisible;
            }
        }
        widget = func_0205817c((u16)(widgetBaseId + 8));
        if (widget && partyMember) {
            bar = func_020f4d40(partyIndex + 4);
            if (!*(u16 *)(partyMember + PARTY_CURRENT_MP))
                *(s32 *)(widget + PARTY_HUD_WIDGET_VISIBLE) = 0;
            else {
                currentValue = func_0201f8cc(*(u16 *)(partyMember + PARTY_CURRENT_MP));
                fillRatio = func_02020888(currentValue,
                                          func_0201f884(*(u16 *)(partyMember + PARTY_MAX_MP) +
                                                        *(s16 *)(partyMember + PARTY_BONUS_MP)));
                *(s32 *)(bar + PARTY_HUD_BAR_SCALE) =
                    func_0201ff0c(func_020201f4(4096.0f, fillRatio));
                barRightEdge = func_0201f884(partyIndex * 81 + 52);
                *(s32 *)(widget + PARTY_HUD_WIDGET_X) = func_0201ff0c(func_02020604(
                    barRightEdge,
                    func_02020888(func_02020604(32.0f, func_020201f4(32.0f, fillRatio)), 2.0f)));
                *(s32 *)(bar + PARTY_HUD_BAR_VISIBLE) = mpVisible;
                *(s32 *)(widget + PARTY_HUD_WIDGET_VISIBLE) = mpVisible;
            }
        }
    }
}

/* Find a field HUD widget by its numeric ID. */
void *func_0205817c(u32 widgetId) {
    u8 *hud = data_021600ac;
    u8 *widget = *(u8 **)(hud + FIELD_HUD_SPRITE_LIST);
    while (widget != NULL) {
        if (*(u32 *)(widget + PARTY_HUD_WIDGET_ID) == widgetId) {
            return widget;
        }
        widget = *(u8 **)(widget + PARTY_HUD_WIDGET_NEXT);
    }
    return NULL;
}

extern void func_020bdcc0(s32);
extern void func_020bdd84(s32);
extern void func_02108eec(s32, s32);
void func_020581b8(void) {
    u8 *obj = *(u8 **)(data_021600ac + 0x68);

    switch (*(u16 *)(data_0216020c + 0xbe)) {
    case 0:
        *(u16 *)(obj + 0x92) = 0;
        *(s32 *)(obj + 0) = 0xc8000;
        *(s32 *)(obj + 8) = 0x40000;
        func_020477dc(obj, 0, 0);
        *(s32 *)(data_0216020c + 0xb4) = 0x20000;
        *(u16 *)(data_0216020c + 0x8e) = 0x380;
        data_02162884[0] = -16;
        data_02162814[0] = -16;
        *(s16 *)(data_0216020c + 0xba) = 0;
        *(u16 *)(data_0216020c + 0xbe) = 1;
        *(u8 *)(data_0216020c + 0xd0) = 0;
        *(u8 *)(data_0216020c + 0xd8) = 0;
        break;
    case 1:
        ++*(s16 *)(data_0216020c + 0xba);
        if (*(s16 *)(data_0216020c + 0xba) > 60) {
            *(s16 *)(data_0216020c + 0xba) = 60;
            func_020477dc(obj, 2, 0);
        }
        *(s32 *)(data_0216020c + 0xb4) = 0x20000 - (((*(s16 *)(data_0216020c + 0xba) * 128) / 60) << 10);
        *(u16 *)(data_0216020c + 0x8e) = 0x380 + (*(s16 *)(data_0216020c + 0xba) * 128) / 60;
        *(s32 *)(obj + 8) = (((*(s16 *)(data_0216020c + 0xba) * 64) / 60) + 0x40) << 12;
        data_02162884[0] = (*(s16 *)(data_0216020c + 0xba) * 16) / 60 - 16;
        data_02162814[0] = (*(s16 *)(data_0216020c + 0xba) * 16) / 60 - 16;
        if (*(s16 *)(data_0216020c + 0xba) == 60) {
            *(u16 *)(data_0216020c + 0xbe) = 2;
        }
        break;
    case 2:
        func_020477dc(obj, 2, 0);
        *(s32 *)(data_021600ac + 0x10) = 0;
        func_020468e0(0);
        *(u16 *)(data_0216020c + 0xbe) = 3;
        gLcgState[0] = gLcgState[1] * gLcgState[0] + gLcgState[2];
        if ((u16)(((gLcgState[0] >> 16) * 2) >> 16) == 0) {
            *(u8 *)(data_0216020c + 0xd0) |= 3;
        } else {
            *(u8 *)(data_0216020c + 0xd0) |= 5;
        }
        break;
    case 3:
        *(s16 *)(data_0216020c + 0xba) = 60;
        break;
    case 4:
        func_020468e0(1);
        *(u16 *)(data_0216020c + 0xbe) = 5;
        break;
    case 5:
        func_020477dc(obj, 0, 0);
        --*(s16 *)(data_0216020c + 0xba);
        if (*(s16 *)(data_0216020c + 0xba) < 0) {
            *(s16 *)(data_0216020c + 0xba) = 0;
        }
        switch (*(u8 *)(data_0216020c + 0xc0)) {
        case 0:
            gLcgState[0] = gLcgState[1] * gLcgState[0] + gLcgState[2];
            *(u8 *)(data_0216020c + 0xc0) = (u8)((u16)(((gLcgState[0] >> 16) * 4) >> 16) + 1);
            ++*(s16 *)(data_0216020c + 0xba);
            break;
        case 1:
            *(s32 *)(obj + 8) = (0xdf - (*(s16 *)(data_0216020c + 0xba) * 95) / 60) << 12;
            break;
        case 2:
            *(s32 *)(obj + 0) = (0xa9 + (*(s16 *)(data_0216020c + 0xba) * 31) / 60) << 12;
            *(s32 *)(obj + 8) = (0x43 + (*(s16 *)(data_0216020c + 0xba) * 61) / 60) << 12;
            *(u16 *)(obj + 0x92) = 0xc000;
            break;
        case 3:
            *(s32 *)(obj + 0) = (0xff - (*(s16 *)(data_0216020c + 0xba) * 55) / 60) << 12;
            *(s32 *)(obj + 8) = (0x63 + (*(s16 *)(data_0216020c + 0xba) * 29) / 60) << 12;
            *(u16 *)(obj + 0x92) = 0x4000;
            break;
        case 4:
            *(s32 *)(obj + 0) = (0x11f - (*(s16 *)(data_0216020c + 0xba) * 87) / 60) << 12;
            *(s32 *)(obj + 8) = (0xa3 - (*(s16 *)(data_0216020c + 0xba) * 35) / 60) << 12;
            *(u16 *)(obj + 0x92) = 0x4000;
            break;
        case 5:
            break;
        }
        *(s32 *)(data_0216020c + 0xb4) = 0x20000 - (((*(s16 *)(data_0216020c + 0xba) * 128) / 60) << 10);
        *(u16 *)(data_0216020c + 0x8e) = 0x380 + (*(s16 *)(data_0216020c + 0xba) * 128) / 60;
        data_02162884[0] = (*(s16 *)(data_0216020c + 0xba) * 16) / 60 - 16;
        data_02162814[0] = (*(s16 *)(data_0216020c + 0xba) * 16) / 60 - 16;
        if (*(s16 *)(data_0216020c + 0xba) == 0) {
            *(u16 *)(data_0216020c + 0xbe) = 6;
        }
        break;
    case 6:
        data_02160204[0x11f] = *(u8 *)(data_0216020c + 0xc1);
        *(s32 *)(data_021600ac + 0xc) = 1;
        data_02160204[0xd8] = 0x26;
        if (func_02044f70() == NULL) break;
        if (*(s32 *)(func_02044f70() + 8) != 1) break;
        data_02160204[0xd8] = 0x12;
        *(s32 *)(func_02044f70() + 0xc) |= 1;
        *(s32 *)(func_02044f70() + 0xc) |= 2;
        break;
    case 7:
        func_020477dc(obj, 0, 0);
        --*(s16 *)(data_0216020c + 0xba);
        if (*(s16 *)(data_0216020c + 0xba) < 0) {
            *(s16 *)(data_0216020c + 0xba) = 0;
        }
        switch (*(u8 *)(data_0216020c + 0xc0)) {
        case 0:
            gLcgState[0] = gLcgState[1] * gLcgState[0] + gLcgState[2];
            *(u8 *)(data_0216020c + 0xc0) = (u8)((u16)(((gLcgState[0] >> 16) * 4) >> 16) + 1);
            ++*(s16 *)(data_0216020c + 0xba);
            break;
        case 1:
            *(s32 *)(obj + 8) = (0xdf - (*(s16 *)(data_0216020c + 0xba) * 95) / 60) << 12;
            break;
        case 2:
            *(s32 *)(obj + 0) = (0xa9 + (*(s16 *)(data_0216020c + 0xba) * 31) / 60) << 12;
            *(s32 *)(obj + 8) = (0x43 + (*(s16 *)(data_0216020c + 0xba) * 61) / 60) << 12;
            *(u16 *)(obj + 0x92) = 0xc000;
            break;
        case 3:
            *(s32 *)(obj + 0) = (0xff - (*(s16 *)(data_0216020c + 0xba) * 55) / 60) << 12;
            *(s32 *)(obj + 8) = (0x63 + (*(s16 *)(data_0216020c + 0xba) * 29) / 60) << 12;
            *(u16 *)(obj + 0x92) = 0x4000;
            break;
        case 4:
            *(s32 *)(obj + 0) = (0x11f - (*(s16 *)(data_0216020c + 0xba) * 87) / 60) << 12;
            *(s32 *)(obj + 8) = (0xa3 - (*(s16 *)(data_0216020c + 0xba) * 35) / 60) << 12;
            *(u16 *)(obj + 0x92) = 0x4000;
            break;
        case 5:
            break;
        }
        *(s32 *)(data_0216020c + 0xb4) = 0x20000 - (((*(s16 *)(data_0216020c + 0xba) * 128) / 60) << 10);
        *(u16 *)(data_0216020c + 0x8e) = 0x380 + (*(s16 *)(data_0216020c + 0xba) * 128) / 60;
        data_02162884[0] = (*(s16 *)(data_0216020c + 0xba) * 16) / 60 - 16;
        data_02162814[0] = (*(s16 *)(data_0216020c + 0xba) * 16) / 60 - 16;
        if (*(s16 *)(data_0216020c + 0xba) != 0) break;
        func_020bdcc0(2);
        func_020bdd84(2);
        data_02160204[0xd8] = 2;
        data_02160204[0x11d] |= 1;
        func_02108eec(0, 1000);
        func_02108eec(1, 1000);
        *(s32 *)(data_021600ac + 0xc) = 1;
        break;
    }
}

