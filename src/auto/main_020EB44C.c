/* 11 functions from 0x020EB180 to 0x020EC12C (main), found by ds-decomp. */
#include "common.h"
#include "sprite_transfer_animation.h"
static inline s32 has_02118f24_data(u8 *p) { s32 r = 1; if (!*(void **)(p + 12)) r = 0; return r; }
extern s32 data_02162834[3];
void func_02117be0(void *, s32);
void *func_021176b0(void *, u16);
void func_02118eec(void *, s32);
void func_02118e94(void *, s16, s16);
void func_0211a7ec(s32, u32, u32);

extern u8 *data_02160aa4;
extern void (*data_02156154)(void *);
extern s32 data_02155c3c;
void func_0210dba0(void *);
void func_0210dbe8(void *);
void func_0210c5dc(void *);
void func_0211a700(void *);
void *func_0210c594(s32, s32);
void *func_02108844(void);
void *func_0211a810(void);
void func_0211a860(void *);
void func_02108594(void *);
extern s32 func_021086d4();
extern void *func_02117630(u8 *, u32);
extern void func_0211903c(void *, void *, void *, void *, s32, s32, s32, s32, s32, s32);
void func_020ebc94(u8 *, u32, s32);
void func_020eb3dc(void);
u32 func_02124cf8(u32, u32, u32);
void func_0210db70(void *);
void func_0210dbd0(void *);
#pragma push
#pragma opt_propagation off

#pragma pop

extern void func_02005e80(char *, const char *, ...);
extern void *func_021092d8(char *);
extern char data_021518c8[], data_021518e8[], data_02151900[], data_02151918[];
extern char data_02151934[];
extern char data_02151950[];
extern char data_0215196c[];
extern char data_0215198c[];
extern char data_021519b0[];
extern char data_021519c4[];
extern char data_021519d8[];
extern char data_021519f4[];
extern char data_02151a10[];
extern char data_02151a24[];
extern char data_02151a38[];
extern char data_02151a54[];
extern char data_02151a70[];
extern char data_02151a88[];
extern char data_02151aa0[];
extern char data_02151abc[];
extern char data_02151adc[];
extern char data_02151ae8[];
extern char data_02151af4[];
extern char data_02151afc[];
extern char data_02151b04[];
extern u32 data_02160ab4;
extern s32 func_02092ab0(void *, u32);
extern u32 func_0210cd20(void *, s32);
extern void func_02108ffc(void);
extern void *func_0210a4cc(void);
extern void *func_0210a7b4(void);
extern s32 func_0210a7e4(void *, char *, s32);
extern void *func_02109b14(char *, void *);
extern void func_02009354(void *, void *);
extern void func_02009230(void *, void *);
extern void func_02117774(void *, void **);
extern void func_02118a54(void *, s32, s32, void *);
extern void *func_0210aad0(void **, char *, u32 *);
extern void *func_0210abb8(void **, char *, u32 *);
extern void *func_0210ac2c(void **, char *, u32 *);
extern void func_021093b0(void *);
extern u8 *func_02109f3c(void *);
extern void *func_020ec00c(u8 *);
#pragma optimization_level 0

