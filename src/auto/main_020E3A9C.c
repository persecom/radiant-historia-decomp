/* 11 functions from 0x020E3A9C to 0x020E4A78 (main), found by ds-decomp. */
#include "common.h"
typedef struct { u8 flags, unk1; s8 row, col; u8 pad[5]; u8 side; u8 pad2[10]; u8 active; } TargetState;
static inline void SetTargetPosition(TargetState *dst, s8 row, s8 col, u8 side) { dst->col=col; dst->row=row; dst->side=side; }
extern u8 *data_02160a6c;
void func_0202e568(u16);
void func_0202e5d8(u16);
u8 *func_020de810(void);
u8 *func_020de844(int);
u8 *func_0202c920(u8);
void func_0202eac4(int,u16);
void func_020e4c80(void *,u16);

void func_021098ac(void *);
s32 func_020df38c(s32, s32);
void func_020a3bbc(s32);

#include "textured_quad.h"
typedef TexturedQuadCommand UnkBuf10_020e3f30;

typedef struct {
    s16 data[30];
} UnkBuf30_020e3f30;

extern const UnkBuf10_020e3f30 data_021449e8;
extern const UnkBuf10_020e3f30 data_02144a10;
extern u8 *data_02160204;
extern const UnkBuf10_020e3f30 data_021449d4;
extern u8 *data_02160a74;
extern const UnkBuf10_020e3f30 data_021449fc;
extern const UnkBuf30_020e3f30 data_02144a24;
/* Draw battle command rows with disabled and pressed-selection overlays. */
void func_020e3a9c(void) {
    TexturedQuadCommand quad;
    s16 selectedRowY;
    int pressedOffset;
    u16 row;
    quad=data_02144a10;
    pressedOffset=0;
    func_020a3bbc(0x49);
    quad.data[QUAD_SOURCE_X]=0;
    quad.data[QUAD_SOURCE_WIDTH]=BATTLE_COMMAND_ROW_WIDTH;
    quad.data[QUAD_SOURCE_HEIGHT]=BATTLE_COMMAND_ROW_HEIGHT;
    quad.data[QUAD_WIDTH]=BATTLE_COMMAND_ROW_WIDTH;
    quad.data[QUAD_HEIGHT]=BATTLE_COMMAND_ROW_HEIGHT;
    quad.data[QUAD_X]=4;
    quad.data[QUAD_Z]=0x2c6;
    if(data_02160204[0x11c]==1) {
        for(row=0;row<7;row++) {
            if(*(s16*)(data_02160a74+0xbc)!=row) {
                quad.data[QUAD_SOURCE_Y]=row*BATTLE_COMMAND_ROW_HEIGHT;
                quad.data[QUAD_Y]=row*BATTLE_COMMAND_ROW_HEIGHT+4;
                func_021098ac(quad.data);
            }
        }
    } else if(data_02160204[0x11c]==0) {
        for(row=0;row<6;row++) {
            if(*(s16*)(data_02160a74+0xbc)!=row) {
                quad.data[QUAD_SOURCE_Y]=row*BATTLE_COMMAND_ROW_HEIGHT;
                quad.data[QUAD_Y]=row*BATTLE_COMMAND_ROW_HEIGHT+4;
                func_021098ac(quad.data);
            }
        }
    }
    selectedRowY=*(s16*)(data_02160a74+0xbc)*BATTLE_COMMAND_ROW_HEIGHT;
    func_020a3bbc(0x4b);
    quad.data[QUAD_SOURCE_X]=0;
    quad.data[QUAD_SOURCE_WIDTH]=BATTLE_COMMAND_ROW_WIDTH;
    quad.data[QUAD_SOURCE_HEIGHT]=BATTLE_COMMAND_ROW_HEIGHT;
    quad.data[QUAD_WIDTH]=BATTLE_COMMAND_ROW_WIDTH;
    quad.data[QUAD_HEIGHT]=BATTLE_COMMAND_ROW_HEIGHT;
    quad.data[QUAD_X]=4;
    quad.data[QUAD_Z]=0x2c7;
    if(data_02160204[0x11c]==1) {
        for(row=0;row<7;row++) {
            if(!(*(u16*)(data_02160a74+0x1b0)&(1<<row))) {
                quad.data[QUAD_SOURCE_Y]=row*BATTLE_COMMAND_ROW_HEIGHT;
                quad.data[QUAD_Y]=row*BATTLE_COMMAND_ROW_HEIGHT+4;
                func_021098ac(quad.data);
            }
        }
    } else if(data_02160204[0x11c]==0) {
        for(row=0;row<6;row++) {
            if(!(*(u16*)(data_02160a74+0x1b0)&(1<<row))) {
                quad.data[QUAD_SOURCE_Y]=row*BATTLE_COMMAND_ROW_HEIGHT;
                quad.data[QUAD_Y]=row*BATTLE_COMMAND_ROW_HEIGHT+4;
                func_021098ac(quad.data);
            }
        }
    }
    if(func_020df38c(3,0x20000))
    pressedOffset=1;
    if(!(*(u16*)(data_02160a74+0x1b0)&(1<<*(s16*)(data_02160a74+0xbc)))) {
        func_020a3bbc(0x4c);
        quad.data[QUAD_SOURCE_X]=0;
        quad.data[QUAD_SOURCE_Y]=selectedRowY;
        quad.data[QUAD_SOURCE_WIDTH]=BATTLE_COMMAND_ROW_WIDTH;
        quad.data[QUAD_SOURCE_HEIGHT]=BATTLE_COMMAND_ROW_HEIGHT;
        quad.data[QUAD_WIDTH]=BATTLE_COMMAND_ROW_WIDTH;
        quad.data[QUAD_HEIGHT]=BATTLE_COMMAND_ROW_HEIGHT;
        quad.data[QUAD_X]=pressedOffset+4;
        quad.data[QUAD_Y]=pressedOffset+(*(s16*)(data_02160a74+0xbc)*BATTLE_COMMAND_ROW_HEIGHT+4);
        quad.data[QUAD_Z]=0x2c8;
        func_021098ac(quad.data);
    } else {
        func_020a3bbc(0x4a);
        quad.data[QUAD_SOURCE_X]=0;
        quad.data[QUAD_SOURCE_Y]=selectedRowY;
        quad.data[QUAD_SOURCE_WIDTH]=BATTLE_COMMAND_ROW_WIDTH;
        quad.data[QUAD_SOURCE_HEIGHT]=BATTLE_COMMAND_ROW_HEIGHT;
        quad.data[QUAD_WIDTH]=BATTLE_COMMAND_ROW_WIDTH;
        quad.data[QUAD_HEIGHT]=BATTLE_COMMAND_ROW_HEIGHT;
        quad.data[QUAD_X]=pressedOffset+4;
        quad.data[QUAD_Y]=pressedOffset+(*(s16*)(data_02160a74+0xbc)*BATTLE_COMMAND_ROW_HEIGHT+4);
        quad.data[QUAD_Z]=0x2c8;
        func_021098ac(quad.data);
    }
}

