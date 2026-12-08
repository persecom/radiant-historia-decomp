/* 15 functions from 0x021191F0 to 0x0211A178 (main), found by ds-decomp. */
#include "common.h"
#include "sprite_draw.h"
typedef struct {u16 index,pad; void *entries[256]; u32 enabled;} Cache02119728;
extern Cache02119728 data_0216fdc4;
extern void *data_0216fdc8[];
static inline s32 palette_021194cc(u8 *p) { return (*(volatile u16 *)(p+0x3c)&0xf000)>>12; }
static inline void attr_021194cc(u8 *p,s32 palette,u32 mode) { u32 attr; u32 word; word=*(u16 *)(p+0x3c); attr=*(u32 *)(p+0x38); attr=(attr&~0xc00)|(mode<<10); word=(word&~0xf000)|(palette<<12); *(u32 *)(p+0x38)=attr; *(u16 *)(p+0x3c)=word; }
typedef CellRendererState Struct0216f234;

typedef struct {
    u8 pad[0x70];
    u32 f70, f74, f78, f7c, f80, f84;
    u16 f88, f8a;
    u32 f8c, f90;
    u16 f94;
} Arg02119c80;

typedef struct {
    u16 f0;
    u16 f2;
    u16 f4;
    u16 f6;
} Struct0216f2c4;

static inline s32 valid_02119f1c(s32 n) { if(n < 32) return 1; return 0; }
typedef struct { u32 words[6]; } Struct24_02119f1c;
extern u32 data_0216f244[];
extern u16 data_0216f2c8[];
typedef struct {
    u32 a;
    u32 b;
    u32 c;
    u32 d;
} Struct16;

typedef struct {
    u32 f0[4];
    u8 f10[0x10];
} Struct0216f9c4;

extern Struct0216f234 data_0216f234;
static inline s32 empty_0211a128(void) { if ((s32)data_0216f234.fc <= 0) return 1; else return 0; }
extern Struct0216f2c4 data_0216f2c4[];
extern Struct0216f9c4 data_0216f9c4[];
extern u8 data_0216f6c4[];
extern u8 data_0216f3c4[];
extern u8 data_0216f3d4[];
extern u8 data_02155eb0[];
extern u8 data_0216f3d8[];
extern u32 data_02155eb8[];
extern void func_02008e68(s32, void *, s32);
extern void func_02008df0(u32, void *, u32);
typedef void (*Cb4_02119448)(void *, void *, s32, void *);
typedef void (*Cb5_02119694)(void *, void *, s32, s32, void *);

extern void func_0211c4ec(void *);
extern void func_02119150(void);
extern void func_0211c738(void);
extern void *func_0211ab38(void);
extern void func_0211ab04(u32);
extern void func_0211ab28(void *);
extern void func_0211ab14(void);
extern void func_02119b34(u32);
extern void func_02119334(u8 *, s32);
extern void func_02119448();
extern void func_021194cc(u8 *,s32,s32);
typedef struct { u32 low:10; u32 mode:2; u32 palette:4; u32 high:16; } Bits021194cc;
extern void *func_0211a4cc(u32);
extern u32 func_02118588(void *,u16);
extern void func_02119694();

static inline void MI_CpuFill32(void *dest, u32 data, u32 size) {
    func_02008e68((s32)data, dest, (s32)size);
}

extern void func_0211c850(u32);
extern void func_0211c79c(u32);

static inline s32 is_valid_id(s32 id) {
      if (id != -1) {
          return 1;
      }
      return 0;
  }

  static inline u8 *set_child_02119728(u8 *current, u8 *node) {
      *(u8 **)(current + 0x74) = node;
      return current;
  }

