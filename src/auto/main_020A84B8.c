/* 19 functions from 0x020A84B8 to 0x020A94B8 (main), found by ds-decomp. */
#include "common.h"
#include "font_surface.h"
extern u8 *data_02160078, *data_02160204;
extern u8 *data_02162880;
void func_020a87b0(void *arg0);
extern void func_0210fd24();
extern void func_0210fd38();
extern void func_0210fd94();


extern void func_0210c5dc(void *);
extern void func_0210dba0(void *);
extern void (*data_02156154)(void *);
extern u32 data_02160148[];
u32 func_020a8828(u32 arg0);
extern u32 data_02155c3c;
extern u32 (*data_02156150)(s32, s32, s32);
void *func_0210c594(s32, u32);
void func_02008e68(s32, void *, u32);
void func_020a8ba4(u8 *, s32, s32, s32);
s32 func_020a916c(s32);
void func_020a8a50();
void func_020a899c(void *);
void func_020a8750(void *);
void func_020a9058(void);
void func_0210db70(void *);
/* Create a 2-bit font texture surface and register it with the current update list. */
void *func_020a84b8(s32 widthShift, s32 heightShift) {
    s32 width = 8 << widthShift;
    s32 height = 8 << heightShift;
    u8 *surface = (u8 *)func_0210c594(FONT_TEXTURE_SURFACE_SIZE, data_02155c3c);
    u32 textureKey;
    u32 dirtyRowBytes;
    u32 *dirtyRows;

    *(s32 *)(surface + FONT_TEXTURE_PIXEL_BYTES) = (width * height) >> 2;
    *(void **)(surface + FONT_SURFACE_PIXELS) = func_0210c594(*(s32 *)(surface + FONT_TEXTURE_PIXEL_BYTES), 0x10);
    textureKey = data_02156150(*(s32 *)(surface + FONT_TEXTURE_PIXEL_BYTES), 0, 0);
    *(u32 *)(surface + FONT_TEXTURE_KEY) = textureKey;
    *(u32 *)(surface + FONT_TEXTURE_IMAGE_PARAMS) = ((u16)textureKey & ~0xE0000000) | 0x48000000 | (widthShift << 20) | (heightShift << 23) | 0x20000000;
    *(u32 *)(surface + FONT_TEXTURE_PALETTE_BASE) = (u16)data_02160148[0] & ~0xE0000000;
    *(s32 *)(surface + FONT_TEXTURE_FIELD_40) = 1;
    *(s32 *)(surface + FONT_SURFACE_WIDTH) = width;
    *(s32 *)(surface + FONT_SURFACE_HEIGHT) = height;
    *(void (**)(void))(surface + 0x0) = (void (*)(void))func_020a8ba4;
    *(void (**)(void))(surface + 0x4) = func_020a8a50;
    *(void (**)(void *))(surface + 0x8) = func_020a899c;
    *(void (**)(void *))(surface + 0xc) = func_020a8750;
    dirtyRowBytes = (((u32)(height + 0x1f)) >> 5) << 2;
    dirtyRows = (u32 *)func_0210c594((s32)(dirtyRowBytes + 8), data_02155c3c);
    dirtyRows[0] = (u32)height;
    dirtyRows[1] = dirtyRowBytes;
    *(u32 **)(surface + FONT_TEXTURE_DIRTY_ROWS) = dirtyRows;
    func_02008e68(-1, (u8 *)*(void **)(surface + FONT_TEXTURE_DIRTY_ROWS) + 8, *(u32 *)((u8 *)*(void **)(surface + FONT_TEXTURE_DIRTY_ROWS) + 4));
    func_020a899c(surface);
    *(void (**)(void))(surface + FONT_TEXTURE_UPDATE_TASK) = func_020a9058;
    *(s32 *)(surface + FONT_TEXTURE_UPDATE_PRIORITY) = 0x3ec;
    *(void **)(surface + FONT_TEXTURE_UPDATE_OWNER) = surface;
    func_0210db70(surface + FONT_TEXTURE_UPDATE_TASK);
    return surface;
}