void func_020e3db4(u16 *quad, s32 x, s32 y) {
    /* Draw adjoining 125-pixel and 24-pixel battle UI strips. */
    quad[QUAD_SOURCE_X] = 0;
    quad[QUAD_SOURCE_Y] = 0;
    quad[QUAD_SOURCE_WIDTH] = 0x7d;
    quad[QUAD_SOURCE_HEIGHT] = 0xf;
    quad[QUAD_WIDTH] = 0x7d;
    quad[QUAD_HEIGHT] = 0xf;
    quad[QUAD_X] = x;
    quad[QUAD_Y] = y;
    func_021098ac(quad);

    quad[QUAD_SOURCE_X] = 0x68;
    quad[QUAD_SOURCE_Y] = 0;
    quad[QUAD_SOURCE_WIDTH] = 0x18;
    quad[QUAD_SOURCE_HEIGHT] = 0xf;
    quad[QUAD_WIDTH] = 0x18;
    quad[QUAD_HEIGHT] = 0xf;
    quad[QUAD_X] = x + 0x7d;
    quad[QUAD_Y] = y;
    func_021098ac(quad);
}

void func_020e3e2c(s16 rightX, s16 y, s32 value) {
    /* Draw the two least significant decimal digits, placing tens to the left of units. */
    TexturedQuadCommand quad;
    s16 digitIndex;

    quad = data_021449fc;
    quad.data[QUAD_Z] = 0x2cb;
    quad.data[QUAD_SOURCE_Y] = 0;
    quad.data[QUAD_SOURCE_WIDTH] = 7;
    quad.data[QUAD_WIDTH] = 7;
    quad.data[QUAD_SOURCE_HEIGHT] = 8;
    quad.data[QUAD_HEIGHT] = 8;

    for (digitIndex = 0; digitIndex < 2; digitIndex++) {
        if (digitIndex == 0) {
            quad.data[QUAD_SOURCE_X] = (value % 10) * 7;
        } else if (digitIndex == 1) {
            quad.data[QUAD_SOURCE_X] = ((value / 10) % 10) * 7;
        }
        quad.data[QUAD_X] = rightX - digitIndex * 7;
        quad.data[QUAD_Y] = y;
        func_021098ac(quad.data);
    }
}

