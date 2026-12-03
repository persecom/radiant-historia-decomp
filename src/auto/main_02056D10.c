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

void func_02056d10(void) {
    u8 i;
    s32 n;
    func_02056fbc();
    i = 0;
    if (func_020a2c5c(5, 0xe, i, 0x7d0, 7) == 0) {
        return;
    }
    *(u32 *)(data_021600ac + 0x2e4) = func_020a8844(0x20, 0x1c0, 0x20, 2);
    func_020a9830(data_021600ac + 0x300, data_021600ac + 0x2e8, i, i, i, i);
    func_020a9610(data_021600ac + 0x2e8, *(u32 *)(data_021600ac + 0xa8), 1, *(u32 *)(data_021600ac + 0x2e4), i, i);
    func_02044820(*(u16 *)((u8 *)data_02160204 + 0x72));
    func_021167ac(data_021600ac + 0x8c4, 0x4c);
    func_021167ac(data_021600ac + 0x8d0, 0x20);
    for (; i < 3; i++) {
        u8 *e = func_020bd438(i);
        if (e == 0) {
            continue;
        }
        if ((*(u16 *)e & 1) == 0) {
            continue;
        }
        u8 *tbl = func_02021f10(*(u8 *)(e + 2));
        func_02057764(i * 0x64 + 0xc9, tbl[0x43], i * 0x51 + 0x4f, 0x88, 1, 5, 0x160, 1, 1);
        func_02057764(i * 0x64 + 0xca, *(u16 *)(tbl + 0x10), i * 0x51 + 0x4f, 0x91, 1, 5, 0x160, 1, 1);
        func_02057764(i * 0x64 + 0xcb, *(u16 *)(tbl + 0x14), i * 0x51 + 0x4f, 0x9e, 1, 5, 0x160, 1, 1);
    }
    n = 1;
    func_02057244();
    func_02057764(0x3e8 - n, *(s32 *)((u8 *)data_02160078 + 0x28), 0xe2, 0x75, n, 8, 0x120, n, 0);
}

void func_02056f2c(void) {
    u8 *node = *(u8 **)(data_021600ac + 0x8d0);
    while (node != NULL) {
        u8 *child = *(u8 **)(node + 0x14);
        u8 *next = *(u8 **)(node + 0x24);
        while (child != NULL) {
            void *v = *(void **)(child + 4);
            u8 *child_next = *(u8 **)(child + 0xc);
            func_020f4f04(v);
            linked_list_remove((void **)(node + 0x14), child);
            if (child != NULL) func_0210c5dc(child);
            child = child_next;
        }
        linked_list_remove((void **)(data_021600ac + 0x8d0), node);
        if (node != NULL) func_0210c5dc(node);
        node = next;
    }
}

void func_02056fbc(void) {
void *a[3], *b[3];
u8 i;
u8 value=0;
u8 *p;
void *f;
func_021167ac(a,0x114);
func_021167ac(b,0x114);
p=func_0210c594(0x11c,data_02155c3c);
f=func_021092d8(data_0214656c);
if (!f) return;
for(i=0;i<(*(u16 *)((u8 *)data_02160204+0x72)-1)/20+1;i++){
value=func_020f685c(f,0);
if(!func_02109444(f)) break;
}
func_021093b0(f);
if(value){
func_02005e80(p,data_0214658c,value);
*(u16 *)(p+0x102)=12;
func_021167f0(a,p);
}else if(p) func_0210c5dc(p);
for(i=0;i<3;i++){
u8 *e=func_020bd438(i);
u8 *q;
if(!e) continue;
if(!(*(u16 *)e&1)) continue;
q=func_0210c594(0x11c,data_02155c3c);
func_02005e80(q,data_021465b4,e[2]);
*(u16 *)(q+0x100)=i*5+1;
func_021167f0(a,q);
q=func_0210c594(0x11c,data_02155c3c);
func_02005e80(q,data_021465dc,e[2]);
*(u16 *)(q+0x102)=i+13;
func_021167f0(b,q);
}
func_020f2524(data_02146608,data_0214662c,2,a,b);
while((p=a[0])!=0){linked_list_remove(a,p);if(p)func_0210c5dc(p);}
while((p=b[0])!=0){linked_list_remove(b,p);if(p)func_0210c5dc(p);}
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