void func_021191f0(void) {
    register Struct0216f2c4 *entry;
    u16 f2;
    u16 f0;
    u32 *src;
    u32 (*tbl)[8];
    u16 k;
    s32 i;
    s32 idx;
    s32 ok;

    entry = &data_0216f2c4[(u16)data_0216f234.fc];
    ok = (entry->f4 == 1 || entry->f4 == 2);
    if (!ok) {
        return;
    }

    f2 = entry->f2;
    f0 = data_0216f234.f0;
    if (f0 < 0x1f) {
        data_0216f234.f0 = f0 + 1;
    }
    entry->f0 = f0;
    func_02008e68(-1, (u8 *)&data_0216f9c4[f0] + 0x10, 0x10);

    idx = data_0216f234.fc;
    if (data_0216f234.f4 == 0) {
        src = (u32 *)(data_0216f6c4 + idx * 0x18);
    } else {
        *(volatile u32 *)(data_02155eb0 + 0x18) = *(volatile u32 *)(data_0216f3d4 + idx * 0x18);
        *(volatile u32 *)(data_02155eb0 + 0x1c) = *(volatile u32 *)(data_0216f3d8 + idx * 0x18);
        src = data_02155eb8;
    }

    tbl = (u32 (*)[8])data_0216f9c4;
    k = data_0216f2c4[(u16)idx].f0;
    tbl[k][0] = src[0];
    i = (u16)data_0216f234.fc;
    tbl[k][1] = src[1];
    tbl[k][2] = src[2];
    tbl[k][3] = src[3];

    while (i >= 0) {
        if (f2 != data_0216f2c4[i].f2) {
            return;
        }
        data_0216f2c4[i].f4 = 3;
        data_0216f2c4[i].f0 = f0;
        i--;
    }
}

void func_02119334(u8 *renderer, s32 cellAddress) {
    /* Cull the cell with the active transform, then invoke the surface's pre-draw hook. */
    u8 *surface = *(u8 **)((u8 *)data_0216f234.f8 + CELL_RENDERER_CURRENT_SURFACE);
    void *transform;
    if (*(CellVisibilityCallback *)(surface + CELL_SURFACE_VISIBILITY_CALLBACK) != NULL) {
        if (data_0216f234.f4 != 0) {
            s32 stackDepth = data_0216f234.fc;
            *(volatile u32 *)(data_02155eb0 + 0x18) = *(volatile u32 *)(data_0216f3d4 + stackDepth * CELL_AFFINE_TRANSFORM_BYTES);
            *(volatile u32 *)(data_02155eb0 + 0x1c) = *(volatile u32 *)(data_0216f3d8 + stackDepth * CELL_AFFINE_TRANSFORM_BYTES);
            transform = data_02155eb8;
        } else {
            transform = data_0216f3c4 + data_0216f234.fc * CELL_AFFINE_TRANSFORM_BYTES;
        }
        if ((*(CellVisibilityCallback *)(surface + CELL_SURFACE_VISIBILITY_CALLBACK))(cellAddress, transform, surface) == 0) {
            *(u32 *)(renderer + CELL_RENDERER_DRAW_ENABLED) = 0;
            return;
        }
        *(u32 *)(renderer + CELL_RENDERER_DRAW_ENABLED) = 1;
    }
    if (*(Cb4_02119448 *)(surface + CELL_SURFACE_BEFORE_CELL_CALLBACK) == NULL) return;
    if (data_0216f234.f4 != 0) {
        s32 stackDepth = data_0216f234.fc;
        *(volatile u32 *)(data_02155eb0 + 0x18) = *(volatile u32 *)(data_0216f3d4 + stackDepth * CELL_AFFINE_TRANSFORM_BYTES);
        *(volatile u32 *)(data_02155eb0 + 0x1c) = *(volatile u32 *)(data_0216f3d8 + stackDepth * CELL_AFFINE_TRANSFORM_BYTES);
        transform = data_02155eb8;
    } else {
        transform = data_0216f3c4 + data_0216f234.fc * CELL_AFFINE_TRANSFORM_BYTES;
    }
    (*(Cb4_02119448 *)(surface + CELL_SURFACE_BEFORE_CELL_CALLBACK))((void *)data_0216f234.f8, surface, cellAddress, transform);
}

