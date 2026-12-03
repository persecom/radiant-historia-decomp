/* 4 functions from 0x0208E000 to 0x0208EEF4 (main), found by ds-decomp. */
#include "common.h"
#include "ui_sprite_node.h"
extern u8 *data_0216010c;
void func_0209250c(s16,s32,s16,s16,s16,s16,s16,s16,s16,s16,s16,s16,s16);
void func_020a8810(void *,s32);
u32 func_02085110(u32);
void func_020895a0(s32,s32,s32,s32,s32,s32,s32,s32,s32);
void func_0208d5c0(u8,s16,s16,s32);

typedef struct { s16 f0, f1, f2, f3, f4, f5, f6, f7, f8, f9; } Unk10;
extern const Unk10 data_02141148, data_02141134;
extern const Unk10 data_0214101c,data_021410f8,data_021410e4;
typedef struct { s32 data[4]; } Styles_0208e864;
typedef struct { u8 data[0x50]; } Entry_0208e1cc;
extern const Styles_0208e864 data_02140ef8;
extern s32 func_02087754(u8);
extern void func_0208db04(u16,s32,s16,s16,s16,s16,s16,s16);
extern void func_020922f8(s32,s32,s32,s32,s16,s16,s16,s16,s16,s16,s16,s16,s16);
void func_020a3bbc(s32);
void func_021098ac(void *);

void func_0208e000(u32 labelId, s16 x, s16 y, s16 width, s16 depth) {
 /* Draw a stretched three-piece background with the selected texture label. */
 Unk10 background = data_02141148;
 Unk10 label = data_02141134;
 func_020a3bbc(0x45);
 background.f7=depth;
 background.f1=0;
 background.f2=0;
 background.f3=background.f8=15;
 background.f5=x;
 background.f6=y;
 func_021098ac(&background);
 background.f1=1;
 background.f2=0;
 background.f3=4;
 background.f8=width-16;
 background.f5=x+15;
 background.f6=y;
 func_021098ac(&background);
 background.f1=15;
 background.f2=0;
 background.f3=background.f8=1;
 background.f5=x+width-1;
 background.f6=y;
 func_021098ac(&background);
 func_020a3bbc(0x44);
 label.f6=y+2;
 label.f5=x+4;
 label.f7=depth+1;
 switch(labelId) {
 case 0:
 label.f1=0;label.f2=0;label.f8=32;label.f3=32;label.f9=13;label.f4=label.f9;
 break;
 case 1:
 label.f1=32;label.f2=0;label.f8=32;label.f3=32;label.f9=13;label.f4=label.f9;
 break;
 case 2:
 label.f1=0;label.f2=13;label.f8=32;label.f3=32;label.f9=13;label.f4=label.f9;
 break;
 case 3:
 label.f1=0;label.f2=26;label.f8=51;label.f3=51;label.f9=13;label.f4=label.f9;
 break;
 case 4:
 label.f1=0;label.f2=39;label.f8=40;label.f3=40;label.f9=13;label.f4=label.f9;
 break;
 }
 func_021098ac(&label);
}