void func_0210dbd0(void *);
/* Create a 2-bit font texture surface and register its update task. */
void *func_020a8604(s32 widthShift, s32 heightShift) {
    s32 width = 8 << widthShift;
    s32 height = 8 << heightShift;
    u8 *surface = (u8 *)func_0210c594(FONT_TEXTURE_SURFACE_SIZE, data_02155c3c);
    u32 textureKey;
    u32 dirtyRowBytes;
    u32 *dirtyRows;

    *(s32 *)(surface + FONT_TEXTURE_PIXEL_BYTES) = (width * height) >> 2;
    *(void **)(surface + FONT_SURFACE_PIXELS) = func_0210c594(*(s32 *)(surface + FONT_TEXTURE_PIXEL_BYTES), 0x10);
    textureKey = data_02156150(*(s32 *)(surface + FONT_TEXTURE_PIXEL_BYTES), 0, 0);
    *(u32 *)(surface + FONT_TEXTURE_KEY) = textureKey;
    *(u32 *)(surface + FONT_TEXTURE_IMAGE_PARAMS) = ((u16)textureKey & ~0xE0000000) | 0x48000000 | (widthShift << 20) | (heightShift << 23) | 0x20000000;
    *(u32 *)(surface + FONT_TEXTURE_PALETTE_BASE) = (u16)data_02160148[0] & ~0xE0000000;
    *(s32 *)(surface + FONT_TEXTURE_FIELD_40) = 1;
    *(s32 *)(surface + FONT_SURFACE_WIDTH) = width;
    *(s32 *)(surface + FONT_SURFACE_HEIGHT) = height;
    *(void (**)(void))(surface + 0x0) = (void (*)(void))func_020a8ba4;
    *(void (**)(void))(surface + 0x4) = func_020a8a50;
    *(void (**)(void *))(surface + 0x8) = func_020a899c;
    *(void (**)(void *))(surface + 0xc) = func_020a87b0;
    dirtyRowBytes = (((u32)(height + 0x1f)) >> 5) << 2;
    dirtyRows = (u32 *)func_0210c594((s32)(dirtyRowBytes + 8), data_02155c3c);
    dirtyRows[0] = (u32)height;
    dirtyRows[1] = dirtyRowBytes;
    *(u32 **)(surface + FONT_TEXTURE_DIRTY_ROWS) = dirtyRows;
    func_02008e68(-1, (u8 *)*(void **)(surface + FONT_TEXTURE_DIRTY_ROWS) + 8, *(u32 *)((u8 *)*(void **)(surface + FONT_TEXTURE_DIRTY_ROWS) + 4));
    func_020a899c(surface);
    *(void (**)(void))(surface + FONT_TEXTURE_UPDATE_TASK) = func_020a9058;
    *(s32 *)(surface + FONT_TEXTURE_UPDATE_PRIORITY) = 0x3ec;
    *(void **)(surface + FONT_TEXTURE_UPDATE_OWNER) = surface;
    func_0210dbd0(surface + FONT_TEXTURE_UPDATE_TASK);
    return surface;
}

void func_020a8750(void *arg0) {
    u8 *p = (u8 *)arg0;
    if (*(void **)(p + 0x50) != NULL) {
        func_0210c5dc(*(void **)(p + 0x50));
    }
    func_0210dba0(p + 0x20);
    data_02156154(*(void **)(p + 0x34));
    if (*(void **)(p + 0x10) != NULL) {
        func_0210c5dc(*(void **)(p + 0x10));
        *(void **)(p + 0x10) = NULL;
    }
    if (p != NULL) {
        func_0210c5dc(p);
    }
}

extern void func_0210dbe8(void *);
void func_020a87b0(void *arg0) {
    u8 *p = (u8 *)arg0;
    if (*(void **)(p + 0x50) != NULL) {
        func_0210c5dc(*(void **)(p + 0x50));
    }
    func_0210dbe8(p + 0x20);
    data_02156154(*(void **)(p + 0x34));
    if (*(void **)(p + 0x10) != NULL) {
        func_0210c5dc(*(void **)(p + 0x10));
        *(void **)(p + 0x10) = NULL;
    }
    if (p != NULL) {
        func_0210c5dc(p);
    }
}

void func_020a8810(void *arg0, u32 arg1) {
    *(u32 *)((u8 *)arg0 + 0x3C) = func_020a8828(arg1);
}

u32 func_020a8828(u32 arg0) {
    return (u16)data_02160148[arg0] & ~0xE0000000;
}

