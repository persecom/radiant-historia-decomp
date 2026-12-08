/* 10 functions from 0x020F36B0 to 0x020F46A0 (main), found by ds-decomp. */
#include "common.h"
#include "sprite_transfer_animation.h"

typedef struct UnkF_020f36b0 {
    u8 unk00[4];
    u16 unk04;
} UnkF_020f36b0;

typedef struct UnkE_020f36b0 {
    u16 count;
    u8 unk02[2];
    UnkF_020f36b0 *items;
} UnkE_020f36b0;

extern s32 func_0201f884(s32);
extern s32 func_02020888(s32, s32);
extern s32 func_020201f4(s32, s32);
extern s32 func_0201ff0c(s32);

extern void func_020f4668(void *);
extern s32 func_020f3fcc(u8 *, s32, s32);
extern void *func_0210c518(u32, void *);
extern void func_02008e68(s32, void *, s32);
extern s32 func_02107d58(u32, u16, u16);
extern void func_0210d9e4(void *);
extern void func_0210da14(void *);
extern void func_0210c5dc(void *);

extern u32 data_02155c3c;
extern u8 *data_02155984;

typedef struct { u32 a, b, c; } Trip;
typedef struct {u8 flipY:1;u8 flipX:1;u8 rest:6;} SpriteFlipFlags;

typedef struct {
    u16 field_0;
    u16 field_2;
    u32 field_4;
} Unk_02151fc8;

extern u8 gCameraYaw[];

typedef struct {
    u8 field_0;
    u8 pad[3];
    void *field_4;
} Unk_02160c34;

extern Unk_02160c34 data_02160c34;

extern void func_020f4210(void);

extern void func_020e9dc0(void);
extern void func_0211a4c0(void *, u32, u32);
extern u8 *data_02160a6c;
extern u8 data_021612c8[], data_02162834[];
extern s32 data_02170248[], data_02170204[];
extern void func_02002028(s32);
extern long long func_02001fd0(void);
extern void func_021205ec(s32,void *,s32);
extern void func_0211a4d4(void *,s32,s32),func_02119da4(void *),func_02119f1c(void);
extern void func_0211a178(s32,s32,s32),func_0211a26c(s32,s32,s32);
extern void func_02119eb8(void *),func_0211a128(void),func_02119e4c(void);
extern s32 func_02013630(s32);
extern void func_02117be0(void *,s32);
extern void *func_021176b0(void *,u16);
extern void func_02118eec(void *,s32),func_02118ed0(void *,s32,s32),func_02118eb4(void *,u16),func_02118e94(void *,s32,s32);
static inline void ProjectSpritePosition(const s32 *pos,s32 *outX,s32 *outY) {
  const s32 *m=data_02170248;
  const s32 *p=data_02170204;
  s32 x,y,z;
  s32 px,py,sx,sy;
  long long inv;
  /* Match TARGET: accumulate starting with pos.y against matrix cols. */
  {
    long long ax = (long long)pos[1] * m[3];
    long long ay = (long long)pos[1] * m[4];
    ax += (long long)pos[0] * m[0];
    ay += (long long)pos[0] * m[1];
    ax += (long long)pos[2] * m[6];
    x = m[9] + (s32)(ax >> 12);
    ay += (long long)pos[2] * m[7];
    y = m[10] + (s32)(ay >> 12);
    {
      long long az = (long long)pos[1] * m[5];
      az += (long long)pos[0] * m[2];
      az += (long long)pos[2] * m[8];
      z = m[11] + (s32)(az >> 12);
    }
  }
  func_02002028(p[15]+(s32)(((long long)y*p[3]+(long long)x*p[7]+(long long)z*p[11])>>12));
  px=p[12]+(s32)(((long long)y*p[0]+(long long)x*p[4]+(long long)z*p[8])>>12);
  py=p[13]+(s32)(((long long)y*p[1]+(long long)x*p[5]+(long long)z*p[9])>>12);
  inv=func_02001fd0();
  sy=(s32)((inv*py+0x80000000LL)>>32);
  sy=(sy+4096)>>1;
  sy=((sy<<7)+(sy<<6)+2048)>>12;
  sx=(s32)((inv*px+0x80000000LL)>>32);
  sx=((((sx+4096)>>1)<<8)+2048)>>12;
  sy=192-sy;
  *outX=sx;*outY=sy;
  }
#pragma optimization_level 3
#pragma opt_strength_reduction off
#pragma opt_peephole off