/* Invoke the surface's post-cell hook with the active affine transform. */
void func_02119448(void *unused, s32 cellAddress) {
    u8 *renderer = (u8 *)data_0216f234.f8;
    u8 *surface = *(u8 **)(renderer + CELL_RENDERER_CURRENT_SURFACE);
    void *transform;
    if (*(CellDrawCallback *)(surface + CELL_SURFACE_AFTER_CELL_CALLBACK) == NULL) {
        return;
    }
    if (data_0216f234.f4 != 0) {
        s32 stackDepth = data_0216f234.fc;
        *(volatile u32 *)(data_02155eb0 + CELL_TRANSFORM_SCRATCH_X) = *(volatile u32 *)(data_0216f3d4 + stackDepth * CELL_AFFINE_TRANSFORM_BYTES);
        *(volatile u32 *)(data_02155eb0 + CELL_TRANSFORM_SCRATCH_Y) = *(volatile u32 *)(data_0216f3d8 + stackDepth * CELL_AFFINE_TRANSFORM_BYTES);
        transform = data_02155eb8;
    } else {
        transform = data_0216f3c4 + data_0216f234.fc * CELL_AFFINE_TRANSFORM_BYTES;
    }
    (*(CellDrawCallback *)(surface + CELL_SURFACE_AFTER_CELL_CALLBACK))(renderer, surface, cellAddress, transform);
}

/* Apply sprite palette and attribute overrides, then invoke its draw callback. */
void func_021194cc(u8 *sprite, s32 callbackArg1, s32 callbackArg2) {
    void *paletteMap = func_0211a4cc(data_0216f234.f8);
    u8 *drawState, *callbacks;
    void *drawContext;
    if (paletteMap)
        ((Bits021194cc *)(sprite+0x3c))->palette = func_02118588(paletteMap,(u16)((*(u16 *)(sprite+0x3c)&0xf000)>>12));
    drawState = (u8 *)data_0216f234.f8;
    if (*(volatile u32 *)(drawState+0x84)) {
        if (*(u32 *)(drawState+0x84)&1)
            ((Bits021194cc *)(sprite+0x3c))->mode = *(u16 *)(drawState+0x88);
        drawState = (u8 *)data_0216f234.f8;
        if (*(u32 *)(drawState+0x84)&2)
            ((Bits021194cc *)(sprite+0x3c))->palette = *(u16 *)(drawState+0x8a);
        drawState = (u8 *)data_0216f234.f8;
        if (*(u32 *)(drawState+0x84)&0x10)
            ((Bits021194cc *)(sprite+0x3c))->palette += *(u16 *)(drawState+0x94);
        drawState = (u8 *)data_0216f234.f8;
        if (*(u32 *)(drawState+0x84)&4) {
            if (*(u32 *)(drawState+0x90)) *(u32 *)(sprite+0x38) |= 0x1000;
            else *(u32 *)(sprite+0x38) &= ~0x1000;
        }
        drawState = (u8 *)data_0216f234.f8;
        if (*(u32 *)(drawState+0x84)&8) {
            s32 palette = (*(volatile u16 *)(sprite+0x3c)&0xf000)>>12;
            *(u32 *)(sprite+0x38) = (*(u32 *)(drawState+0x8c)<<10) | (*(u32 *)(sprite+0x38)&~0xc00);
            *(u16 *)(sprite+0x3c) = (*(u16 *)(sprite+0x3c)&~0xf000) | (palette<<12);
        }
    }
    drawState = (u8 *)data_0216f234.f8;
    callbacks = *(u8 **)(drawState+0x74);
    if (*(Cb5_02119694 *)(callbacks+0x40)==0) return;
    if (data_0216f234.f4==0)
        drawContext = data_0216f3c4+data_0216f234.fc*0x18;
    else {
        s32 contextIndex = data_0216f234.fc;
        *(volatile u32 *)(data_02155eb0+0x18) = *(volatile u32 *)(data_0216f3d4+contextIndex*0x18);
        *(volatile u32 *)(data_02155eb0+0x1c) = *(volatile u32 *)(data_0216f3d8+contextIndex*0x18);
        drawContext = data_02155eb8;
    }
    (*(Cb5_02119694 *)(callbacks+0x40))(drawState,callbacks,callbackArg1,callbackArg2,drawContext);
}

