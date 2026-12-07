/* 11 functions from 0x0209DFDC to 0x0209EE60 (main), found by ds-decomp. */
#include "common.h"
#include "textured_quad.h"
extern u8 data_02148964[],data_02148978[],data_02148994[],data_021489ac[],data_021489c4[],data_021489e0[];
extern void *func_020a8604(s32,s32);
extern void *func_020a84b8(s32,s32);
extern void *func_020a94b8(void *);
extern void func_020a9830(void *,void *,s32,s32,s32,s32);
extern void func_020a9610(void *,void *,s32,void *,s32,s32);

extern u8 *data_021600b0;
extern u8 *data_02160204;
extern u16 data_021626a6, data_021626a8, data_021628f8;
extern u16 data_02162908[4];
extern void func_020a957c(void *);
extern void func_0210d27c(s32);
extern void func_0210c5dc(void *);
extern void func_0209e688(void);
extern void func_0203bc34(void *, void *, void *, s32, s32, s32);
extern void func_020a899c(void *);
typedef struct { s16 field[10]; } Unk_0209e688;
extern const Unk_0209e688 data_02142bc8;

typedef struct {
    u16 f0;
    u16 f2;
} Unk_02142c40;

extern Unk_02142c40 data_02142c40[5];
extern Unk_02142c40 data_02142bf0[5];

typedef struct {
    u16 x;
    u16 y;
    u16 z;
} Unk_0209edc8_vec;

extern void func_0209f684(s32, Unk_0209edc8_vec, s16);
extern void func_020a8810(void *, u32);
extern void func_020a5858(void *);
extern void func_020a5ce4(void *);
extern void func_0209f1c4(s32, s32, s32, s32, void *, s32);
extern void func_020a0fd4(s32, s32);