void func_020e3f30(s32 xOffset, s32 yOffset, s32 depth) {
    /* Draw a three-piece textured strip translated to the requested position and depth. */
    TexturedQuadCommand quad;
    UnkBuf30_020e3f30 templates;
    s16 pieceIndex;
    quad = data_021449e8;
    templates = data_02144a24;
    func_020a3bbc(0x21);
    quad.data[QUAD_Z] = depth;
    for (pieceIndex = 0; pieceIndex < 3; pieceIndex++) {
        s16 templateOffset = pieceIndex * 10;
        quad.data[QUAD_SOURCE_X] = templates.data[templateOffset + QUAD_SOURCE_X];
        quad.data[QUAD_SOURCE_Y] = templates.data[templateOffset + QUAD_SOURCE_Y];
        quad.data[QUAD_SOURCE_WIDTH] = templates.data[templateOffset + QUAD_SOURCE_WIDTH];
        quad.data[QUAD_SOURCE_HEIGHT] = templates.data[templateOffset + QUAD_SOURCE_HEIGHT];
        quad.data[QUAD_X] = xOffset + templates.data[templateOffset + QUAD_X];
        quad.data[QUAD_Y] = yOffset + templates.data[templateOffset + QUAD_Y];
        quad.data[QUAD_WIDTH] = templates.data[templateOffset + QUAD_WIDTH];
        quad.data[QUAD_HEIGHT] = templates.data[templateOffset + QUAD_HEIGHT];
        func_021098ac(quad.data);
    }
}

/* Draw a battle input indicator at its fixed slot, offsetting the pressed image by one pixel. */
void func_020e4028(u16 *quad, s32 pressed, s32 depth, s32 slot) {
    s32 pressedOffset = 0;
    if (pressed == 1) {
        func_020a3bbc(0x15);
        pressedOffset = 1;
    } else if (pressed == 0) {
        func_020a3bbc(0x14);
    }
    quad[QUAD_SOURCE_X] = 0;
    quad[QUAD_SOURCE_Y] = 0;
    quad[QUAD_SOURCE_WIDTH] = 0x14;
    quad[QUAD_SOURCE_HEIGHT] = 0x14;
    if (slot == 0) {
        quad[QUAD_X] = pressedOffset + 0x47;
        quad[QUAD_Y] = pressedOffset + 1;
    } else if (slot == 1) {
        quad[QUAD_X] = pressedOffset + 4;
        quad[QUAD_Y] = pressedOffset + 0x82;
    } else if (slot == 2) {
        quad[QUAD_X] = pressedOffset + 4;
        quad[QUAD_Y] = pressedOffset + 0x83;
    } else if (slot == 3) {
        quad[QUAD_X] = pressedOffset + 4;
        quad[QUAD_Y] = pressedOffset + 0x17;
    } else if (slot == 4) {
        quad[QUAD_X] = pressedOffset + 4;
        quad[QUAD_Y] = pressedOffset + 0x80;
    }
    quad[QUAD_Z] = depth;
    quad[QUAD_WIDTH] = 0x14;
    quad[QUAD_HEIGHT] = 0x14;
    func_021098ac(quad);
}