/* Invoke the surface's post-OAM hook with the active affine transform. */
void func_02119694(void *unused, s32 callbackArg1, s32 callbackArg2) {
    u8 *renderer = (u8 *)data_0216f234.f8;
    u8 *surface = *(u8 **)(renderer + CELL_RENDERER_CURRENT_SURFACE);
    void *transform;
    if (*(CellOamCallback *)(surface + CELL_SURFACE_AFTER_OAM_CALLBACK) == NULL) {
        return;
    }
    if (data_0216f234.f4 != 0) {
        s32 stackDepth = *(volatile u32 *)&data_0216f234.fc;
        *(volatile u32 *)(data_02155eb0 + CELL_TRANSFORM_SCRATCH_X) = *(volatile u32 *)(data_0216f3d4 + stackDepth * CELL_AFFINE_TRANSFORM_BYTES);
        *(volatile u32 *)(data_02155eb0 + CELL_TRANSFORM_SCRATCH_Y) = *(volatile u32 *)(data_0216f3d8 + stackDepth * CELL_AFFINE_TRANSFORM_BYTES);
        transform = data_02155eb8;
    } else {
        transform = data_0216f3c4 + *(volatile u32 *)&data_0216f234.fc * CELL_AFFINE_TRANSFORM_BYTES;
    }
    (*(CellOamCallback *)(surface + CELL_SURFACE_AFTER_OAM_CALLBACK))(renderer, surface, callbackArg1, callbackArg2, transform);
}