extern void *func_020a583c(void);
extern void func_0209e8a4(void *, u32);
extern void func_020a3bbc(s32);
extern void func_021098ac(void *);
void func_0209dfdc(void) {
    struct Menu {
        void *unk_00;
        u8 **objs[7];
        u8 unk_20;
        u8 unk_21[7];
        s32 pos[7];
        u8 unk_44[7];
        u8 unk_4b;
        u16 timer;
        s8 unk_4e[0x40];
        u8 unk_8e;
        u8 sel;
        u8 unk_90;
    };
    s16 i;
    struct Menu *p = *(struct Menu **)(data_021600b0 + 0x1c0);
    if (p == NULL) {
        return;
    }
    switch (p->unk_20) {
    case 0:
        p->unk_20 = 5;
        p->timer = 0;
        p->unk_8e = 0;
        for (i = 0; i < 7; i++) {
            p->pos[i] = 0x100000;
            if (i == p->sel) {
                func_020a8810(*p->objs[i], 0x13);
            } else {
                func_020a8810(*p->objs[i], 0x14);
            }
        }
        if (p->unk_00 != NULL) {
            func_020a957c(p);
        }
        if (p->unk_4e[0] != 0) {
            p->unk_00 = func_020a94b8(p->unk_4e);
        }
        break;
    case 1: {
        s32 cnt = 0;
        u16 row = 0;
        s16 last = 0;
        for (i = 0; i < 7; i++) {
            if (p->unk_44[i] == 0) {
                continue;
            }
            cnt++;
            if (p->timer > (cnt - 1) * 4) {
                p->pos[i] -= p->pos[i] / 7;
                if (p->pos[i] <= 0x89000) {
                    p->pos[i] = 0x89000;
                }
            }
            if (!(p->unk_8e & (1 << i)) && p->unk_44[i] != 0) {
                u8 *o2 = *p->objs[i];
                ((void (*)(void *))*(void **)(o2 + 4))(o2);
                func_0203bc34(p->unk_00, *p->objs[i], (void *)(s32)p->unk_44[i], 0, 0, 0);
                func_020a899c(*p->objs[i]);
                p->unk_8e |= (u8)(1 << i);
            }
            if (p->unk_44[i] != 0) {
                *(s32 *)(*p->objs[i] + 0x44) = p->pos[i] + 0x6000;
                *(s32 *)(*p->objs[i] + 0x48) = (0xc5 - (p->unk_90 - row) * 0x19) << 12;
                row++;
                *(s32 *)(*p->objs[i] + 0x4c) = 0x276000;
            }
            last = i;
        }
        if (p->pos[last] == 0x89000) {
            p->unk_20 = 2;
        }
        func_0209e688();
        break;
    }
    case 2:
        if (data_021626a6 & 0x40) {
            func_0210d27c(2);
            do {
                if (p->sel == 0) {
                    p->sel = 6;
                } else {
                    p->sel--;
                }
            } while (p->unk_21[p->sel] == 0);
        }
        if (data_021626a6 & 0x80) {
            func_0210d27c(2);
            do {
                p->sel++;
                p->sel = (s32)p->sel % 7;
            } while (p->unk_21[p->sel] == 0);
        }
        if (data_021626a8 & 1) {
            func_0210d27c(3);
            p->timer = 0;
            p->unk_20 = 3;
        }
        if ((data_021626a8 & 2) && p->unk_20 != 3) {
            for (i = 0; i < 7; i++) {
                if (p->unk_21[i] == 2) {
                    p->sel = i;
                    func_0210d27c(5);
                    p->timer = 0;
                    p->unk_20 = 3;
                    break;
                }
            }
        }
        if (p->unk_20 != 3) {
            s16 count = 0;
            s16 row;
            for (i = 0; i < 7; i++) {
                if (p->unk_21[i] != 0) {
                    count++;
                }
            }
            row = 0;
            for (i = 0; i < 7; i++) {
                if (p->unk_21[i] != 0) {
                    s32 y = 0xbf - (count - row) * 0x18;
                    s32 bottom = y + 0x10;
                    s32 touchY = data_02162908[1];
                    s32 x = data_02162908[0];
                    s32 inside;
                    if (x >= 0x89 && x <= 0x100 && touchY >= y && touchY <= bottom) {
                        inside = 1;
                    } else {
                        inside = 0;
                    }
                    if (inside && data_021628f8) {
                        if (p->sel == i) {
                            func_0210d27c(0xb);
                            p->timer = 0;
                            p->unk_20 = 3;
                        } else {
                            func_0210d27c(2);
                            p->sel = i;
                        }
                    }
                    row++;
                }
            }
        }
        for (i = 0; i < 7; i++) {
            if (i == p->sel) {
                func_020a8810(*p->objs[i], 0x13);
            } else {
                func_020a8810(*p->objs[i], 0x14);
            }
        }
        func_0209e688();
        break;
    case 3: {
        u16 row = 0;
        s32 cnt = 0;
        s32 last = 0;
        for (i = 0; i < 7; i++) {
            if (p->unk_44[i] == 0) {
                continue;
            }
            cnt++;
            if (p->timer > (cnt - 1) * 4) {
                p->pos[i] += p->pos[i] / 6;
                if (p->pos[i] >= 0x100000) {
                    p->pos[i] = 0x100000;
                }
            }
            if (p->unk_44[i] != 0) {
                *(s32 *)(*p->objs[i] + 0x44) = p->pos[i] + 0x6000;
                *(s32 *)(*p->objs[i] + 0x48) = (0xc5 - (p->unk_90 - row) * 0x19) << 12;
                row++;
                *(s32 *)(*p->objs[i] + 0x4c) = 0x276000;
            }
            last = i;
        }
        if (p->pos[last] == 0x100000) {
            data_02160204[0x86] = p->sel;
            p->unk_20 = 4;
        }
        func_0209e688();
        break;
    }
    case 4:
        *(s8 *)(data_02160204 + 0x86) = -1;
        func_020a957c(p);
        p->unk_20 = 5;
        return;
    case 5:
        p->timer = 0;
        break;
    case 6:
        p->unk_20 = 1;
        p->timer = 0;
        p->unk_8e = 0;
        for (i = 0; i < 7; i++) {
            p->pos[i] = 0x100000;
            if (i == p->sel) {
                func_020a8810(*p->objs[i], 0x13);
            } else {
                func_020a8810(*p->objs[i], 0x14);
            }
        }
        if (p->unk_00 != NULL) {
            func_020a957c(p);
        }
        if (p->unk_4e[0] != 0) {
            p->unk_00 = func_020a94b8(p->unk_4e);
        }
        break;
    }
    p->timer++;
}