void func_020e410c(u16 *quad, s32 depth, s32 disabled) {
    /* Draw a battle button with disabled or pressed texture and a one-pixel pressed inset. */
    s32 pressedOffset = 0;
    if (disabled == 0) {
        if (func_020df38c(3, 2) != 0) {
            func_020a3bbc(0x77);
            pressedOffset = 1;
        } else {
            func_020a3bbc(0x76);
        }
    } else {
        func_020a3bbc(0x78);
    }
    quad[QUAD_SOURCE_X] = 0;
    quad[QUAD_SOURCE_Y] = 0;
    quad[QUAD_SOURCE_WIDTH] = 0x54;
    quad[QUAD_SOURCE_HEIGHT] = 0xe;
    quad[QUAD_WIDTH] = 0x54;
    quad[QUAD_HEIGHT] = 0xe;
    quad[QUAD_X] = pressedOffset + 0x76;
    quad[QUAD_Y] = pressedOffset + 4;
    quad[QUAD_Z] = depth;
    func_021098ac(quad);
}

/* Draw the battle corner indicator using the variant selected by battle flags. */
void func_020e419c(u16 *quad, s32 depth) {
    s32 variantOffset;
    if (func_020df38c(3, BATTLE_CORNER_VARIANT_FLAG) != 0) {
        func_020a3bbc(BATTLE_CORNER_ALTERNATE_TEXTURE);
        variantOffset = 1;
    } else {
        func_020a3bbc(BATTLE_CORNER_TEXTURE);
        variantOffset = 0;
    }
    quad[QUAD_SOURCE_X] = 0;
    quad[QUAD_SOURCE_Y] = 0;
    quad[QUAD_SOURCE_WIDTH] = BATTLE_CORNER_WIDTH;
    quad[QUAD_SOURCE_HEIGHT] = BATTLE_CORNER_HEIGHT;
    quad[QUAD_WIDTH] = BATTLE_CORNER_WIDTH;
    quad[QUAD_HEIGHT] = BATTLE_CORNER_HEIGHT;
    quad[QUAD_X] = variantOffset + BATTLE_CORNER_X;
    quad[QUAD_Y] = variantOffset + BATTLE_CORNER_Y;
    quad[QUAD_Z] = depth;
    func_021098ac(quad);
}