#pragma push
#pragma optimization_level 3
void func_020f37d0(u8 *arg) {
    u8 *link, *anim;
    u8 *entity = 0;
    Trip pos;
    s32 update, draw;
    if (!data_02160a6c) return;
    func_020e9dc0();
    func_0211a4c0(data_021612c8, (u32)entity, (u32)entity);
    goto next_entity;
    while (entity) {
        link = *(u8 **)(entity + 0x108);
        anim = *(u8 **)link;
        s32 offscreen;
        pos = *(Trip *)entity;
        update = *(s32 *)(entity + 0xf8) == 0;
        if (!(*(u32 *)(entity + 0x80) & 2)) {
            *(u32 *)(entity + 0x80) &= ~4;
            draw = 0;
        } else draw = 1;
        if (*(s32 *)(entity + 0x64) == 0) {
            s32 x, y;
            ProjectSpritePosition((s32 *)&pos, &x, &y);
            *(s32 *)(entity + 0xfc) = x;
            *(s32 *)(entity + 0x100) = y;
            offscreen = 0;
            if (x < -32 || x > 288 || y < -16 || y > 208) {
                *(u32 *)(entity + 0x80) &= ~4;
                offscreen = 1;
            } else *(u32 *)(entity + 0x80) |= 4;
        } else {
            s32 x, y;
            ProjectSpritePosition((s32 *)&pos, &x, &y);
            *(s32 *)(entity + 0xfc) = x;
            *(s32 *)(entity + 0x100) = y;
            offscreen = 0;
            *(u32 *)(entity + 0x80) |= 4;
        }
        {
            const s32 one = 1, zero = 0;
            if (entity[0xa1] & 1) {
                *(s32 *)(entity + 0x54) = 4096;
                *(s32 *)(entity + 0xfc) = *(s32 *)entity;
                *(s32 *)(entity + 0x100) = *(s32 *)(entity + 4);
                offscreen = zero;
            }
            if (entity[0xa1] & 8) {
                *(u32 *)(entity + 0x80) |= 4;
                offscreen = 0;
            }
            if (entity[0xa1] & 16) *(s32 *)(entity + 0x54) += *(s32 *)(entity + 0x58);
            if (entity[0xa1] & 32) { draw = 1; offscreen = 0; }
            if (draw && !offscreen) {
                s32 sx = *(s32 *)(entity + 0x54), sy = sx;
                s32 x, y, z;
                register s32 poly = 3;
                u32 flag = poly;
                u32 command;
                if (((SpriteFlipFlags *)(anim + 0x70))->flipX) sx *= poly - 4;
                else if (((SpriteFlipFlags *)(anim + 0x70))->flipY) sy *= poly - 4;
                if (*(u32 *)(entity + 0x80) & 0x1000) flag = 0x8000;
                command = (flag - 3) | (poly << 6) | (*(s16 *)(entity + 0x9a) << 16);
                func_021205ec(0x29, &command, 1);
                *(volatile u32 *)0x04000480 = *(u16 *)(entity + 0x88);
                func_0211a4d4(data_021612c8, *(s32 *)(*(u8 **)(anim + 0x58) + 0x10), *(s32 *)(*(u8 **)(anim + 0x58) + 0x14));
                func_02119da4(data_021612c8);
                func_02119f1c();
                y = *(s32 *)(entity + 0x100);
                x = *(s32 *)(entity + 0xfc);
                if (entity[0xa1] & 2) { y += *(s32 *)(entity + 0x70); x += *(s32 *)(entity + 0x68); }
                if (*(u32 *)(entity + 0x80) & 0x80) { y += *(s32 *)(entity + 0x40); x += *(s32 *)(entity + 0x3c); }
                z = *(s32 *)(entity + 0x64);
                if (z == 0) {
                    z = *(s32 *)(entity + 0x74) << 12;
                    if (entity[0x192]) {
                        u16 v = *(u16 *)(entity + 0x190);
                        if (v == 0) z = (entity[0x192] + 0x212) << 12;
                        else z = (v + 400) << 12;
                    }
                    x <<= 12; y <<= 12;
                } else { x <<= 12; y <<= 12; z <<= 12; }
                func_0211a178(x, y, z);
                func_0211a26c(sx, sy, 4096);
                func_02119eb8(anim);
                func_0211a128();
                func_02119e4c();
            }
            if (update) {
                s32 changed = zero;
                s32 speed = *(s32 *)(anim + 0x60) << *(s32 *)data_02162834;
                *(s32 *)(link + 0x14) = zero;
                if (*(s32 *)(anim + 0xc)) {
                    s32 delta = (s32)(((long long)*(s32 *)(anim + 0x14) * speed + 2048) >> 12);
                    *(s32 *)(anim + 0x10) += func_02013630(delta);
                    while (*(s32 *)(anim + 0xc) && *(s32 *)(anim + 0x10) >= (*(u16 *)(*(u8 **)anim + 4) << 12)) {
                        u8 *seq;
                        s32 finished;
                        s32 fwd;
                        *(s32 *)(anim + 0x10) -= *(u16 *)(*(u8 **)anim + 4) << 12;
                        changed = one;
                        *(u8 **)anim += 8;
                        fwd = *(s32 *)(anim + 0x14) > zero;
                        if (fwd ^ *(s32 *)(anim + 8)) {
                            seq = *(u8 **)(anim + 0x1c);
                            if (*(u8 **)anim >= *(u8 **)(seq + 12) + *(u16 *)seq * 8) finished = one;
                            else finished = zero;
                        } else {
                            seq = *(u8 **)(anim + 0x1c);
                            if (*(u8 **)anim <= *(u8 **)(seq + 12) + *(u16 *)(seq + 2) * 8 - 8) finished = one;
                            else finished = zero;
                        }
                        if (link) *(s32 *)(link + 0x14) = finished;
                        if (finished) {
                            s32 mode = *(s32 *)(anim + 0x18);
                            if (!mode) mode = *(s32 *)(*(u8 **)(anim + 0x1c) + 8);
                            if (mode == 2 || mode == 4) {
                                seq = *(u8 **)(anim + 0x1c);
                                *(u8 **)anim = *(u8 **)(seq + 12) + *(u16 *)(seq + 2) * 8;
                                *(s32 *)(anim + 0x10) = zero;
                                func_02117be0(anim, zero);
                            } else *(s32 *)(anim + 0xc) = zero;
                            if (*(u8 **)anim > *(u8 **)(*(u8 **)(anim + 0x1c) + 12) + *(u16 *)*(u8 **)(anim + 0x1c) * 8 - 8)
                                *(u8 **)anim = *(u8 **)(*(u8 **)(anim + 0x1c) + 12) + *(u16 *)*(u8 **)(anim + 0x1c) * 8 - 8;
                            else if (*(u8 **)anim < *(u8 **)(*(u8 **)(anim + 0x1c) + 12))
                                *(u8 **)anim = *(u8 **)(*(u8 **)(anim + 0x1c) + 12);
                        }
                    }
                }
                if (changed && *(u16 *)(*(u8 **)anim + 4)) {
                    u8 *frame = **(u8 ***)anim;
                    s32 type;
                    *(void **)(anim + 0x30) = func_021176b0(*(void **)(anim + 0x34), *(u16 *)frame);
                    type = *(u32 *)(*(u8 **)(anim + 0x1c) + 4) & 255;
                    func_02118eec(anim + 0x3c, 1);
                    if (type) {
                        if (type == 2) { func_02118e94(anim + 0x3c, *(s16 *)(frame + 4), *(s16 *)(frame + 6)); }
                        else {
                            func_02118ed0(anim + 0x3c, *(s32 *)(frame + 4), *(s32 *)(frame + 8));
                            func_02118eb4(anim + 0x3c, *(u16 *)(frame + 2));
                            func_02118e94(anim + 0x3c, *(s16 *)(frame + 12), *(s16 *)(frame + 14));
                        }
                    }
                }
            }
        }
        next_entity:
        if (!entity) entity = *(u8 **)(data_02160a6c + 0x88);
        else {
            entity = *(u8 **)(entity + *(u16 *)(data_02160a6c + 0x92) + 4);
        }
    }
}
#pragma pop
BOOL func_020f3fcc(u8 *spriteHandle, s32 sequenceIndex, s32 restart)
{
    /* Change the sprite's cell sequence only when the index and initial cell are valid. */
    u8 *sprite = *(u8 **)spriteHandle;
    u8 *resources = *(u8 **)(sprite + SPRITE_TRANSFER_RESOURCES);
    BOOL invalid;

    if (**(u16 **)(resources + SPRITE_TRANSFER_SEQUENCE_BANK) <= (u32)sequenceIndex) {
        return FALSE;
    }

    invalid = (func_021086d4(sprite, sequenceIndex) == 0);

    if (invalid != FALSE) {
        return FALSE;
    }

    func_02108680(*(u8 **)spriteHandle, sequenceIndex, restart);

    return TRUE;
}

/* Start a sprite action's mapped animation for the supported mapping kinds. */
s32 func_020f402c(u8 *sprite, s32 actionIndex) {
    u8 *controller = *(u8 **)sprite;
    u8 *actionTable = *(u8 **)(sprite + SPRITE_ACTION_TABLE);
    if (*(u16 *)(*(u8 **)(*(u8 **)(controller + SPRITE_ANIMATION_RESOURCES) + SPRITE_ANIMATION_BANK)) <= actionIndex * 2) {
        return 0;
    }
    switch (actionTable[actionIndex * SPRITE_ACTION_ENTRY_BYTES]) {
    case SPRITE_ACTION_NONE:
        return 0;
    case SPRITE_ACTION_KIND_1:
        return func_020f3fcc(sprite, *(u16 *)(actionTable + actionIndex * SPRITE_ACTION_ENTRY_BYTES + SPRITE_ACTION_SEQUENCE), 1);
    case SPRITE_ACTION_KIND_3:
        return func_020f3fcc(sprite, *(u16 *)(actionTable + actionIndex * SPRITE_ACTION_ENTRY_BYTES + SPRITE_ACTION_SEQUENCE), 1);
    default:
        return 0;
    }
}