#pragma optimization_level 0
#pragma scheduling off
s32 func_020eb44c(u8 *arg0, u16 arg1, s32 arg2, void *arg3, s32 arg4) {
    u8 *r8;
    char buf_list[0x1a];
    char buf_d8[50];
    char buf_a6[50];
    char buf_74[50];
    char buf_34[64];
    void *handle = NULL;
    void *v30 = NULL;
    void *v2c = NULL;
    u32 v28;
    s32 v24 = 0;
    s32 idx;

    if (arg4 == 0) {
        func_02005e80(buf_list, data_021518c8);
    } else if (arg4 == 1) {
        func_02005e80(buf_list, data_021518e8);
    } else if (arg4 == 2) {
        func_02005e80(buf_list, data_02151900);
    } else if (arg4 == 3) {
        func_02005e80(buf_list, data_02151918);
    }

    ((u32 *)&data_02160aa4)[1] = 0;
    ((u32 *)&data_02160aa4)[2] = 0;
    ((u32 *)&data_02160aa4)[3] = 0;

    handle = func_021092d8(buf_list);
    if (handle == 0) { (void)handle; }
    idx = func_02092ab0(handle, arg1);
    if (idx != -1) {
        ((u32 *)&data_02160aa4)[1] = func_0210cd20(handle, 0);
        ((u32 *)&data_02160aa4)[2] = func_0210cd20(handle, 0);
        ((u32 *)&data_02160aa4)[3] = func_0210cd20(handle, 0);
    }

    func_02108ffc();
    *(void **)(*(u8 **)(*(u8 **)(arg0 + 8) + 0x58) + 0x10) = func_0210a4cc();
    if (!arg3) {
        *(void **)(*(u8 **)(*(u8 **)(arg0 + 8) + 0x58) + 0x14) = func_0210a7b4();
    }

    if (((u32 *)&data_02160aa4)[1] != 0 && ((u32 *)&data_02160aa4)[2] != 0 && ((u32 *)&data_02160aa4)[3] != 0) {
        if (arg4 == 0) {
            func_02005e80(buf_d8, data_02151934, ((u32 *)&data_02160aa4)[1]);
            func_02005e80(buf_a6, data_02151950, ((u32 *)&data_02160aa4)[1]);
            func_02005e80(buf_74, data_0215196c, ((u32 *)&data_02160aa4)[2]);
            func_02005e80(buf_34, data_0215198c, ((u32 *)&data_02160aa4)[3]);
        } else if (arg4 == 1) {
            func_02005e80(buf_d8, data_021519b0, ((u32 *)&data_02160aa4)[1]);
            func_02005e80(buf_a6, data_021519c4, ((u32 *)&data_02160aa4)[1]);
            func_02005e80(buf_74, data_021519d8, ((u32 *)&data_02160aa4)[2]);
            func_02005e80(buf_34, data_021519f4, ((u32 *)&data_02160aa4)[3]);
        } else if (arg4 == 2) {
            func_02005e80(buf_d8, data_02151a10, ((u32 *)&data_02160aa4)[1]);
            func_02005e80(buf_a6, data_02151a24, ((u32 *)&data_02160aa4)[1]);
            func_02005e80(buf_74, data_02151a38, ((u32 *)&data_02160aa4)[2]);
            func_02005e80(buf_34, data_02151a54, ((u32 *)&data_02160aa4)[3]);
        } else if (arg4 == 3) {
            func_02005e80(buf_d8, data_02151a70, ((u32 *)&data_02160aa4)[1]);
            func_02005e80(buf_a6, data_02151a88, ((u32 *)&data_02160aa4)[1]);
            func_02005e80(buf_74, data_02151aa0, ((u32 *)&data_02160aa4)[2]);
            func_02005e80(buf_34, data_02151abc, ((u32 *)&data_02160aa4)[3]);
        }

        if (!arg3) {
            if (!func_0210a7e4(*(void **)(*(u8 **)(*(u8 **)(arg0 + 8) + 0x58) + 0x14), buf_34, 0)) {
                return 0;
            }
        } else {
            *(void **)(*(u8 **)(*(u8 **)(arg0 + 8) + 0x58) + 0x14) = arg3;
        }

        if (arg1 >= 0xfa1 && arg1 <= 0xfb4) {
            u32 v1c = 0;
            struct { unsigned long a : 4; unsigned long b : 4; unsigned long c : 24; } hdr;
            void *dst;
            u32 v10;
            u32 *src = NULL;
            func_02005e80(buf_74, data_02151adc, buf_74);
            src = func_02109b14(buf_74, &v10);
            hdr.a = 0;
            arg4 = *src & 0xf0;
            hdr.b = (s32)arg4 >> 4;
            arg4 = *src >> 8;
            hdr.c = arg4;
            dst = func_0210c594(hdr.c, data_02155c3c);
            func_02009354(src, dst);
            if (src) {
                func_0210c5dc(src);
                src = NULL;
            }
            src = dst;
            *(void **)(arg0 + 4) = NULL;
            *(void **)(arg0 + 0) = NULL;
            func_02117774(src, &v2c);
            *(s32 *)(arg0 + 0x24) = arg2;
            func_02118a54(v2c, *(s32 *)(arg0 + 0x24), 0, *(void **)(*(u8 **)(*(u8 **)(arg0 + 8) + 0x58) + 0x10));
            *(void **)(arg0 + 0) = src;
            *(void **)(arg0 + 4) = v2c;
        } else if (arg1 >= 0x1f40 && arg1 <= 0x2327) {
            u32 v0c = 0;
            struct { unsigned long a : 4; unsigned long b : 4; unsigned long c : 24; } hdr;
            void *dst;
            u32 v00;
            u32 *src = NULL;
            func_02005e80(buf_74, data_02151ae8, buf_74);
            src = func_02109b14(buf_74, &v00);
            hdr.a = 0;
            arg4 = *src & 0xf0;
            hdr.b = (s32)arg4 >> 4;
            arg4 = *src >> 8;
            hdr.c = arg4;
            dst = func_0210c594(hdr.c, data_02155c3c);
            func_02009230(src, dst);
            if (src) {
                func_0210c5dc(src);
                src = NULL;
            }
            src = dst;
            *(void **)(arg0 + 4) = NULL;
            *(void **)(arg0 + 0) = NULL;
            func_02117774(src, &v2c);
            *(s32 *)(arg0 + 0x24) = arg2;
            func_02118a54(v2c, *(s32 *)(arg0 + 0x24), 0, *(void **)(*(u8 **)(*(u8 **)(arg0 + 8) + 0x58) + 0x10));
            *(void **)(arg0 + 0) = src;
            *(void **)(arg0 + 4) = v2c;
        } else {
            *(void **)(arg0 + 4) = NULL;
            *(void **)(arg0 + 0) = NULL;
            func_02005e80(buf_74, data_02151af4, buf_74);
            v30 = func_0210aad0(&v2c, buf_74, &v28);
            *(s32 *)(arg0 + 0x24) = arg2;
            func_02118a54(v2c, *(s32 *)(arg0 + 0x24), 0, *(void **)(*(u8 **)(*(u8 **)(arg0 + 8) + 0x58) + 0x10));
            *(void **)(arg0 + 0) = v30;
            *(void **)(arg0 + 4) = v2c;
        }

        func_02108ffc();
        func_02005e80(buf_d8, data_02151afc, buf_d8);
        *(void **)(*(u8 **)(*(u8 **)(arg0 + 8) + 0x58) + 0) = func_0210abb8((void **)(*(u8 **)(*(u8 **)(arg0 + 8) + 0x58) + 4), buf_d8, &v28);
        (void)(*(u32 *)(*(u8 **)(*(u8 **)(*(u8 **)(arg0 + 8) + 0x58) + 4) + 0xc) != 0 ? 1 : 0);
        func_02108ffc();
        func_02005e80(buf_a6, data_02151b04, buf_a6);
        *(void **)(*(u8 **)(*(u8 **)(arg0 + 8) + 0x58) + 8) = func_0210ac2c((void **)(*(u8 **)(*(u8 **)(arg0 + 8) + 0x58) + 0xc), buf_a6, &v28);
        if (func_02117630(*(u8 **)(*(u8 **)(*(u8 **)(arg0 + 8) + 0x58) + 0xc), 0) == 0) { (void)handle; }
    }

    if (handle) {
        func_021093b0(handle);
        handle = NULL;
    }

    func_02108ffc();
    func_020ebc94(arg0, 0, 1);
    func_02108ffc();
    *(u8 *)(*(u8 **)(arg0 + 8) + 0x74) = 1;
    r8 = NULL;
    if (data_02160ab4 != 0) {
        r8 = func_02109f3c(*(void **)(*(u8 **)(*(u8 **)(arg0 + 8) + 0x58) + 8));
        if (!*(void **)(r8 + 0x10)) {
            *(void **)(r8 + 0x10) = func_020ec00c(arg0);
            *(void **)(arg0 + 0xc) = *(void **)(r8 + 0x10);
        }
    } else {
        *(void **)(arg0 + 0xc) = func_020ec00c(arg0);
    }
    *(u16 *)(arg0 + 0x14) |= (u16)1;
    *(u16 *)(arg0 + 0x1e) = arg1;
    return 1;
}
#pragma scheduling reset
#pragma optimization_level 4
/* Release the loaded sprite resources, owned auxiliary data, animation slot, and resource wrapper. */
void func_020ebc24(u8 *resource) {
    if (*(void **)resource != NULL) {
        func_0210c5dc(*(void **)resource);
        *(void **)resource = NULL;
    }
    *(u32 *)(resource + 4) = 0;
    if ((*(u16 *)(resource + 0x14) & 1) && *(void **)(resource + 0xc) != NULL) {
        func_0210c5dc(*(void **)(resource + 0xc));
        *(void **)(resource + 0xc) = NULL;
    }
    *(void **)(resource + 0xc) = NULL;
    func_0211a860(*(void **)(resource + 0x10));
    func_02108594(*(void **)(resource + 8));
    if (resource != NULL) {
        func_0210c5dc(resource);
    }
}

