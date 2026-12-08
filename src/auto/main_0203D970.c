/* 6 functions from 0x0203D970 to 0x0203E8C0 (main), found by ds-decomp. */
#include "common.h"
typedef struct { s32 x,y,z; } Vec_0203d970;
static inline void adjust_vec_d970(Vec_0203d970 *v,Vec_0203d970 *p,s16 sine,s16 cosine) {
 s32 dx=v->x-p->x,dz=v->z-p->z;
 dx-=sine*10;dz-=cosine*10;
 v->x-=dx;v->z-=dz;
}
static inline void set_vec_d970(Vec_0203d970 *v,s32 x,s32 y,s32 z) { v->x=x;v->y=y;v->z=z; }
extern u8 *data_02160aec, *data_02160204, *data_02155984;
extern u8 *data_02160098[2];
extern const s16 gSinCosTable[];
typedef struct { u16 v[32]; } Table_0203d970_32;
typedef struct { u16 v[48]; } Table_0203d970_48;
extern const Table_0203d970_32 data_0213eef0;
extern const Table_0203d970_48 data_0213ef30;
extern s32 data_02151fcc;
extern u16 data_02151fca, gCameraYaw;
extern s32 func_020dddf0(void *,void *);
extern s32 func_020ddc8c(void *,void *);
extern void func_0203d864(void *);
void func_020ec548(void *);
u8 *func_020ec294(u32,u32,int,int);
void func_020ec88c(void *,int,int);
void func_020ec8cc(void *,int,int);
void func_021167f0(void *,void *);

typedef struct {
    s32 field_0;
    s32 field_4;
} Vec_0203e5a8;

typedef struct {
    void *field_0;
    u32 field_4;
    u8 pad[0x20];
    void *field_28;
    u8 pad2[0x8];
    u16 field_34;
    u16 field_36;
    u16 field_38;
    u16 field_3a;
    u16 field_3c;
    u16 field_3e;
} Unk_0203e61c;

typedef struct {
    u32 field_0;
    Unk_0203e61c *field_4;
} Global_020600a0;

typedef struct {
    u8 pad[0x30];
    u16 *field_30;
    u8 pad2[0xc];
    s32 field_40;
    s32 field_44;
    u16 field_48;
    u16 field_4a;
    u16 field_4c;
    u16 field_4e;
    s32 field_50;
    s32 field_54;
    s32 field_58;
    s32 field_5c;
} State_0203df40;

extern Global_020600a0 data_021600a0;
extern u32 data_02155c3c;
extern void *func_0210c594(u32, u32);
extern void func_021167ac(void *, u32);
extern void func_0210d9e4(void *);
extern void linked_list_remove(void **, void *);
extern void func_0210da14(void);
extern void func_0210c5dc(void *);
extern void func_0203e8c0(void);
extern s32 _s32_div_f(s32, s32);
extern u32 _dflt(s32);
extern void func_02020058(void);
extern void func_0201ff80(void);