void func_0209e688(void)
{
    /* Draw enabled menu rows using normal, selected or pressed textures. */
    int positionOffset;
    u8 *menu = *((u8 **)(data_021600b0 + SEVEN_MENU_STATE_POINTER));
    Unk_0209e688 quad = data_02142bc8;
    s32 positionFx;
    u16 entry;
    u16 visibleRow;
    visibleRow = 0; entry = visibleRow;
    *((volatile u32 *)0x040004a4) = 0x1f00c0;
    for (; entry < SEVEN_MENU_ENTRY_COUNT; entry++) {
        if (menu[SEVEN_MENU_ENABLED + entry]) {
            positionOffset = entry * 4;
            if (menu[SEVEN_MENU_SELECTION] == entry) {
                if (menu[SEVEN_MENU_STATE] == 3) {
                    func_020a3bbc(3);
                } else {
                    func_020a3bbc(2);
                }
            } else {
                func_020a3bbc(1);
            }
            quad.field[QUAD_X] = (positionFx = *((s32 *)((menu + SEVEN_MENU_X_POSITIONS) + positionOffset))) >> 12;
            quad.field[QUAD_Y] = 194 - ((menu[SEVEN_MENU_VISIBLE_COUNT] - visibleRow) * SEVEN_MENU_ROW_STEP);
            func_021098ac(&quad);
            visibleRow++;
        }
    }
}

void func_0209e78c(void) {
    /* Allocate the time-travel menu's text panels and configure each panel's role. */
    u16 panelIndex;
    u8 *menu = data_021600b0;
    for (panelIndex = 0; panelIndex < TIME_MOVE_PANEL_COUNT; panelIndex++) {
        *(void **)(menu + panelIndex * 4 + TIME_MOVE_PANELS_OFFSET) = func_020a583c();
    }
    func_0209e8a4(*(void **)(menu + TIME_MOVE_PANELS_OFFSET), TIME_MOVE_BASE_TITLE);
    func_0209e8a4(*(void **)(menu + TIME_MOVE_PANELS_OFFSET + 4), TIME_MOVE_BASE_EPISODE_A);
    func_0209e8a4(*(void **)(menu + TIME_MOVE_PANELS_OFFSET + 8), TIME_MOVE_EVENT_TITLE);
    func_0209e8a4(*(void **)(menu + TIME_MOVE_PANELS_OFFSET + 12), TIME_MOVE_BASE_EPISODE_A);
    func_0209e8a4(*(void **)(menu + TIME_MOVE_PANELS_OFFSET + 16), TIME_MOVE_INFO);
    func_0209e8a4(*(void **)(menu + TIME_MOVE_PANELS_OFFSET + 20), TIME_MOVE_EVENT_TITLE);
    func_0209e8a4(*(void **)(menu + TIME_MOVE_PANELS_OFFSET + 24), TIME_MOVE_EVENT_TITLE);
    func_0209e8a4(*(void **)(menu + TIME_MOVE_PANELS_OFFSET + 28), TIME_MOVE_EVENT_TITLE);
    func_0209e8a4(*(void **)(menu + TIME_MOVE_PANELS_OFFSET + 32), TIME_MOVE_EVENT_TITLE);
    func_0209e8a4(*(void **)(menu + TIME_MOVE_PANELS_OFFSET + 36), TIME_MOVE_EVENT_TITLE);
    func_0209e8a4(*(void **)(menu + TIME_MOVE_PANELS_OFFSET + 40), TIME_MOVE_EVENT_TITLE);
    func_0209e8a4(*(void **)(menu + TIME_MOVE_PANELS_OFFSET + 44), TIME_MOVE_EVENT_TITLE);
}