void func_020a8a84(void *);
void func_020a8ab8(u8 *);
void func_020a8958(void *);
void func_020a8d4c();
void *func_020a8844(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
u8 *p=func_0210c594(0x3c,data_02155c3c);
u32 count=arg2*arg3;
u32 size;
u32 *buf;
*(u32 *)(p+0x14)=count<<5;
*(void **)(p+0x10)=func_0210c594(count<<5,0x10);
size=((count+31)>>5)<<2;
buf=func_0210c594(size+8,data_02155c3c);
buf[0]=count; buf[1]=size;
*(u32 **)(p+0x38)=buf;
*(s32 *)(p+0x20)=arg0;
*(s32 *)(p+0x24)=arg1;
*(s32 *)(p+0x28)=arg2;
*(s32 *)(p+0x2c)=arg3;
*(s32 *)(p+0x18)=arg2<<3;
*(s32 *)(p+0x1c)=arg3<<3;
for(*(s32 *)(p+0x30)=6; *(s32 *)(p+0x30)!=0; --*(s32 *)(p+0x30)) {
if((1<<*(s32 *)(p+0x30))==arg2) break;
}
for(*(s32 *)(p+0x34)=6; *(s32 *)(p+0x34)!=0; --*(s32 *)(p+0x34)) {
if((1<<*(s32 *)(p+0x34))==arg0) break;
}
*(void (**)(void))(p+0)=func_020a8d4c;
*(void (**)(void *))(p+4)=func_020a8a84;
*(void (**)(u8 *))(p+8)=func_020a8ab8;
*(void (**)(void *))(p+12)=func_020a8958;
return p;
}

void func_020a8958(void *arg0) {
    u8 *p = (u8 *)arg0;
    if (*(void **)(p + 0x38) != NULL) {
        func_0210c5dc(*(void **)(p + 0x38));
    }
    if (*(void **)(p + 0x10) != NULL) {
        func_0210c5dc(*(void **)(p + 0x10));
        *(void **)(p + 0x10) = NULL;
    }
    if (p != NULL) {
        func_0210c5dc(p);
    }
}

#pragma opt_propagation off
void func_020a899c(void *arg0) {
    u8 *p = arg0;
    u32 ctx[4];
    u32 i = 0;
    u32 tex = *(u32 *)(p + 0x34) << 16;
    s32 w = *(s32 *)(p + 0x18);
    u32 h = *(u32 *)(p + 0x1c);
    u32 off = tex >> 13;
    u32 src = *(u32 *)(p + 0x10);
    s32 len = w >> 2;
    func_0210fd24(ctx, i);
    while (i < h) {
        if (((u32 *)((u8 *)*(void **)(p + 0x50) + 8))[i >> 5] & (1 << (i & 31))) {
            func_0210fd38(ctx, off, src, len);
            *(u32 *)((u8 *)*(void **)(p + 0x50) + ((i >> 5) << 2) + 8) &= ~(1 << (i & 31));
        }
        i++;
        off += len;
        src += len;
    }
    func_0210fd94(ctx);
}
#pragma opt_propagation on
void func_020a8a50(void *arg0) {
    u8 *p = arg0;
    func_02008e68(0, *(void **)(p + 0x10), *(u32 *)(p + 0x14));
    func_02008e68(-1, (u8 *)*(void **)(p + 0x50) + 8, *(u32 *)((u8 *)*(void **)(p + 0x50) + 4));
}

void func_020a8a84(void *arg0) {
    u8 *p = arg0;
    func_02008e68(0, *(void **)(p + 0x10), *(u32 *)(p + 0x14));
    func_02008e68(-1, (u8 *)*(void **)(p + 0x38) + 8, *(u32 *)((u8 *)*(void **)(p + 0x38) + 4));
}

void func_020a8ab8(u8 *p) {
 s32 base;
 s32 height;
 height=*(s32 *)(p+0x2c);
 base=*(s32 *)(p+0x24);
 u32 ctx[4];
 u32 n=0;
 s32 x,y;
 s32 shift=*(s32 *)(p+0x34);
 s32 width=*(s32 *)(p+0x28);
 func_0210fd24(ctx,0x23);
 for(y=0;y<height;y++) {
 for(x=0;x<width;x++,n++) {
 u32 word=n>>5, bit=n&31;
 if((*(u32 **)(p+0x38))[word+2]&(1<<bit)) {
 func_0210fd38(ctx,(base+x+(y<<shift))<<5,*(u8 **)(p+0x10)+(x<<5)+(y<<(*(s32 *)(p+0x30)+5)),32);
 (*(u32 **)(p+0x38))[word+2]&=~(1<<bit);
 }
 }
 }
 func_0210fd94(ctx);
}

#pragma push
#pragma scheduling off