void func_020e43e4(u16 *, s32, s32, s32);
/* Draw the selected battle command button, icon, and optional two-digit value. */
void func_020e421c(u16 *quad) {
    TexturedQuadCommand valueIcon = data_021449d4;
    s16 x = *(s16 *)(data_02160a74 + 0x140);
    s16 y = *(s16 *)(data_02160a74 + 0x142);
    s32 depth = 0x2c6;
    quad[QUAD_Z] = depth;
    *(volatile u32 *)0x40004a4 = 0x1f00c0;
    func_020a3bbc(0x4e);
    func_020e3db4(quad, x, y);
    func_020a3bbc(*(u16 *)(data_02160a74 + 0x180));
    depth++;
    func_020e43e4(quad, (s16)(x + 2), (s16)(y - 2), depth);
    if (*(s16 *)(data_02160a74 + 0xbc) == 3) {
        func_020a3bbc(0x19);
        valueIcon.data[QUAD_SOURCE_X] = 0x47;
        valueIcon.data[QUAD_SOURCE_Y] = 1;
        valueIcon.data[QUAD_SOURCE_WIDTH] = 7;
        valueIcon.data[QUAD_SOURCE_HEIGHT] = 7;
        valueIcon.data[QUAD_WIDTH] = 7;
        valueIcon.data[QUAD_HEIGHT] = 7;
        valueIcon.data[QUAD_X] = x + 0x7b;
        valueIcon.data[QUAD_Y] = y + 5;
        valueIcon.data[QUAD_Z] = depth;
        func_021098ac(&valueIcon);
        func_020e3e2c((s16)(x + 0x8a), (s16)(y + 4), *(s16 *)(data_02160a74 + 0x19a));
    } else if (*(s16 *)(data_02160a74 + 0xbc) == 1) {
        func_020a3bbc(0x19);
        valueIcon.data[QUAD_SOURCE_X] = 0x51;
        valueIcon.data[QUAD_SOURCE_Y] = 0;
        valueIcon.data[QUAD_SOURCE_WIDTH] = 12;
        valueIcon.data[QUAD_SOURCE_HEIGHT] = 8;
        valueIcon.data[QUAD_WIDTH] = 12;
        valueIcon.data[QUAD_HEIGHT] = 8;
        valueIcon.data[QUAD_X] = x + 0x76;
        valueIcon.data[QUAD_Y] = y + 4;
        valueIcon.data[QUAD_Z] = depth;
        func_021098ac(&valueIcon);
        func_020e3e2c((s16)(x + 0x8a), (s16)(y + 4), *(s16 *)(data_02160a74 + 0x19a));
    }
}

/* Draw a 16-by-16 texture quad at the requested position and depth. */
void func_020e43e4(u16 *quad, s32 x, s32 y, s32 z) {
    quad[UI_QUAD_SOURCE_X] = 0;
    quad[UI_QUAD_SOURCE_Y] = 0;
    quad[UI_QUAD_WIDTH] = 0x10;
    quad[UI_QUAD_HEIGHT] = 0x10;
    quad[UI_QUAD_TEXTURE_WIDTH] = 0x10;
    quad[UI_QUAD_TEXTURE_HEIGHT] = 0x10;
    quad[UI_QUAD_X] = x;
    quad[UI_QUAD_Y] = y;
    quad[UI_QUAD_Z] = z;
    func_021098ac(quad);
}