void func_0209e85c(void) {
    /* Destroy and clear all thirteen text panels owned by the field UI. */
    u16 panelIndex;
    for (panelIndex = 0; panelIndex < 0xd; panelIndex++) {
        func_020a5858(*(void **)(data_021600b0 + panelIndex * 4 + 0xe4));
        *(u32 *)(data_021600b0 + panelIndex * 4 + 0xe4) = 0;
    }
}

/* Create the requested TimeMove information panel and position its texture, enabling description scrolling. */
void func_0209e8a4(void *panel,u32 mode) {
s32 panelDepth=0x2d0000, zero=0;
u8 *panelBytes=panel;
s32 one=1;
switch(mode) {
case TIME_MOVE_INFO:
*(void **)(panelBytes+TIME_MOVE_PANEL_WIDGET)=func_020a8604(3,one);
func_020a8810(*(void **)(panelBytes+TIME_MOVE_PANEL_WIDGET),one);
*(void **)panelBytes=func_020a94b8(data_02148964);
*(s32*)(*(u8 **)(panelBytes+TIME_MOVE_PANEL_WIDGET)+UI_TEXTURE_POSITION_X)=zero;
*(s32*)(*(u8 **)(panelBytes+TIME_MOVE_PANEL_WIDGET)+UI_TEXTURE_POSITION_Y)=zero;
*(s32*)(*(u8 **)(panelBytes+TIME_MOVE_PANEL_WIDGET)+UI_TEXTURE_POSITION_Z)=0x2bc000;
break;
case TIME_MOVE_BASE_TITLE:
*(void **)(panelBytes+TIME_MOVE_PANEL_WIDGET)=func_020a84b8(4,one);
func_020a8810(*(void **)(panelBytes+TIME_MOVE_PANEL_WIDGET),one);
*(void **)panelBytes=func_020a94b8(data_02148978);
*(s32*)(*(u8 **)(panelBytes+TIME_MOVE_PANEL_WIDGET)+UI_TEXTURE_POSITION_X)=zero;
*(s32*)(*(u8 **)(panelBytes+TIME_MOVE_PANEL_WIDGET)+UI_TEXTURE_POSITION_Y)=zero;
*(s32*)(*(u8 **)(panelBytes+TIME_MOVE_PANEL_WIDGET)+UI_TEXTURE_POSITION_Z)=panelDepth;
break;
case TIME_MOVE_BASE_EPISODE_A:
*(void **)(panelBytes+TIME_MOVE_PANEL_WIDGET)=func_020a84b8(5,3);
func_020a8810(*(void **)(panelBytes+TIME_MOVE_PANEL_WIDGET),one);
*(void **)panelBytes=func_020a94b8(data_02148994);
*(s32*)(*(u8 **)(panelBytes+TIME_MOVE_PANEL_WIDGET)+UI_TEXTURE_POSITION_X)=zero;
*(s32*)(*(u8 **)(panelBytes+TIME_MOVE_PANEL_WIDGET)+UI_TEXTURE_POSITION_Y)=zero;
*(s32*)(*(u8 **)(panelBytes+TIME_MOVE_PANEL_WIDGET)+UI_TEXTURE_POSITION_Z)=panelDepth;
break;
case TIME_MOVE_BASE_EPISODE_B:
*(void **)(panelBytes+TIME_MOVE_PANEL_WIDGET)=func_020a84b8(5,3);
func_020a8810(*(void **)(panelBytes+TIME_MOVE_PANEL_WIDGET),one);
*(void **)panelBytes=func_020a94b8(data_021489ac);
*(s32*)(*(u8 **)(panelBytes+TIME_MOVE_PANEL_WIDGET)+UI_TEXTURE_POSITION_X)=zero;
*(s32*)(*(u8 **)(panelBytes+TIME_MOVE_PANEL_WIDGET)+UI_TEXTURE_POSITION_Y)=zero;
*(s32*)(*(u8 **)(panelBytes+TIME_MOVE_PANEL_WIDGET)+UI_TEXTURE_POSITION_Z)=panelDepth;
break;
case TIME_MOVE_EVENT_TITLE:
*(void **)(panelBytes+TIME_MOVE_PANEL_WIDGET)=func_020a84b8(4,one);
func_020a8810(*(void **)(panelBytes+TIME_MOVE_PANEL_WIDGET),one);
*(void **)panelBytes=func_020a94b8(data_021489c4);
*(s32*)(*(u8 **)(panelBytes+TIME_MOVE_PANEL_WIDGET)+UI_TEXTURE_POSITION_X)=zero;
*(s32*)(*(u8 **)(panelBytes+TIME_MOVE_PANEL_WIDGET)+UI_TEXTURE_POSITION_Y)=zero;
*(s32*)(*(u8 **)(panelBytes+TIME_MOVE_PANEL_WIDGET)+UI_TEXTURE_POSITION_Z)=panelDepth;
break;
case TIME_MOVE_DESCRIPTION:
*(void **)(panelBytes+TIME_MOVE_PANEL_WIDGET)=func_020a8604(5,3);
func_020a9830(panelBytes+TIME_MOVE_PANEL_SCROLL_TASK,panelBytes+TIME_MOVE_PANEL_SCROLL_DATA,240,64,zero,zero);
func_020a8810(*(void **)(panelBytes+TIME_MOVE_PANEL_WIDGET),7);
*(void **)panelBytes=func_020a94b8(data_021489e0);
func_020a9610(panelBytes+TIME_MOVE_PANEL_SCROLL_DATA,*(void **)panelBytes,4,*(void **)(panelBytes+TIME_MOVE_PANEL_WIDGET),zero,zero);
*(s32*)(*(u8 **)(panelBytes+TIME_MOVE_PANEL_WIDGET)+UI_TEXTURE_POSITION_X)=0x1a000;
*(s32*)(*(u8 **)(panelBytes+TIME_MOVE_PANEL_WIDGET)+UI_TEXTURE_POSITION_Y)=0x14000;
*(s32*)(*(u8 **)(panelBytes+TIME_MOVE_PANEL_WIDGET)+UI_TEXTURE_POSITION_Z)=panelDepth;
*(u16*)(panelBytes+TIME_MOVE_PANEL_FLAGS)|=1;
break;
}
}