/* Initialize a sprite's cell animation sequence and its texture transfer. */
void func_020ebc94(u8 *sprite, u32 sequenceIndex, s32 unused) {
    u8 *image = *(u8 **)(sprite + SPRITE_TRANSFER_IMAGE);
    u8 *resources = *(u8 **)(*(u8 **)(sprite + SPRITE_TRANSFER_ANIMATION) + SPRITE_TRANSFER_RESOURCES);
    void *sequence = func_02117630(*(u8 **)(resources + SPRITE_TRANSFER_SEQUENCE_BANK), sequenceIndex);

    func_0211903c(*(u8 **)(sprite + SPRITE_TRANSFER_ANIMATION), sequence, *(void **)(resources + SPRITE_TRANSFER_CELL_BANK), *(void **)(sprite + SPRITE_TRANSFER_HANDLE),
                  *(s32 *)(sprite + SPRITE_TRANSFER_DESTINATION), SPRITE_TRANSFER_UNUSED_DESTINATION, SPRITE_TRANSFER_UNUSED_DESTINATION, 0,
                  *(s32 *)(image + SPRITE_TRANSFER_TEXTURE_SOURCE), *(s32 *)(image + SPRITE_TRANSFER_SOURCE_BYTES));
}

#pragma optimization_level 3
s32 func_020ebcfc(u8 *sprite, u32 sequenceIndex, s32 unused) {
    /* Apply a sequence only when its index exists and it contains animation frames. */
    u8 *animation = *(u8 **)(sprite + SPRITE_TRANSFER_ANIMATION);
    u8 *resources = *(u8 **)(animation + SPRITE_TRANSFER_RESOURCES);
    s32 emptySequence;
    if (**(u16 **)(resources + SPRITE_TRANSFER_SEQUENCE_BANK) <= sequenceIndex) return 0;
    emptySequence = (func_021086d4(animation, sequenceIndex) == 0);
    if (emptySequence != 0) return 0;
    func_020ebc94(sprite, sequenceIndex, unused);
    return 1;
}
#pragma optimization_level 4
/* Play the sequence mapped to a sprite state when its mapping and animation data are valid. */
s32 func_020ebd5c(u8 *sprite, s32 stateIndex) {
    u8 *stateMap = *(u8 **)(sprite + SPRITE_STATE_MAP);
    if (stateMap != NULL) {
        if (*(u16 *)(*(u8 **)(*(u8 **)(*(u8 **)(sprite + SPRITE_STATE_CONTROLLER) + SPRITE_ANIMATION_RESOURCES) + SPRITE_ANIMATION_BANK)) <= stateIndex * 2) {
            return 0;
        }
        switch (stateMap[stateIndex * SPRITE_STATE_ENTRY_BYTES]) {
        case SPRITE_STATE_UNAVAILABLE:
            return 0;
        case SPRITE_STATE_KIND_1:
            return func_020ebcfc(sprite, *(u16 *)(stateMap + stateIndex * SPRITE_STATE_ENTRY_BYTES + SPRITE_STATE_SEQUENCE_OFFSET), 1);
        case SPRITE_STATE_KIND_3:
            return func_020ebcfc(sprite, *(u16 *)(stateMap + stateIndex * SPRITE_STATE_ENTRY_BYTES + SPRITE_STATE_SEQUENCE_OFFSET), 1);
        }
    }
    return 0;
}