extern const UnkBuf10_020e3f30 data_021449ac;
/* Draw the battle command panel, including pressed button offsets and the selected label. */
void func_020e441c(void)
{
    TexturedQuadCommand quad = data_021449ac;
    s32 centerWidth;
    s32 pressedOffsetX;
    s32 pressedOffsetY;

    *(volatile u32 *)0x040004a4 = 0x1f00c0;
    if (*(u32 *)(data_02160a74 + 0x58) & 0x4000) {
        func_020e3f30(0, -6, 0x2cc);
    }

    func_020a3bbc(0x11);
    quad.data[QUAD_SOURCE_X] = 0x24;
    quad.data[QUAD_SOURCE_Y] = 0x12;
    quad.data[QUAD_SOURCE_WIDTH] = 0x11;
    quad.data[QUAD_SOURCE_HEIGHT] = 0x11;
    quad.data[QUAD_WIDTH] = 0x11;
    quad.data[QUAD_HEIGHT] = 0x11;
    quad.data[QUAD_X] = 4;
    quad.data[QUAD_Y] = 3;
    func_021098ac(&quad);

    if (func_020df38c(3, 0x80000) != 0) {
        func_020a3bbc(0x4e);
        pressedOffsetX = 1;
    } else {
        func_020a3bbc(0x4d);
        pressedOffsetX = 0;
    }
    func_020e3db4((u16 *)&quad, (s16)(pressedOffsetX + 0xb), (s16)(pressedOffsetX + 0x2f));

    if (func_020df38c(3, 0x80000) != 0) {
        func_020a3bbc(0x6a);
        pressedOffsetX = 1;
    } else {
        func_020a3bbc(0x69);
        pressedOffsetX = 0;
    }
    quad.data[QUAD_SOURCE_X] = 0;
    quad.data[QUAD_SOURCE_Y] = 1;
    quad.data[QUAD_SOURCE_WIDTH] = 9;
    quad.data[QUAD_SOURCE_HEIGHT] = 5;
    quad.data[QUAD_WIDTH] = 9;
    quad.data[QUAD_HEIGHT] = 5;
    quad.data[QUAD_X] = pressedOffsetX + 0x53;
    quad.data[QUAD_Y] = pressedOffsetX + 0x35;
    func_021098ac(&quad);

    pressedOffsetX = 0;
    if (func_020df38c(3, 0x200000) != 0) {
        func_020a3bbc(0x4e);
        pressedOffsetX = 1;
        pressedOffsetY = 1;
    } else {
        func_020a3bbc(0x4d);
        pressedOffsetY = 0;
    }
    func_020e3db4((u16 *)&quad, (s16)(pressedOffsetX + 0xb), (s16)(pressedOffsetY + 0x53));

    if (func_020df38c(3, 0x200000) != 0) {
        func_020a3bbc(0x6a);
        pressedOffsetX = 1;
    } else {
        func_020a3bbc(0x69);
        pressedOffsetX = 0;
    }
    quad.data[QUAD_SOURCE_X] = 0;
    quad.data[QUAD_SOURCE_Y] = 0xa;
    quad.data[QUAD_SOURCE_WIDTH] = 9;
    quad.data[QUAD_SOURCE_HEIGHT] = 5;
    quad.data[QUAD_WIDTH] = 9;
    quad.data[QUAD_HEIGHT] = 5;
    quad.data[QUAD_X] = pressedOffsetX + 0x53;
    quad.data[QUAD_Y] = pressedOffsetX + 0x59;
    func_021098ac(&quad);

    pressedOffsetX = 0;
    if (func_020df38c(3, 0x100000) != 0) {
        func_020a3bbc(0x4e);
        pressedOffsetX = 1;
    } else {
        func_020a3bbc(0x4d);
    }
    if (data_02160a74[0x1c3] == 1) {
        func_020a3bbc(0x4f);
    }
    func_020e3db4((u16 *)&quad, (s16)(pressedOffsetX + 0xb), (s16)(pressedOffsetX + 0x41));

    func_020a3bbc(0x51);
    quad.data[QUAD_SOURCE_X] = 0;
    quad.data[QUAD_SOURCE_Y] = 0;
    quad.data[QUAD_SOURCE_WIDTH] = 7;
    quad.data[QUAD_SOURCE_HEIGHT] = 0x11;
    quad.data[QUAD_WIDTH] = 7;
    quad.data[QUAD_HEIGHT] = 0x11;
    quad.data[QUAD_X] = 0x18;
    quad.data[QUAD_Y] = 4;
    func_021098ac(&quad);

    quad.data[QUAD_SOURCE_X] = 0xd;
    quad.data[QUAD_SOURCE_Y] = 0;
    quad.data[QUAD_SOURCE_WIDTH] = 1;
    if (data_02160a74[0x1cd] == 1) {
        centerWidth = 0x29;
    } else if (data_02160a74[0x1cd] == 0) {
        centerWidth = 0x3d;
    }
    quad.data[QUAD_WIDTH] = centerWidth;
    quad.data[QUAD_HEIGHT] = 0x11;
    quad.data[QUAD_X] = 0x1f;
    func_021098ac(&quad);

    quad.data[QUAD_SOURCE_X] = 0x1e;
    quad.data[QUAD_SOURCE_Y] = 0;
    quad.data[QUAD_SOURCE_WIDTH] = 2;
    quad.data[QUAD_WIDTH] = 2;
    quad.data[QUAD_HEIGHT] = 0x11;
    quad.data[QUAD_X] = centerWidth + 0x1f;
    func_021098ac(&quad);

    func_020a3bbc(0x52);
    quad.data[QUAD_SOURCE_X] = 0;
    quad.data[QUAD_SOURCE_Y] = *(s16 *)(data_02160a74 + 0xbc) * 0xd;
    quad.data[QUAD_SOURCE_WIDTH] = 0x40;
    quad.data[QUAD_SOURCE_HEIGHT] = 0xd;
    quad.data[QUAD_WIDTH] = 0x40;
    quad.data[QUAD_HEIGHT] = 0xd;
    quad.data[QUAD_X] = 0x1f;
    quad.data[QUAD_Y] = 6;
    func_021098ac(&quad);
}

