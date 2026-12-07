#ifndef BILLBOARD_RENDER_H
#define BILLBOARD_RENDER_H

#include "common.h"

/* Geometry engine command ports; matrix values use 20.12 fixed point. */
#define GX_MTX_PUSH_ADDR       0x04000444
#define GX_MTX_POP_ADDR        0x04000448
#define GX_MTX_SCALE_ADDR      0x0400046c
#define GX_MTX_TRANSLATE_ADDR  0x04000470
#define GX_COLOR_ADDR          0x04000480
#define GX_TEXCOORD_ADDR       0x04000488
#define GX_VTX_10_ADDR         0x04000490
#define GX_POLYGON_ATTR_ADDR   0x040004a4
#define GX_TEXIMAGE_PARAM_ADDR 0x040004a8
#define GX_TEXPLTT_BASE_ADDR   0x040004ac
#define GX_BEGIN_ADDR          0x04000500
#define GX_END_ADDR            0x04000504
#define GX_STATUS_ADDR         0x04000600
#define GX_POLYGON_COUNT_ADDR  0x04000604
#define GX_STATUS_BUSY         0x08000000
#define BILLBOARD_FX_ONE        0x1000
#define BILLBOARD_COLOR_WHITE   0x7fff
#define BILLBOARD_ENABLED       1
#define BILLBOARD_EMITTED       2
#define BILLBOARD_CLEAR_EMITTED 0xfd

/* Intrusive list headers contain head, tail, count and link offset. */
typedef struct BillboardList {
    void *head;
    void *tail;
    u16 count;
    u16 linkOffset;
} BillboardList;

/* Active effects are linked through offset 0x64; a stop request is deferred to their update. */
enum BillboardEffectLookupLayout {
    BILLBOARD_ACTIVE_EFFECTS = 0x48,
    BILLBOARD_EFFECT_STOP_REQUEST = 0x48,
    BILLBOARD_EFFECT_NEXT = 0x64
};

/* Child particles store the geometry engine's five-bit alpha value at byte 0x26. */
enum BillboardParticleLayout {
    BILLBOARD_PARTICLE_BYTES = 0x3c, BILLBOARD_PARTICLE_ALPHA = 0x26,
    BILLBOARD_PARTICLE_ALPHA_OPAQUE = 0x1f
};
#endif