/* Advance a sprite cell animation, apply its frame transform, and update transfer data. */
void func_020ebddc(u8 *sprite, s32 advance)
{
  s32 one = 1;
  s32 zero = 0;
  s32 frameChanged;
  int flagMask;
  u8 *animation = *((u8 **) (sprite + 8));
  s32 tickDelta;
  if (!advance)
  {
    return;
  }
  tickDelta = (*((s32 *) (animation + CELL_ANIM_TICK))) << data_02162834[0];
  frameChanged = zero;
  *((s32 *) (sprite + 32)) = frameChanged;
  if (*((s32 *) (animation + CELL_ANIM_PLAYING)))
  {
    s32 elapsedStep = (s32) (((((long long) (*((s32 *) (animation + CELL_ANIM_RATE)))) * tickDelta) + 0x800) >> 12);
    if (elapsedStep < 0)
    {
      elapsedStep = -elapsedStep;
    }
    *((s32 *) (animation + CELL_ANIM_ELAPSED)) += elapsedStep;
    while ((*((s32 *) (animation + CELL_ANIM_PLAYING))) && ((*((s32 *) (animation + CELL_ANIM_ELAPSED))) >= ((*((u16 *) ((*((u8 **) animation)) + 4))) << 12)))
    {
      s32 atEnd;
      s32 playMode;
      u8 *sequence;
      s32 forward;
      *((s32 *) (animation + CELL_ANIM_ELAPSED)) -= (*((u16 *) ((*((u8 **) animation)) + 4))) << 12;
      frameChanged = one;
      *((u32 *) animation) += 8;
      forward = (*((s32 *) (animation + CELL_ANIM_RATE))) > zero;
      if (forward ^ (*((s32 *) (animation + CELL_ANIM_REVERSE))))
      {
        sequence = *((u8 **) (animation + CELL_ANIM_SEQUENCE));
        if ((*((u8 **) animation)) >= ((*((u8 **) (sequence + 12))) + ((*((u16 *) sequence)) * 8)))
        {
          atEnd = one;
        }
        else
        {
          atEnd = zero;
        }
      }
      else
      {
        sequence = *((u8 **) (animation + CELL_ANIM_SEQUENCE));
        if ((*((u8 **) animation)) <= (((*((u8 **) (sequence + 12))) + ((*((u16 *) (sequence + 2))) * 8)) - 8))
        {
          atEnd = one;
        }
        else
        {
          atEnd = zero;
        }
      }
      if (sprite)
      {
        *((s32 *) (sprite + 32)) = atEnd;
      }
      if (atEnd)
      {
        playMode = *((s32 *) (animation + CELL_ANIM_PLAY_MODE));
        if (!playMode)
        {
          playMode = *((s32 *) ((*((u8 **) (animation + CELL_ANIM_SEQUENCE))) + 8));
        }
        if ((playMode == CELL_SEQUENCE_LOOP) || (playMode == CELL_SEQUENCE_LOOP_REVERSE))
        {
          sequence = *((u8 **) (animation + CELL_ANIM_SEQUENCE));
          *((u8 **) animation) = (*((u8 **) (sequence + 12))) + ((*((u16 *) (sequence + 2))) * 8);
          *((s32 *) (animation + CELL_ANIM_ELAPSED)) = zero;
          func_02117be0(animation, zero);
        }
        else
        {
          *((s32 *) (animation + CELL_ANIM_PLAYING)) = zero;
        }
        if ((*((u8 **) animation)) > (((*((u8 **) ((*((u8 **) (animation + CELL_ANIM_SEQUENCE))) + 12))) + ((*((u16 *) (*((u8 **) (animation + CELL_ANIM_SEQUENCE))))) * 8)) - 8))
        {
          *((u8 **) animation) = ((*((u8 **) ((*((u8 **) (animation + CELL_ANIM_SEQUENCE))) + 12))) + ((*((u16 *) (*((u8 **) (animation + CELL_ANIM_SEQUENCE))))) * 8)) - 8;
        }
        else if ((*((u8 **) animation)) < (*((u8 **) ((*((u8 **) (animation + CELL_ANIM_SEQUENCE))) + 12))))
        {
          *((u8 **) animation) = *((u8 **) ((*((u8 **) (animation + CELL_ANIM_SEQUENCE))) + 12));
        }
      }
    }
  }
  if (frameChanged && (*((u16 *) ((*((u8 **) animation)) + 4))))
  {
    u8 *frame = *(*((u8 ***) animation));
    u8 *cellBank = *((u8 **) (animation + CELL_ANIM_BANK));
    u8 sequenceFlags;
    s32 hasTransfer;
    *((void **) (animation + CELL_ANIM_CURRENT_CELL)) = func_021176b0(cellBank, *((u16 *) frame));
    flagMask = 255;
    sequenceFlags = (*((u32 *) ((*((u8 **) (animation + CELL_ANIM_SEQUENCE))) + 4))) & flagMask;
    func_02118eec(animation + CELL_ANIM_TRANSFORM, 1);
    if (sequenceFlags)
    {
      func_02118e94(animation + CELL_ANIM_TRANSFORM, *((s16 *) (frame + 4)), *((s16 *) (frame + 6)));
    }
    hasTransfer = has_02118f24_data(cellBank);
    if (hasTransfer)
    {
      hasTransfer = (u32) ((*((s32 *) (animation + CELL_ANIM_TRANSFER_HANDLE))) != (-1));
      if (hasTransfer == 0)
      {
        goto done;
      }
      if (hasTransfer)
      {
        u32 *transferEntry = (u32 *) ((*((u8 **) ((*((u8 **) (cellBank + 12))) + 4))) + ((*((u16 *) frame)) * 8));
        func_0211a7ec(*((volatile s32 *) (animation + CELL_ANIM_TRANSFER_HANDLE)), transferEntry[0], transferEntry[1]);
      }
    }
  }
  done:
  ;
}

s32 func_020020bc(s32,s32);
s32 func_02002080(s32,s32);
void *func_020ec00c(u8 *object) {
    /* Build two-entry groups with a presence mask and the first resource index. */
    u8 *groups;
    s32 groupIndex;
    s32 groupCount;
    u16 resourceCount = **(u16 **)(*(u8 **)(*(u8 **)(object + 8) + 0x58) + 12);
    s32 partialGroup = func_020020bc(resourceCount, 2) != 0;
    groupCount = func_02002080(resourceCount, 2);
    groupCount = (u16)(groupCount + partialGroup);
    groups = func_0210c594(groupCount * 4, data_02155c3c);
    u8 *group = groups;
    for (groupIndex = 0; groupIndex < groupCount; groupIndex++, group += 4) {
        s32 memberBit = 0;
        u16 resourceIndex = groupIndex * 2;
        *(u16 *)(group + 2) = resourceIndex;
        group[0] = 0;
        for (; memberBit < 2; resourceIndex++, memberBit++) {
            if (resourceCount <= resourceIndex) break;
            {
                s32 missing = func_021086d4(*(void **)(object + 8), resourceIndex) == 0;
                if (!missing) group[0] |= (u8)(1 << memberBit);
            }
        }
    }
    return groups;
}