#pragma push
#pragma opt_propagation off
void func_020e47cc(TargetState *target,u8 *action) {
    /* Initialize the target cursor and actor highlights for the selected action. */
    u8 *actionData=*(u8 **)(action+8);
    u8 partyIndex=0;
    TargetState *cursor=target;
    cursor->flags=0;
    cursor->active=0;
    if(actionData[6]==7 || actionData[6]==12){
        switch(actionData[7]){
            case 1:case 2:case 3:case 4:
            cursor->flags |= TARGET_GROUP_SELECTION;
            cursor->col=0;
            cursor->row=0;
            cursor->side = TARGET_GRID_SIDE;
            func_0202e568(*(u16 *)(actionData+0x38));
            return;
            case 5:case 6:case 9:case 11:
            cursor->flags |= TARGET_GROUP_SELECTION;
            cursor->col=0;
            cursor->row=0;
            cursor->side = TARGET_PARTY_SIDE;
            cursor->active=1;
            if(actionData[6]==12)func_0202e5d8(0xe00);
            else func_0202e5d8(*(u16 *)(actionData+0x38));
            return;
        }
    }
    else{
        switch(actionData[7]){
            case 1:case 2:case 3:case 4:case 8: {
                u8 *actor=func_020de810();
                if(!actor)return;
                actor=*(u8 **)(actor+0x128);
                if(actor){
                    s32 cellIndex=**(s8 **)(actor+0x54);
                    cursor->col=2-cellIndex%3;
                    cursor->row=2-(cellIndex/3)%3;
                    cursor->side=partyIndex;
                }
                if(actionData[7]==8)cursor->flags |= TARGET_SPECIAL_SELECTION;
                func_020e4c80(actionData,(u16)((2-(s8)cursor->row)*3+(2-(s8)cursor->col)));
                break;
            }
            case 5:case 6:case 9:case 11: {
                u8 *actor;
                do {
                    actor=func_0202c920(partyIndex+9);
                    if(actor){
                        actor=*(u8 **)(actor+0x128);
                        cursor->col=**(s8 **)(actor+0x54)-9;
                        cursor->row=3;
                        cursor->side = TARGET_PARTY_SIDE;
                        break;
                    }
                }
                while(++partyIndex<3);
                actor=*(u8 **)(data_02160a6c+0xac);
                while(actor){
                    actor[0x192]=0;
                    *(u32 *)(actor+0x80)&=~0x1000;
                    func_0202eac4(1,*(u16 *)(actor+0x8e));
                    actor=*(u8 **)(actor+0x16c);
                }
                func_020e4c80(actionData,(u16)((s8)cursor->col+9));
                break;
            }
            case 7: {
                u8 *actor=func_020de844(partyIndex);
                if(!actor)return;
                actor=*(u8 **)(actor+0x128);
                cursor->col=**(s8 **)(actor+0x54)-8;
                cursor->row=3;
                cursor->side = TARGET_OTHER_SIDE;
                break;
            }
        }
    }
}
#pragma pop
