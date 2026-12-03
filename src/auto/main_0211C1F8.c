/* 30 functions from 0x0211BDE8 to 0x0211CDC8 (main), found by ds-decomp. */
#include "common.h"
typedef struct { s32 a,b,c,d; } Mat22_0211bd;
typedef struct { s32 x,y; } Vec2_0211bd;
typedef struct { u32 tile:10; u32 rest:22; } Tile_0211bd;
extern const s32 data_02144ed0[6];
extern void func_0211bb3c(void *,void *,void *);
extern const u16 data_02144d84[3][4], data_02144d6c[3][4];
extern void func_02002bd8(void *);
extern void func_0211ab48(s32, s32, s32, void *, void *, u32, u32);
typedef struct { u32 y:8; u32 flags:8; u32 x:9; u32 rest:3; u32 flipx:1; u32 flipy:1; u32 size:2; } Obj_0211c1f8;
static inline s16 ObjX_0211c1f8(const Obj_0211c1f8 *a) { s16 x=a->x; if(x>255)x |= 0xff00; return x; }
static inline s16 ObjY_0211c1f8(const Obj_0211c1f8 *a) { s16 y=a->y; if(y>127)y |= 0xff00; return y; }
typedef struct Unk_0211c424 { u16 x, y, z; } Unk_0211c424;
typedef struct State_0211c424 { u8 pad[0x30]; s32 enabled; u32 unk34; u16 x, y, z; } State_0211c424;
typedef struct List_0211c424 { u16 count; u16 pad; Unk_0211c424 *entries; } List_0211c424;
typedef struct Callbacks_0211c424 { u8 pad[0x20]; void (*before)(void *, void *, u16); void (*after)(void *, void *, u16); } Callbacks_0211c424;

extern void func_02008df0(s32, void *, s32);
 extern u8 *data_021701f8;
s32 func_0211c5d4(u8 *);
static inline u16 FlipX_0211c1f8(u32 *p, s32 shape) {
    u16 x;
        if(func_0211c5d4(data_021701f8)) {
            s16 tx=ObjX_0211c1f8((Obj_0211c1f8 *)p);
            x=(u16)-(tx+data_02144d84[(shape&0xc000)>>14][(shape&0xc0000000)>>30]);
        }
        else x=(u16)ObjX_0211c1f8((Obj_0211c1f8 *)p);

    return x;
}
extern s32 func_0211ccb0(u8 *, u8 *);

typedef struct Unk_02155ef8 {
    u8 code;
    u8 pad[1];
    u16 id;
    u32 pad2;
} Unk_02155ef8;

typedef struct Unk_02155efc {
    void (*func)(void);
    u32 pad;
} Unk_02155efc;

extern s32 data_02155ed4;
extern Unk_02155ef8 data_02155ef8[];
extern Unk_02155efc data_02155efc[];
extern void func_02008e24(s32, void *, s32);
extern u32 data_02155ef4;
extern u32 data_02155ef0;
extern u32 data_02155eec;
extern void func_0211c424(void *, void *);
extern void func_0211bde8(void *, void *);
extern const u32 data_02144ee8[8];

extern void func_0211c1f8(void *);
s32 func_0211c5d4(u8 *);
s32 func_0211c5e8(u8 *);
#pragma push
#pragma opt_scheduling off

#pragma pop

/* Draw an OAM sprite using the current transform and optional horizontal/vertical mirroring. */
  void func_0211c1f8(void *objectAttributes) {
    s32 shapeAndSize;
    s16 x;
    u16 y;
    u32 *attributes=objectAttributes;
    func_02002bd8(data_021701f8+0x40);
    if (*(s32 *)(data_021701f8+0x24)) {
        shapeAndSize=*attributes & 0xc000c000;
        u32 flipX,flipY;
        x=FlipX_0211c1f8(attributes,shapeAndSize);
        if(func_0211c5e8(data_021701f8)) {
            s16 originalY=ObjY_0211c1f8((Obj_0211c1f8 *)attributes);
            y=(u16)-(originalY+data_02144d6c[(shapeAndSize&0xc000)>>14][(shapeAndSize&0xc0000000)>>30]);
        }
        else y=(u16)ObjY_0211c1f8((Obj_0211c1f8 *)attributes);
        flipX=((Obj_0211c1f8 *)attributes)->flipx;
        flipX = func_0211c5d4(data_021701f8) ^ flipX;
        flipY=((Obj_0211c1f8 *)attributes)->flipy;
        flipY = func_0211c5e8(data_021701f8) ^ flipY;
        *attributes=(*attributes&~0x10000000)|(flipX<<28);
        *attributes=(*attributes&~0x20000000)|(flipY<<29);
        func_0211ab48((s16)x,(s16)y,-1,attributes,*(u8 **)(data_021701f8+8)+12,*(u32 *)(data_021701f8+0x14),*(u32 *)(data_021701f8+0x18));
    } else {
        func_0211ab48(ObjX_0211c1f8((Obj_0211c1f8 *)attributes),ObjY_0211c1f8((Obj_0211c1f8 *)attributes),-1,attributes,*(u8 **)(data_021701f8+8)+12,*(u32 *)(data_021701f8+0x14),*(u32 *)(data_021701f8+0x18));
    }
}

#pragma push
#pragma optimization_level 3