extern void func_0211c5ac(void *,void *);
extern void func_0211c850(u32);
extern void func_0211c79c(u32);
extern void func_0211c5c4(void *,u32);
extern void func_0211c544(void *);
extern void func_0211c5cc(void *,void *);
extern void func_0211c538(void *,u32,u32);
extern void func_0211c624(void *);
#pragma push
#pragma opt_common_subs off
void func_02119728(u32 arg) {
u8 *root=(u8 *)data_0216f234.f8;
u8 *node=*(u8 **)(root+0x70);
void *material;
if(*(u32 *)(root+0x7c)&2) {
if(*(u32 *)(node+20)) {
void *matrix=0;
switch(data_0216f234.f4==0 && *(u16 *)data_02155eb0!=0xfffe) {
default:
if(data_0216fdc4.enabled) {
matrix=data_0216fdc8[data_0216fdc4.index];
if(!matrix) {
func_021191f0();
matrix=&data_0216f9c4[data_0216f2c4[(u16)data_0216f234.fc].f0];
data_0216fdc8[data_0216fdc4.index]=matrix;
}
} else {
func_021191f0();
matrix=&data_0216f9c4[data_0216f2c4[(u16)data_0216f234.fc].f0];
}
break;
case 0: break;
}
if(data_0216f234.f4==0) material=data_0216f3c4+data_0216f234.fc*24;
else {
*(volatile u32 *)(data_02155eb0+24)=*(volatile u32 *)(data_0216f3d4+data_0216f234.fc*24);
*(volatile u32 *)(data_02155eb0+28)=*(volatile u32 *)(data_0216f3d8+data_0216f234.fc*24);
material=data_02155eb8;
}
func_0211c5ac(material,matrix);
switch(is_valid_id(*(s32 *)(data_02155eb0+4))) {
default: func_0211c850(arg); break;
case 0: func_0211c79c(arg); break;
}
} else {
func_0211c5c4(root,data_0216f244[data_0216f234.fc]);
if(data_0216f234.f4==0) material=data_0216f3c4+data_0216f234.fc*24;
else {
*(volatile u32 *)(data_02155eb0+24)=*(volatile u32 *)(data_0216f3d4+(s16)data_0216f234.fc*24);
*(volatile u32 *)(data_02155eb0+28)=*(volatile u32 *)(data_0216f3d8+data_0216f234.fc*24);
material=data_02155eb8;
}
func_0211c544(material);
switch(is_valid_id(*(s32 *)(data_02155eb0+4))) {
default: func_0211c850(arg); break;
case 0: func_0211c79c(arg); break;
}
}
return;
}
while(node) {
if(*(u32 *)(node+16)) {
u32 type=*(u32 *)(node+20);
u8 *current=(u8 *)data_0216f234.f8;
*(u8 **)(current+0x74)=node;
if(type) {
func_0211c5cc(current,node);
func_0211c538(current,*(u32 *)(node+40),*(u32 *)(node+44));
func_0211c624(current);
{
void *matrix=0;
switch(data_0216f234.f4==0 && *(u16 *)data_02155eb0!=0xfffe) {
default:
if(data_0216fdc4.enabled) {
matrix=data_0216fdc4.entries[data_0216fdc4.index];
if(!matrix) {
func_021191f0();
matrix=&data_0216f9c4[data_0216f2c4[(u16)data_0216f234.fc].f0];
data_0216fdc4.entries[data_0216fdc4.index]=matrix;
}
} else {
func_021191f0();
matrix=&data_0216f9c4[data_0216f2c4[(u16)data_0216f234.fc].f0];
}
break;
case 0: break;
}
if(data_0216f234.f4==0) material=data_0216f3c4+data_0216f234.fc*24;
else {
u8 *entry=data_0216f3c4+data_0216f234.fc*24;
*(volatile u32 *)(data_02155eb0+24)=*(volatile u32 *)(entry+16);
*(volatile u32 *)(data_02155eb0+28)=*(volatile u32 *)(entry+20);
material=data_02155eb8;
}
func_0211c5ac(material,matrix);
{s32 valid=1; if(*(s32 *)(data_02155eb0+4)==-1) valid=0;
switch(valid) {
default: func_0211c850(arg); break;
case 0: func_0211c79c(arg); break;
}
}
*(u32 *)(data_0216f234.f8+0x74)=0;
func_0211c738();
}
} else {
func_0211c5cc(current,node);
func_0211c624(current);
func_0211c5c4(root,data_0216f244[data_0216f234.fc]);
if(data_0216f234.f4==0) material=data_0216f3c4+data_0216f234.fc*24;
else {
u8 *entry=data_0216f3c4+data_0216f234.fc*24;
*(volatile u32 *)(data_02155eb0+24)=*(volatile u32 *)(entry+16);
*(volatile u32 *)(data_02155eb0+28)=*(volatile u32 *)(entry+20);
material=data_02155eb8;
}
func_0211c544(material);
{s32 valid=1; if(*(s32 *)(data_02155eb0+4)==-1) valid=0;
switch(valid) {
default: func_0211c850(arg); break;
case 0: func_0211c79c(arg); break;
}
}
*(u32 *)(data_0216f234.f8+0x74)=0;
func_0211c738();
}
}
node=*(u8 **)(node+48);
}
}
#pragma pop
extern s16 gSinCosTable[];
extern void func_02119728(u32);
extern void func_02119f1c(void);
extern s32 func_0211c5d4(u32);
extern s32 func_0211c5e8(u32);
extern void func_0211a178(s32, s32, s32);
extern void func_0211a3ac(s32, s32);
extern void func_0211a26c(s32, s32, s32);
extern void func_0211a128();
/* Draw an animation cell with its SRT transform and optional VRAM transfer handle. */
void func_02119b34(u32 animationAddress) {
    u8 *animation = (u8 *)animationAddress;
    u32 cell = *(u32 *)(animation + CELL_DRAW_CELL);

    if (*(u16 *)(animation + CELL_DRAW_TRANSFORM_FLAGS) == 0) {
        s32 transferHandle = *(s32 *)(animation + CELL_DRAW_TRANSFER_HANDLE);
        switch (transferHandle != -1) {
        default:
            *(s32 *)(data_02155eb0 + CELL_DRAW_ACTIVE_TRANSFER_HANDLE) = transferHandle;
            func_02119728(cell);
            *(s32 *)(data_02155eb0 + CELL_DRAW_ACTIVE_TRANSFER_HANDLE) = -1;
            return;
        case 0:
            func_02119728(cell);
            return;
        }
    }

    func_02119f1c();

    if (*(u16 *)(animation + CELL_DRAW_TRANSFORM_FLAGS) & CELL_DRAW_APPLY_TRANSLATION) {
        s32 translationX;
        s32 translationY;
        translationY = *(s16 *)(animation + CELL_DRAW_TRANSLATE_Y);
        translationX = *(s16 *)(animation + CELL_DRAW_TRANSLATE_X);
        if (func_0211c5d4(data_0216f234.f8) != 0) {
            translationX = -translationX;
        }
        if (func_0211c5e8(data_0216f234.f8) != 0) {
            translationY = -translationY;
        }
        func_0211a178(translationX << 12, translationY << 12, 0);
    }

    if (*(u16 *)(animation + CELL_DRAW_TRANSFORM_FLAGS) & CELL_DRAW_APPLY_ROTATION) {
        s32 sinCosIndex = ((s32)*(u16 *)(animation + CELL_DRAW_ANGLE) >> 4) * 2;
        func_0211a3ac(gSinCosTable[sinCosIndex], gSinCosTable[sinCosIndex + 1]);
    }

    if (*(u16 *)(animation + CELL_DRAW_TRANSFORM_FLAGS) & CELL_DRAW_APPLY_SCALE) {
        func_0211a26c(*(s32 *)(animation + CELL_DRAW_SCALE_X), *(s32 *)(animation + CELL_DRAW_SCALE_Y), SPRITE_DRAW_UNIT_SCALE);
    }

    {
        s32 transferHandle = *(s32 *)(animation + CELL_DRAW_TRANSFER_HANDLE);
        switch (transferHandle != -1) {
        default:
            *(s32 *)(data_02155eb0 + CELL_DRAW_ACTIVE_TRANSFER_HANDLE) = transferHandle;
            func_02119728(cell);
            *(s32 *)(data_02155eb0 + CELL_DRAW_ACTIVE_TRANSFER_HANDLE) = -1;
            break;
        case 0:
            func_02119728(cell);
            break;
        }
    }

    func_0211a128(1);
}