extern void func_020a994c(void *);
extern void func_0208da7c(s16, s32, s16, s16, s16, s16, s16);
extern void func_020a30c4(u16);
extern void func_0208dcc8(s32, s32, s32, s32, s32);
extern void func_0208dea4(u32, s32, s16, s16, s16, u8);
extern const Unk10 data_02141008;
/* Draw the inventory item list (6 rows): highlight, qty digits, icon, and detail pane. */
void func_0208e1cc(u8 detail_id, u8 detail_mode) {
    typedef struct {
        u8 pad[0x5570];
        struct {
            s16 id;
            u8 cnt;
            u8 pad[97];
        } entries[1];
    } ItemListBase;
    Unk10 sprite = data_02141008;
    s16 i;
    s16 stride = 0x50;
    u8 *list_hdr;
    s32 scroll, item_id, qty;
    u8 visible;

    scroll = (u8)(data_0216010c[0x50d7] - data_0216010c[0x50d6]);
    visible = 6;
    if (*(s16 *)(data_0216010c + 0x50d4) < 6)
        visible = (u8)*(s16 *)(data_0216010c + 0x50d4);
    list_hdr = data_0216010c + 0x5000;

    for (i = 0; i < 6; i++) {
        if (visible <= i) {
            func_020a994c(((Entry_0208e1cc *)(data_0216010c + 0x74))[i].data);
            continue;
        }
        item_id = ((ItemListBase *)data_0216010c)->entries[scroll + i].id;
        qty = ((ItemListBase *)data_0216010c)->entries[scroll + i].cnt;
        if (i == list_hdr[0xd6]) {
            func_0209250c(0x30, 1, 10, (s16)(i * 19 + 53), 156, 18, 8, 16, 4, 2, 4, 4, 177);
            func_020a8810(*(void **)(((Entry_0208e1cc *)data_0216010c)[i].data + 0x70), 19);
            if (qty >= 10) {
                func_0208da7c(0x3e, (qty / 10) & 0xff, 0x92, (s16)(i * 19 + 56), 8, 10, 179);
                func_0208da7c(0x3e, (qty % 10) & 0xff, 0x9a, (s16)(i * 19 + 56), 8, 10, 179);
            } else {
                func_0208da7c(0x3e, qty & 0xff, 0x96, (s16)(i * 19 + 56), 8, 10, 179);
            }
            func_0208da7c(0x3e, 10, 0x86, (s16)(i * 19 + 56), 8, 10, 179);
        } else {
            func_0209250c(0x2f, 1, 10, (s16)(i * 19 + 53), 156, 18, 8, 16, 4, 2, 4, 4, 177);
            func_020a8810(*(void **)(((Entry_0208e1cc *)data_0216010c)[i].data + 0x70), 20);
            if (qty >= 10) {
                func_0208da7c(0x3d, (qty / 10) & 0xff, 0x92, (s16)(i * 19 + 56), 8, 10, 179);
                func_0208da7c(0x3d, (qty % 10) & 0xff, 0x9a, (s16)(i * 19 + 56), 8, 10, 179);
            } else {
                func_0208da7c(0x3d, qty & 0xff, 0x96, (s16)(i * 19 + 56), 8, 10, 179);
            }
            func_0208da7c(0x3d, 10, 0x86, (s16)(i * 19 + 56), 8, 10, 179);
        }
        {
            u16 item = (u16)item_id;
            func_020895a0((u16)i, 0x1e000, (i * 19 + 55) << 12, 0x5a, 0, item, 0, 0, 0);
            sprite.f5 = 11;
            sprite.f6 = (s16)(i * 19 + 53);
            sprite.f7 = 179;
            func_020a30c4(item);
        }
        func_021098ac(&sprite);
    }

    func_0208dcc8(0xaa, 0x35, 0x4e, 0xb1, scroll);
    if (detail_id == 10)
        return;
    if (*(s16 *)(data_0216010c + 0x50d4) < 1)
        return;
    {
        s32 flags = *(s16 *)(data_0216010c + 0x5382);
        if ((flags & 2) || (flags & 4)) {
            func_0208dea4(detail_id, detail_mode, 0xc5, 0x89, 0x8e, 1);
        } else {
            func_0208dea4(detail_id, detail_mode, 0xc5, 0x89, 0x8e, 0);
        }
    }
}

/* Draw party rows with selection backgrounds, character names, and HP/MP summaries. */
void func_0208e67c(s16 x, s16 y, s32 unused, s32 selectedRow) {
 s16 row;
 s32 rowSpacing = 19;
 for(row=0;row<data_0216010c[MENU_CHARACTER_LIST_COUNT];row++) {
 if(selectedRow == -1) {
 func_0209250c(0x30,1,x,(s16)(y+row*rowSpacing),127,17,8,16,4,2,4,4,177);
 func_020a8810(*(void **)(((u8 (*)[INVENTORY_MENU_TEXT_STRIDE])data_0216010c)[row]+INVENTORY_MENU_TEXT_OBJECTS),rowSpacing);
 } else if (row == selectedRow) {
 func_0209250c(0x30,1,x,(s16)(y+row*rowSpacing),127,17,8,16,4,2,4,4,177);
 func_020a8810(*(void **)(((u8 (*)[INVENTORY_MENU_TEXT_STRIDE])data_0216010c)[row]+INVENTORY_MENU_TEXT_OBJECTS),rowSpacing);
 } else {
 func_0209250c(0x2f,1,x,(s16)(y+row*rowSpacing),127,17,8,16,4,2,4,4,177);
 func_020a8810(*(void **)(((u8 (*)[INVENTORY_MENU_TEXT_STRIDE])data_0216010c)[row]+INVENTORY_MENU_TEXT_OBJECTS),20);
 }
 func_020895a0((u16)row,(x+4)<<12,(y+1+row*rowSpacing)<<12,90,4,(u16)(func_02085110((u8)row)+1),0,0,0);
 func_0208d5c0((u8)func_02085110((u8)(row & 0xff)),x,(s16)(y+2+row*rowSpacing),179);
 }
}

