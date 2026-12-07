/* 12 functions from 0x020C55BC to 0x020C641C (main), found by ds-decomp. */
#include "common.h"
#include "ui_slide.h"
typedef struct {s32 x,y,z;} Vec_020c55bc;
extern u8 *data_02160200;
extern const s16 gSinCosTable[];
extern s32 func_020a6dd8(s32,s32);
extern u8 *func_020a7154(s32);
extern s32 func_020a6d54(void *);
extern void func_0210d27c(s32);
extern u8 *func_020a6360(void *,u8);
extern void func_02065cb8(s32);
extern void func_020a5cd4(void *);
extern s32 func_0210c2f4(void *,void *);
extern s32 func_02002404(s32,s32);
extern void func_020a5d0c(void *);
extern void func_020cea64(s32);
s32 func_020c5f08(void);
void func_020c6124(void);
typedef struct {u16 x,y,z,w;} Touch_020c5f08;
extern u16 data_021626a8, data_021628f8, data_02162908[4];
extern u8 *data_02160204;
extern u8 *func_020a5f40(void *, u16);
extern s32 func_020a5f6c(void *, void *, u16, u16);

extern void func_0210c5dc(void *);
extern void *data_021600e4;
extern u32 data_02155c3c;
extern void func_020c6dbc(void);
extern u16 *func_020a5f14(void *, u16);
extern void func_020a5c40(void *, u16);
extern void *func_0210c594(u32, u32);
extern void *func_020e9fe8(void *, u16);
extern void func_021167f0(void *, void *);

typedef struct {
    u8 pad[0x3c];
    u32 field_3c;
    u8 pad2[4];
    s32 field_44;
    s32 field_48;
    u8 pad2b[0x1c];
    s8 field_68;
    u8 pad3[7];
    s32 field_70;
    u8 pad4[0x54];
    s32 field_c8;
    u8 pad5[4];
    s32 field_d0;
    u8 pad6[0xd8];
    u32 field_1ac;
    u32 field_1b0;
} Unk_020c627c;

static inline s32 whole_020c627c(s32 value) { return value >> 12; }
static inline s32 scaled_whole_020c627c(s32 value, s32 scale) { s32 whole = value >> 12; return scale * whole; }

#pragma scheduling off

#pragma scheduling on

#pragma push
#pragma optimization_level 4
void func_020c627c(void)
{
  u8 *p = data_021600e4;
  u8 *obj;
  s32 a;
  s32 scale;
  s32 t1;
  s32 b;
  s32 v2;
  s32 t2;
  s32 base1;
  s32 base2;
  if (p == NULL)
  {
    return;
  }
  obj = func_020c61cc(0);
  if (obj == NULL)
  {
    return;
  }
  base1 = 12;
  *((u32 *) (obj + 0x18)) = (*((u32 *) (obj + 0x18))) & (~1);
  if ((((*((u32 *) (p + 0x3c))) & 2) != 0) || ((*((s8 *) (p + 0x68))) != 1))
  {
    return;
  }
  *((u32 *) (obj + 0x18)) |= 1;
  a = *((s32 *) (p + 0xc8));
  scale = *((s32 *) (p + 0x70));
  t1 = ((a >> base1) * scale) - 0x20;
  b = *((s32 *) (p + 0xd0));
  ;
  v2 = scale;
  v2 = b;
  v2 = (v2 >> base1) * v2;
  t2 = v2 + 0x14;
  *((u32 *) (obj + 0x1c)) = ((*((s32 *) (p + 0x44))) + t1) << base1;
  base2 = *((s32 *) (p + 0x48));
  *((u32 *) (obj + 0x20)) = (base2 + t2) << base1;
  *((u32 *) (p + 0x1ac)) = *((u32 *) (obj + 0x1c));
  *((u32 *) (p + 0x1b0)) = *((u32 *) (obj + 0x20));
}
#pragma pop
s32 func_020c6324(void) {
    func_020c6dbc();
    return 0;
}

void func_020c6334(void *arg0) {
    if (arg0 != NULL) {
        func_0210c5dc(arg0);
    }
}

s32 func_020c6348(u8 *arg0) {
    u32 v = arg0[0x4d] + 1;
    arg0[0x4d] = v;
    if ((v & 0xff) > 12) {
        arg0[0x4d] = 0;
    }
    return 0;
}

extern s32 func_020c73c0(void *);
extern s32 func_020c7408(void *);
extern void func_020c6df4(void *);
extern void func_020c6e40(void *, void *, s16, s32);
/* Draw a visible image widget with its horizontal slide offset and polygon alpha. */
s32 func_020c636c(u8 *widget) {
    if (func_020c73c0(widget) == 0) {
        return 0;
    }
    REG_G3_POLYGON_ATTR = (*(u8 *)(widget + UI_SLIDE_ALPHA) << 16) | 0xc0;
    if (func_020c7408(widget) != 0) {
        func_020c6df4(widget);
        return 0;
    }
    switch (widget[UI_SLIDE_DIRECTION]) {
        case UI_SLIDE_RIGHT:
            func_020c6e40(widget, widget + UI_SLIDE_IMAGE, widget[UI_SLIDE_DISTANCE] / 4, 0);
            break;
        case UI_SLIDE_LEFT:
            func_020c6e40(widget, widget + UI_SLIDE_IMAGE, -(s32)widget[UI_SLIDE_DISTANCE] / 4, 0);
            break;
    }
    return 0;
}

s32 func_020c6414(void) {
    return 9;
}