#pragma push
#pragma opt_common_subs off
void func_02119c80(u8 *arg0) {
    s32 i;
    s32 z;
    Struct0216f234 *st;
    signed long inv;
    u8 *eb0;
    func_0211c4ec(arg0);
    z = 0;
    eb0 = data_02155eb0;
    st = &data_0216f234;
    inv = CELL_RENDERER_INVALID_MATRIX;
    if (eb0 == 0 || st == 0 || inv == 0) {
        return;
    }
    *(u32 *)(arg0 + 0x70) = z;
    *(u32 *)(arg0 + 0x74) = z;
    *(u32 *)(arg0 + 0x78) = z;
    *(u32 *)(arg0 + 0x7c) = z;
    *(u32 *)(arg0 + 0x80) = z;
    *(u32 *)(arg0 + 0x84) = z;
    *(u16 *)(arg0 + 0x88) = z;
    *(u16 *)(arg0 + 0x8a) = z;
    *(u32 *)(arg0 + 0x8c) = z;
    *(u32 *)(arg0 + 0x90) = z;
    *(u16 *)(arg0 + 0x94) = z;
    st->fc = z;
    *(u16 *)eb0 = (u16)inv;
    for (i = 0; i < 0x20; i++) {
        MI_CpuFill32(data_0216f9c4[i].f10, 0xffffffff, CELL_RENDERER_MATRIX_CACHE_BYTES);
    }
    data_0216f234.f0 = 0;
    data_0216f234.f2 = 0;
    MI_CpuFill32(data_0216f2c4, 0, CELL_RENDERER_STATE_CACHE_BYTES);
    data_0216f234.f4 = 0;
}
#pragma pop
void func_02119d38(void *arg0, void **arg1) {
    arg1[0xc] = *(void **)((u8 *)arg0 + 0x70);
    *(void **)((u8 *)arg0 + 0x70) = arg1;
}