#pragma push
#pragma optimization_level 3
void func_0208e864(s16 x,s16 y,s16 z,s16 arg3,u8 arg4) {
Unk10 top=data_0214101c;
Unk10 icon=data_021410f8;
Unk10 amount=data_021410e4;
Styles_0208e864 styles=data_02140ef8;
u8 count=6;
u8 *base=data_0216010c;
s32 offset=(u8)(base[0x50d7]-base[0x50d6]);
s32 row, depth;
u8 selected;
s16 i;
if(*(s16 *)(base+0x50d4)<6) {
count=(u8)*(s16 *)(base+0x50d4);
{s32 j;for(j=count;j<6;j=(s16)(j+1)) func_020895a0((u16)j,(x+30)<<12,(y+28+j*22)<<12,90,0,0,0,0,0);}
}
for(i=0;i<count;i++) {
selected=0;
if(i==base[0x50d6]) selected=1;
selected+=func_02087754((u8)(i+offset));
func_020a8810(*(void **)(((u8 (*)[80])data_0216010c)[i]+0x70),styles.data[selected]);
row=y+26+i*22;
func_0209250c(selected+47,1,x+8,row,156,18,8,16,4,2,4,4,z);
func_020895a0((u16)i,(x+28)<<12,(y+28+i*22)<<12,90,0,*(u16 *)(data_0216010c+(offset<<6)+(i<<6)+0x4894),0,0,0);
icon.f6=row; icon.f5=x+9;icon.f7=z+1;
switch(*(u8 *)(data_0216010c+(offset<<6)+(i<<6)+0x489c)) {
case 0:func_020a3bbc(70);break;
case 1:func_020a3bbc(71);break;
case 2:func_020a3bbc(72);break;
case 3:func_020a3bbc(86);break;
}
func_021098ac(&icon);
func_020a3bbc(selected+73);
amount.f5=x+128;amount.f6=y+31+i*22;amount.f7=z+1;
func_021098ac(&amount);
func_0208db04((u16)(selected+73),*(s16 *)(data_0216010c+(offset<<6)+(i<<6)+0x4890),x+150,y+31+i*22,7,8,8,z+1);
}
func_0208dcc8((s16)(x+168),(s16)(y+26),94,z,offset);
if(count) {
s32 pressed=0;
if(!func_02087754(data_0216010c[0x50d7])) {
if((*(s16 *)(data_0216010c+0x5382)&2)||(*(s16 *)(data_0216010c+0x5382)&4)) {
pressed=1;
func_0208dea4(arg3,arg4,(s16)(x+195),(s16)(y+110),z,pressed);
}else func_0208dea4(arg3,arg4,(s16)(x+195),(s16)(y+110),z,pressed);
}
}
func_020a8810(*(void **)(data_0216010c+0x2a0),22);
func_020895a0(7,(x+34)<<12,(y+5)<<12,90,4,(u16)(func_02085110(data_0216010c[0x50dc])+1),0,0,0);
if((*(s16 *)(data_0216010c+0x534e)&2)||(*(s16 *)(data_0216010c+0x534e)&4)) {
func_020a3bbc(56);*(s16 *)(data_0216010c+0x534e)&=~4;
}else func_020a3bbc(55);
depth=z+1;
top.f1=0;top.f2=0;top.f5=x+10;top.f6=y+4;top.f7=depth;
func_021098ac(&top);
if((*(s16 *)(data_0216010c+0x531a)&2)||(*(s16 *)(data_0216010c+0x531a)&4)) {
func_020a3bbc(56);*(s16 *)(data_0216010c+0x531a)&=~4;
}else func_020a3bbc(55);
top.f1=16;top.f2=0;top.f5=x+87;top.f6=y+4;top.f7=depth;
func_021098ac(&top);
func_020922f8(8,0,(s16)(x+26),(s16)(y+4),60,15,8,14,4,4,4,4,depth);
}
#pragma pop