#pragma scheduling off
#pragma opt_strength_reduction off
#pragma opt_register_coloring off
#pragma opt_propagation off
void func_0203d970(Vec_0203d970 *pos, s32 unused, s32 index)
{
  s32 x = pos->x / 65536;
  s32 z = pos->z / 65536;
  u8 *map = data_02160aec;
  u8 *state = data_02160098[1];
  Vec_0203d970 v;
  s32 tile;
  s32 zero = 0;
  long distance;
  s32 angle;
  if (!map)
  {
    tile = 0;
  }
  else
  {
    tile = *((u8 *) ((map + (((z * (*((s16 *) (map + 0x58d36)))) + x) * 12)) + 0xbcd));
  }
  if (((*((u16 *) (state + 0x60))) == 0) && (data_02160204[0x84] == 9))
  {
    set_vec_d970(&v, *((s32 *) (data_02155984 + 0x20)), pos->y - 0x4000, *((s32 *) (data_02155984 + 0x28)));
    distance = func_020dddf0(&v, pos);
    angle = func_020ddc8c(pos, &v);
    if (distance > 0xa000)
    {
      s32 a = (angle % 65536) >> 4;
      s32 cosine = gSinCosTable[(a * 2) + 1];
      s32 sine = gSinCosTable[a * 2];
      s32 dx = v.x - pos->x;
      s32 dz = v.z - pos->z;
      sine *= 10;
      cosine *= 10;
      sine = dx - sine;
      cosine = (0, dz - cosine);
      sine = (v.x = v.x - sine);
      cosine = v.z - cosine;
      v.z = cosine;
    }
    func_0203d864(&v);
  }
  else
    if ((*((u16 *) (state + 0x60))) == 1)
  {
    Table_0203d970_32 table = data_0213eef0;
    if ((tile != 255) && ((index = (tile - 1) * 4, (*((s32 *) (state + 0x1c))) != tile)))
    {
      *((s32 *) (state + 0x1c)) = tile;
      *((s32 *) (state + 0x20)) = 0;
      *((s32 *) (state + 0x28)) = *((s32 *) (state + 0x24));
      *((s32 *) (state + 0x2c)) = table.v[index];
      data_02151fcc = 0xe8000;
      data_02151fca = 0x2000;
    }
    if ((*((u32 *) (state + 0x20))) != 255)
    {
      s32 a = (*((s32 *) (state + 0x24))) + (((*((s32 *) (state + 0x2c))) - (*((s32 *) (state + 0x28)))) / 15);
      *((s32 *) (state + 0x24)) = a;
      gCameraYaw = a % 65536;
      ++(*((u32 *) (state + 0x20)));
      if ((*((u32 *) (state + 0x20))) > 15)
      {
        *((s32 *) (state + 0x20)) = 255;
        gCameraYaw = *((s32 *) (state + 0x2c));
        *((s32 *) (state + 0x24)) = (u16) (*((s32 *) (state + 0x2c)));
      }
    }
    func_0203d864(pos);
  }
  else
    if ((*((u16 *) (state + 0x60))) == 2)
  {
    Table_0203d970_48 table = data_0213ef30;
    if ((tile != 255) && ((index = (tile - 1) * 6, (*((s32 *) (state + 0x1c))) != tile)))
    {
      *((s32 *) (state + 0x1c)) = tile;
      *((s32 *) (state + 0x20)) = 255;
      data_02151fcc = 0xe8000;
      data_02151fca = 0x1900;
    }
    {
      s32 yaw = *((s32 *) (state + 0x24));
      long minx = table.v[index + 2];
      s32 minz = table.v[index + 3];
      long scaled = minx << 12;
      long delta = scaled - pos->x;
      s32 vx = scaled - delta;
      gCameraYaw = yaw;
      v.y = zero;
      v.x = vx;
      v.z = minz << 12;
      if (v.x <= (minx << 12))
        v.x = minx << 12;
      if (v.x > (table.v[index + 4] << 12))
        v.x = table.v[index + 4] << 12;
      v.z -= v.z - pos->z;
      if (v.z <= (minz << 12))
        v.z = minz << 12;
      if (v.z > (table.v[index + 5] << 12))
        v.z = table.v[index + 5] << 12;
    }
    func_0203d864(&v);
  }
  else
    if (((*((u16 *) (state + 0x60))) == 5) || (data_02160204[0x84] == 0))
  {
    if (data_02160204[0x85] == 2)
    {
      *((s32 *) (data_02155984 + 0x28)) += *((s32 *) (data_02160204 + 0x80));
      data_02160204[0x85] = 3;
    }
    else
      if (data_02160204[0x85] == 6)
    {
      *((s32 *) (data_02155984 + 0x28)) += *((s32 *) (data_02160204 + 0x80));
      data_02160204[0x85] = zero;
    }
    set_vec_d970(&v, *((s32 *) (data_02155984 + 0x20)), pos->y - 0x4000, *((s32 *) (data_02155984 + 0x28)));
    distance = func_020dddf0(&v, pos);
    angle = func_020ddc8c(pos, &v);
    if (distance > 0xa000)
    {
      v.x -= (v.x - pos->x) - (gSinCosTable[((angle % 65536) >> 4) * 2] * 10);
    }
    func_0203d864(&v);
  }
  else
    if (((*((u16 *) (state + 0x60))) == 6) || (data_02160204[0x84] == 1))
  {
    if (data_02160204[0x85] == 2)
    {
      *((s32 *) (data_02155984 + 0x20)) += *((s32 *) (data_02160204 + 0x80));
      data_02160204[0x85] = 3;
    }
    else
      if (data_02160204[0x85] == 6)
    {
      *((s32 *) (data_02155984 + 0x20)) += *((s32 *) (data_02160204 + 0x80));
      data_02160204[0x85] = zero;
    }
    set_vec_d970(&v, *((s32 *) (data_02155984 + 0x20)), pos->y - 0x4000, *((s32 *) (data_02155984 + 0x28)));
    distance = func_020dddf0(&v, pos);
    angle = func_020ddc8c(pos, &v);
    if (distance > 0xa000)
    {
      v.z -= (v.z - pos->z) - (gSinCosTable[(((angle % 65536) >> 4) * 2) + 1] * 10);
    }
    func_0203d864(&v);
  }
  set_vec_d970(&v, *((s32 *) (data_02155984 + 0x20)), pos->y - 0x4000, *((s32 *) (data_02155984 + 0x28)));
  if (func_020dddf0(&v, pos) <= 0xf000)
  {
    data_02160204[0x84] = 9;
    *((s32 *) (data_02160204 + 0x80)) = 0;
  }
}
#pragma push
#pragma optimization_level 2
void func_0203df40(Vec_0203d970 *arg) {
    Vec_0203e5a8 vec;
    u16 *prev;
    u16 *tile;
    u8 *map;
    s32 flags;
    State_0203df40 *state;
    s16 h, w;
    u16 n;
    register u16 i;
    register unsigned long j;
    s32 f0, f1, f2, f3;
    s32 d, tmp, delta;
    u16 v, tileId;

    map = data_02160aec;
    if (map == NULL) return;
    tile = (u16 *)(map + 0x30bc8 + 10 * ((arg->z / 65536) * (s16)*(u16 *)(map + 0x58d36) + arg->x / 65536));
    state = (State_0203df40 *)data_02160098[1];
    prev = state->field_30;
    if (prev != NULL) {
    v = prev[0];
    if (v != 0 && v != 0xff) {
    if (prev[2] != 0 && prev[2] == *tile) {
    vec.field_0 = arg->x >> 12;
    vec.field_4 = arg->z >> 12;
    flags = state->field_4e;
    if (!(flags & 1)) {

    h = *(s16 *)(map + 0x58d38);
    n = 0;
    i = n;
    if (h > 0) {
        w = *(s16 *)(map + 0x58d36);
        do {
            j = 0;
            if (w > 0) {
                u16 marker;
                marker = prev[1];
                u8 *row = map + 10 * (i * w);

                do {
                    register u16 cell;
                    cell = *(u16 *)(row + 10 * j + 0x30bc8);
                    if (cell == marker) {
                        if (n == 0) { f0 = j; f1 = i; }
                        else { f2 = j; f3 = i; }
                        n++;
                    }
                    j = (u16)(j + 1);
                } while (w > (s32)j);
            }
            i = (u16)(i + 1);
        } while (h > i);
    }

    if (flags & 8) {
        ((State_0203df40 *)data_02160098[1])->field_4c = ((State_0203df40 *)data_02160098[1])->field_48;
        if (prev[3] == 0x52)
            ((State_0203df40 *)data_02160098[1])->field_48 = ((State_0203df40 *)data_02160098[1])->field_4c + (prev[4] - 0x40) * 0xaaa;
        else
            ((State_0203df40 *)data_02160098[1])->field_48 = ((State_0203df40 *)data_02160098[1])->field_4c - (prev[4] - 0x40) * 0xaaa;
        ((State_0203df40 *)data_02160098[1])->field_4e &= 0xfff7;
    } else if (flags & 4) {
        state->field_4e &= 0xfffb;
    } else {
        state->field_4c = gCameraYaw;
        if (prev[3] == 0x52)
            ((State_0203df40 *)data_02160098[1])->field_48 = gCameraYaw + (prev[4] - 0x40) * 0xaaa;
        else
            ((State_0203df40 *)data_02160098[1])->field_48 = gCameraYaw - (prev[4] - 0x40) * 0xaaa;
    }
    ((State_0203df40 *)data_02160098[1])->field_50 = (f0 << 16) >> 12;
    ((State_0203df40 *)data_02160098[1])->field_54 = (f1 << 16) >> 12;
    ((State_0203df40 *)data_02160098[1])->field_58 = (f2 << 16) >> 12;
    ((State_0203df40 *)data_02160098[1])->field_5c = (f3 << 16) >> 12;
    d = func_0203e5a8(&vec, (Vec_0203e5a8 *)&((State_0203df40 *)data_02160098[1])->field_50, (Vec_0203e5a8 *)&((State_0203df40 *)data_02160098[1])->field_58);
    ((State_0203df40 *)data_02160098[1])->field_40 = d;
    ((State_0203df40 *)data_02160098[1])->field_44 = ((State_0203df40 *)data_02160098[1])->field_40;
    ((State_0203df40 *)data_02160098[1])->field_4e |= 1;
    } else {
    d = func_0203e5a8(&vec, (Vec_0203e5a8 *)&state->field_50, (Vec_0203e5a8 *)&state->field_58);
    if (d > 0) {
        s32 diff = ((State_0203df40 *)data_02160098[1])->field_44 - d;
        tmp = ((prev[4] - 0x40) * 0xaaa) / ((State_0203df40 *)data_02160098[1])->field_40;
        delta = diff * tmp;
        if (prev[3] == 0x52) gCameraYaw = (u16)(gCameraYaw + (u16)delta);
        else gCameraYaw = (u16)(gCameraYaw - (u16)delta);
        ((State_0203df40 *)data_02160098[1])->field_44 = d;
    }

    }
    }
    if (prev[1] != 0 && prev[1] == *tile) {
        ((State_0203df40 *)data_02160098[1])->field_30 = tile;
        ((State_0203df40 *)data_02160098[1])->field_4e &= 0xfffe;
        ((State_0203df40 *)data_02160098[1])->field_4a = 3 * (((prev[4] - 0x40) * 0xaaa) / ((State_0203df40 *)data_02160098[1])->field_40);
        ((State_0203df40 *)data_02160098[1])->field_4e |= 8;
        ((State_0203df40 *)data_02160098[1])->field_4e &= 0xfffb;
    }
    if ((((State_0203df40 *)data_02160098[1])->field_4e & 1) && prev[0] == *tile) {
        ((State_0203df40 *)data_02160098[1])->field_4a = 3 * (((prev[4] - 0x40) * 0xaaa) / ((State_0203df40 *)data_02160098[1])->field_40);
        ((State_0203df40 *)data_02160098[1])->field_4e |= 4;
        ((State_0203df40 *)data_02160098[1])->field_4e &= 0xfff7;
        ((State_0203df40 *)data_02160098[1])->field_4e &= 0xfffe;
    }
    }
    tileId = *tile;
    if (prev[0] != tileId && prev[1] != tileId && prev[2] != tileId)
        ((State_0203df40 *)data_02160098[1])->field_30 = tile;
    } else {
    state->field_4e &= 0xfffe;
    ((State_0203df40 *)data_02160098[1])->field_30 = tile;

    }

    if (((State_0203df40 *)data_02160098[1])->field_4e & 8) {
        if (gCameraYaw > ((State_0203df40 *)data_02160098[1])->field_48) {
            gCameraYaw -= ((State_0203df40 *)data_02160098[1])->field_4a;
            if (*(volatile u16 *)&gCameraYaw < ((State_0203df40 *)data_02160098[1])->field_48) {
                gCameraYaw = ((State_0203df40 *)data_02160098[1])->field_48;
                ((State_0203df40 *)data_02160098[1])->field_4e &= 0xfff7;
            }
        } else if (gCameraYaw < ((State_0203df40 *)data_02160098[1])->field_48) {
            gCameraYaw += ((State_0203df40 *)data_02160098[1])->field_4a;
            if (*(volatile u16 *)&gCameraYaw > ((State_0203df40 *)data_02160098[1])->field_48) {
                gCameraYaw = ((State_0203df40 *)data_02160098[1])->field_48;
                ((State_0203df40 *)data_02160098[1])->field_4e &= 0xfff7;
            }
        }
    }
    if (((State_0203df40 *)data_02160098[1])->field_4e & 4) {
        if (gCameraYaw > ((State_0203df40 *)data_02160098[1])->field_4c) {
            gCameraYaw -= ((State_0203df40 *)data_02160098[1])->field_4a;
            if (*(volatile u16 *)&gCameraYaw < ((State_0203df40 *)data_02160098[1])->field_4c) {
                gCameraYaw = ((State_0203df40 *)data_02160098[1])->field_4c;
                ((State_0203df40 *)data_02160098[1])->field_4e &= 0xfffb;
            }
        } else if (gCameraYaw < ((State_0203df40 *)data_02160098[1])->field_4c) {
            gCameraYaw += ((State_0203df40 *)data_02160098[1])->field_4a;
            if (*(volatile u16 *)&gCameraYaw > ((State_0203df40 *)data_02160098[1])->field_4c) {
                gCameraYaw = ((State_0203df40 *)data_02160098[1])->field_4c;
                ((State_0203df40 *)data_02160098[1])->field_4e &= 0xfffb;
            }
        }
    }
}
#pragma pop