/* Clear the base cell renderer and install the surface-dispatch hooks. */
void func_02119d48(u8 *renderer) {
    func_02008df0(0, renderer, CELL_RENDERER_BASE_BYTES);
    *(s32 *)(renderer + CELL_RENDERER_INITIAL_MODE) = 1;
    *(s32 *)(renderer + CELL_RENDERER_SUPPORTED_MODES) = 3;
    *(void **)(renderer + CELL_RENDERER_BEFORE_CELL_HOOK) = func_02119334;
    *(void **)(renderer + CELL_RENDERER_AFTER_CELL_HOOK) = func_02119448;
    *(void **)(renderer + CELL_RENDERER_BEFORE_OAM_HOOK) = func_021194cc;
    *(void **)(renderer + CELL_RENDERER_AFTER_OAM_HOOK) = func_02119694;
}

/* Begin a cell-renderer pass with empty transform caches and an identity geometry matrix. */
void func_02119da4(u32 renderer) {
    s32 matrixIndex;
    data_0216f234.f8 = renderer;
    data_0216f234.fc = 0;
    *(volatile u16 *)data_02155eb0 = CELL_RENDERER_INVALID_MATRIX;
    for (matrixIndex = 0; matrixIndex < (s32)*(volatile u16 *)&data_0216f234.f0; matrixIndex++) MI_CpuFill32(data_0216f9c4[matrixIndex].f10, 0xffffffff, CELL_RENDERER_MATRIX_CACHE_BYTES);
    data_0216f234.f0 = 0;
    data_0216f234.f2 = 0;
    MI_CpuFill32(data_0216f2c4, 0, CELL_RENDERER_STATE_CACHE_BYTES);
    *(volatile u32 *)CELL_RENDERER_MATRIX_POP_REGISTER = 0;
    *(volatile u32 *)CELL_RENDERER_MATRIX_IDENTITY_REGISTER = 0;
    func_02119150();
}

/* End the cell-renderer pass, pop its geometry matrix, and release active render state. */
void func_02119e4c(void) {
    u32 endFlags;
    u8 *renderer;
    *(u32 *)CELL_RENDERER_GEOMETRY_POP_REGISTER = 1;
    renderer = (u8 *)data_0216f234.f8;
    endFlags = *(u32 *)(renderer + CELL_RENDERER_END_FLAGS);
    if (endFlags == 0) {
        goto done;
    }
    if (endFlags & CELL_RENDERER_END_CLEAR_CACHE) {
        data_0216f234.f4 = 0;
    }
    if (endFlags & CELL_RENDERER_END_RELEASE_SURFACE) {
        *(u32 *)(renderer + CELL_RENDERER_ACTIVE_SURFACE) = 0;
        func_0211c738();
    }
    *(u32 *)((u8 *)data_0216f234.f8 + CELL_RENDERER_END_FLAGS) = 0;
done:
    data_0216f234.f8 = 0;
}

void func_02119eb8(u32 animationAddress) {
    /* Draw a cell animation with the renderer's optional per-sprite depth step. */
    void *savedDepthStep;
    if (*(void **)((u8 *)data_0216f234.f8 + CELL_RENDERER_DEPTH_STEP) != NULL) {
        savedDepthStep = func_0211ab38();
        func_0211ab04(1);
        func_0211ab28(*(void **)((u8 *)data_0216f234.f8 + CELL_RENDERER_DEPTH_STEP));
        func_02119b34(animationAddress);
        func_0211ab04(0);
        func_0211ab28(savedDepthStep);
        func_0211ab14();
        return;
    }
    func_02119b34(animationAddress);
}