extern void func_0203bc34(void *, void *, void *, s32, s32, s32);
extern void func_0203bcf8(void *, void *, void *, s32, s32, s32, s32, s32);
extern void func_020a899c(void *);
/* Render menu text with the requested alignment, upload it, and position its surface. */
void func_0209eae0(u32 textSurface, u32 x, u32 y, u32 z, u32 text, u32 alignment) {
    u8 *surface = (u8 *)textSurface;
    u8 *texture = *(u8 **)(surface + 4);
    u8 *font = *(u8 **)(surface + 0);

    ((void (*)(void *))*(void **)(texture + 4))(texture);

    if (alignment == 0) {
        func_0203bc34(font, texture, (void *)text, 0, 0, 0);
    } else if (alignment == 1) {
        func_0203bc34(font, texture, (void *)text, 0x40, 0, 1);
    } else if (alignment == 2) {
        func_0203bc34(font, texture, (void *)text, 0x71, 0, 2);
    } else if (alignment == 3) {
        func_0203bcf8(font, texture, (void *)text, 0, 0, 0x100, 0x40, 0xe);
    }

    func_020a899c(texture);
    *(u32 *)(texture + 0x44) = x << 12;
    *(u32 *)(texture + 0x48) = y << 12;
    *(u32 *)(texture + 0x4c) = z << 12;
}

void func_0209ed34(u32 arg0, u32 arg1);
void func_0209ebec(u32 topText, u32 secondText, u32 bodyText, s32 footerLineCount, u16 footerText) {
    /* Populate four text panels, hiding the optional footer when no text is supplied. */
    u8 *screenState = data_021600b0;

    func_0209eae0(*(u32 *)(screenState + 0xe4), 0x40, 0xb, 0x69, topText, 1);
    func_0209eae0(*(u32 *)(screenState + 0xec), 0x40, 0x21, 0x69, secondText, 1);
    func_0209eae0(*(u32 *)(screenState + 0xe8), 0x17, 0x3c, 0x69, bodyText, 3);
    if (footerText != 0) {
        func_0209eae0(*(u32 *)(screenState + 0xf0), 0x17, (s16)(0x74 - footerLineCount * 0xe), 0x69, footerText, 3);
    } else {
        func_020a5ce4(*(void **)(screenState + 0xf0));
    }
    func_0209ed34(0, 0x1a);
    func_0209ed34(1, 0x1e);
    func_0209ed34(2, 0x1a);
    if (footerText != 0) {
        func_0209ed34(3, 0x1e);
    }
}

void func_0209ed00(void) {
    /* Refresh the four text panels owned by this screen. */
    u8 *screenState = data_021600b0;
    func_020a5ce4(*(void **)(screenState + 0xe4));
    func_020a5ce4(*(void **)(screenState + 0xe8));
    func_020a5ce4(*(void **)(screenState + 0xec));
    func_020a5ce4(*(void **)(screenState + 0xf0));
}

void func_0209ed34(u32 panelIndex, u32 paletteIndex) {
    /* Select the palette used by a menu text panel's texture surface. */
    u8 *panelSlot = data_021600b0 + panelIndex * 4;
    func_020a8810(*(void **)(*(void **)(panelSlot + MENU_TEXT_PANEL_POINTERS) + MENU_TEXT_PANEL_TEXTURE), paletteIndex);
}

void func_0209ed58(s32 x, s32 y)
{
    /* Draw the flipped menu panel and the selected entry's banner. */
    TexturedQuadHalfwordPair panelRect[QUAD_TEMPLATE_PAIR_COUNT];
    u32 pairsRemaining = QUAD_TEMPLATE_PAIR_COUNT;
    u16 firstHalfword;
    TexturedQuadHalfwordPair *destination = panelRect;
    TexturedQuadHalfwordPair *source = (TexturedQuadHalfwordPair *)data_02142c40;
    do
    {
        firstHalfword = source->first;
        destination->second = source->second;
        destination->first = firstHalfword;
        source++;
        destination++;
    }
    while ((--pairsRemaining) != 0);
    func_0209f1c4(MENU_PANEL_FLIPPED, MENU_BANNER_PANEL_DEPTH, x, y, panelRect, MENU_PANEL_FULL_BRIGHTNESS);
    func_020a0fd4(x, y);
}

void func_0209edc8(s32 x, s32 y)
{
  /* Draw the menu panel followed by the scrolled map and its selected entry. */
  u8 *menuState = data_021600b0;
  Unk_02142c40 panelRect[5];
  u32 pairsRemaining = 5;
  u16 firstHalfword;
  Unk_02142c40 *destination = panelRect;
  Unk_02142c40 *source = data_02142bf0;
  if ((menuState && menuState) && menuState)
  {
  }
  do
  {
    firstHalfword = source->f0;
    destination->f2 = source->f2;
    destination->f0 = firstHalfword;
    source++;
    destination++;
  }
  while ((--pairsRemaining) != 0);
  func_0209f1c4(1, 0xa, x, y, panelRect, 0x1f);
  func_0209f684(0, *((Unk_0209edc8_vec *) (menuState + 0x1e0)), *((s16 *) (menuState + 0x1ea)));
}