#pragma optimization_level 2
/* Push the renderer's current transform state and carry forward its cached state. */
void func_02119f1c(void) {
    if (!(*(u32 *)((u8 *)data_0216f234.f8 + 0x7c) & 1)) {
        u16 previousDepth = data_0216f234.fc;
        s32 nextDepth = (s32)data_0216f234.fc + 1;
        s32 valid = (s32)(nextDepth < RENDERER_STATE_STACK_CAPACITY ? 1 : 0);
        if (valid) {
            if (data_0216f234.f4) {
                s32 currentDepth = *(volatile u32 *)&data_0216f234.fc;
                s32 currentOffset = currentDepth * RENDERER_AFFINE_STATE_SIZE;
                s32 nextOffset = nextDepth * RENDERER_AFFINE_STATE_SIZE;
                u32 matrixWord = *(volatile u32 *)(data_0216f3d4 + currentOffset);
                u32 stateFlags = data_0216f244[currentDepth];
                *(volatile u32 *)(data_0216f3d4 + nextOffset) = matrixWord;
                matrixWord = *(volatile u32 *)(data_0216f3d8 + currentOffset);
                data_0216f244[nextDepth] = stateFlags;
                *(volatile u32 *)(data_0216f3d8 + nextOffset) = matrixWord;
            } else {
                s32 currentDepth = *(volatile u32 *)&data_0216f234.fc;
                ((RendererAffineState *)data_0216f3c4)[nextDepth] = ((RendererAffineState *)data_0216f3c4)[currentDepth];
                ((RendererAffineState *)data_0216f6c4)[nextDepth] = ((RendererAffineState *)data_0216f6c4)[currentDepth];
                *(volatile u32 *)&data_0216f244[nextDepth] = *(volatile u32 *)&data_0216f244[currentDepth];
            }
            data_0216f234.fc = nextDepth;
        }
        {
            u16 destinationDepth = data_0216f234.fc;
            u32 destinationOffset = destinationDepth * 8, sourceOffset = previousDepth * 8;
            Struct0216f2c4 cachedState = *(Struct0216f2c4 *)((u8 *)data_0216f2c4 + sourceOffset);
            *(volatile Struct0216f2c4 *)((u8 *)data_0216f2c4 + destinationOffset) = cachedState;
            {
                u16 cacheStatus = *(volatile u16 *)((u8 *)data_0216f2c8 + sourceOffset);
                if (cacheStatus == 1) *(u16 *)((u8 *)data_0216f2c8 + destinationOffset) = 2;
                else *(u16 *)((u8 *)data_0216f2c8 + destinationOffset) = cacheStatus;
            }
        }
    } else {
        s32 nextDepth = (s32)data_0216f234.fc + 1;
        s32 valid = (s32)(nextDepth < RENDERER_STATE_STACK_CAPACITY ? 1 : 0);
        if (valid) {
            if (data_0216f234.f4) {
                s32 currentDepth = *(volatile u32 *)&data_0216f234.fc;
                s32 currentOffset = currentDepth * RENDERER_AFFINE_STATE_SIZE;
                s32 nextOffset = nextDepth * RENDERER_AFFINE_STATE_SIZE;
                u32 matrixWord = *(volatile u32 *)(data_0216f3d4 + currentOffset);
                u32 stateFlags = data_0216f244[currentDepth];
                *(volatile u32 *)(data_0216f3d4 + nextOffset) = matrixWord;
                matrixWord = *(volatile u32 *)(data_0216f3d8 + currentOffset);
                data_0216f244[nextDepth] = stateFlags;
                *(volatile u32 *)(data_0216f3d8 + nextOffset) = matrixWord;
            } else {
                s32 currentDepth = *(volatile u32 *)&data_0216f234.fc;
                ((RendererAffineState *)data_0216f3c4)[nextDepth] = ((RendererAffineState *)data_0216f3c4)[currentDepth];
                ((RendererAffineState *)data_0216f6c4)[nextDepth] = ((RendererAffineState *)data_0216f6c4)[currentDepth];
                *(volatile u32 *)&data_0216f244[nextDepth] = *(volatile u32 *)&data_0216f244[currentDepth];
            }
            data_0216f234.fc = nextDepth;
        }
    }
}
#pragma push
#pragma opt_propagation off
/* Pop the transform stack and invalidate a cached matrix from a deeper level. */
void func_0211a128(void)
{
    int stackEmpty = (*((volatile s32 *) (&data_0216f234.fc))) <= 0;
    if (stackEmpty)
    {
        return;
    }
    int stackDepth = data_0216f234.fc;
    stackDepth = --stackDepth;
    int cachedDepth = *((u16 *) data_02155eb0);
    data_0216f234.fc = stackDepth;
    if (cachedDepth > stackDepth)
    {
        do { } while (0);
        *((u16 *) data_02155eb0) = CELL_RENDERER_INVALID_MATRIX;
    }
}
#pragma pop
