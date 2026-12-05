/* 25 functions from 0x0210A7E4 to 0x0210B7A4 (main), found by ds-decomp. */
#include "common.h"
#include "model_instance.h"
typedef struct { u32 flags; u8 pad4[0x30]; u32 field34, field38; } Header_0210b4cc;
static inline void Set34_0210b4cc(Header_0210b4cc *p, u32 value) {
p->field34=value;
if(!p->field38)p->flags &= ~1;
}
static inline void Set38_0210b4cc(Header_0210b4cc *p, u32 value) {
p->field38=value;
if(!p->field38)p->flags &= ~1;
}
extern u8 data_02155c00[];
extern void (*data_02156154)(u32);
extern void func_02005e80(void *,void *,...);
extern void *func_0210ab44(void *,s32,s32);
extern u32 func_0210f20c(void *,u32,u32,u32);
extern void func_0210e3dc(void);
extern s32 func_0211860c(void *,s32);
extern u32 func_02118600(void *,s32);

extern u8 data_02155c08[8];
extern u8 data_02155c10[8];
extern void *data_0215615c;
extern void func_0210c5dc(void *);
extern void *func_02109b14(s32, s32);
extern s32 func_02109f84(void *);
extern s32 func_02117774(void *, void *);
extern s32 func_021178d4(void *, void *);
extern void *func_02117904(void *, u32);
extern void *func_0210eb98(void *, s32);
extern s32 func_0210f3ec(void *, s32);
extern void *func_0210a7b4(void);
extern s32 func_0210a7e4(void *, s32, s32);
extern void func_0210f3ac(void *, void *, s32);
extern u32 data_02155c3c;
extern void *func_0210c518(u32, u32);
void func_0210b0ac(u8 *);
extern void func_0210b848(void *);
extern void func_02006dc4(u32, u32);
extern u32 *func_0210a4b4(void);
extern u32 *func_0210a4c0(void);
extern void func_0211883c(void *, u32, s32, u32);
extern void func_02118624(void *, u32, s32, u32);
extern s32 func_02117878(void *, u32 *);
extern void func_02118d0c(void *, u32, s32, s32, u32);
extern void func_02118c14(void *, s32, s32, u32);
extern void func_02008e68(s32, void *, u32);
extern void func_0210afcc(void *);
extern void func_021167ac(void *, s32);
extern void func_0210dae0(void *);
extern u32 data_02155c18[];
extern u8 data_02162618[];
extern u8 data_02162624[];
extern u8 data_02162648[];
extern void func_02120bb0(void *);
static inline void call_bb0_0210b27c(u8 *field, void *data) { func_02120bb0(data); }
extern u8 *func_02120fe4(s32, s32);
extern u8 *func_02120b8c(void *, u8 *, u32);

typedef struct {
    u16 bit0 : 1;
    u16 bit1 : 1;
    u16 bit2 : 1;
    u16 bit3 : 1;
    u16 bit4 : 1;
    u16 bit5 : 1;
    u16 bit6 : 1;
    u16 bit7 : 1;
    u16 bit8 : 1;
    u16 pad9 : 7;
} Flags_0210afcc;

typedef struct {
    u8 pad[0x80];
    u16 arr[0x10];
    u16 pad_a0;
    u16 unkA2;
    Flags_0210afcc flags;
} Unk_0210afcc;
typedef struct { u8 pad[0x100]; Unk_0210afcc sub; } Unk_0210b300;

extern void func_0210b300();
extern u8 data_02170248[];
extern void func_02120754(void *,s32,s32,u32);
extern void func_021205ec(u32,const void *,u32);
extern void func_0211e078(void *);

extern s32 func_021177c0(void *, void *);

extern u32 func_0210f170(void *, u32, s32, s32);
extern void func_0210e3dc(void);
extern s32 func_021185c0(void *, s32);
extern u32 func_021185b8(void *, s32);

extern void func_0210af80(void);
#pragma push
#pragma peephole off

#pragma pop

/* Initialize a model instance's render object and prepend it to the draw registry. */
void func_0210b080(u8 *modelInstance) {
    void **registryEntry;
    func_0210b0ac(modelInstance);
    registryEntry = func_0210c518(MODEL_DRAW_ENTRY_BYTES, data_02155c3c);
    *registryEntry = modelInstance;
    func_0210b848(registryEntry);
}

extern void func_0211cac0(u8 *, u32);
extern void func_0211cd78(u8 *);
extern s32 func_0211783c(void *, void *);
extern s32 func_02117674(void *, void *);
extern s32 func_021174e4(void *, void *);
void func_0210b0ac(u8 *arg0) {
    func_0211cac0(arg0, *(u32 *)(arg0 + 0x54));
    func_0211cd78(arg0);
}

/* Allocate and attach the first animation from a resource file to model slot A. */
s32 func_0210b0c8(u8 *modelInstance, s32 resourceFile) {
    u8 *animationResource;
    s32 attached;
    attached = 0;
    animationResource = func_02120fe4(resourceFile, 0);
    if (animationResource != NULL) {
        u8 *animationObject = func_02120b8c(data_02162648, animationResource, *(u32 *)(modelInstance + MODEL_INSTANCE_MODEL));
        *(u8 **)(modelInstance + MODEL_INSTANCE_ANIMATION_A) = animationObject;
        func_0211ca28(animationObject, animationResource, *(u32 *)(modelInstance + MODEL_INSTANCE_MODEL), *(u32 *)(modelInstance + MODEL_INSTANCE_TEXTURE));
        func_0211cc30(modelInstance, *(u8 **)(modelInstance + MODEL_INSTANCE_ANIMATION_A));
        *(u32 *)(modelInstance + MODEL_INSTANCE_RESOURCE_120) = resourceFile;
        attached = 1;
    }
    return attached;
}

/* Allocate and attach the first animation from a resource file to model slot B. */
s32 func_0210b130(u8 *modelInstance, s32 resourceFile) {
    u8 *animationResource;
    s32 attached;
    attached = 0;
    animationResource = func_02120fe4(resourceFile, 0);
    if (animationResource != NULL) {
        u8 *animationObject = func_02120b8c(data_02162648, animationResource, *(u32 *)(modelInstance + MODEL_INSTANCE_MODEL));
        *(u8 **)(modelInstance + MODEL_INSTANCE_ANIMATION_B) = animationObject;
        func_0211ca28(animationObject, animationResource, *(u32 *)(modelInstance + MODEL_INSTANCE_MODEL), *(u32 *)(modelInstance + MODEL_INSTANCE_TEXTURE));
        func_0211cc30(modelInstance, *(u8 **)(modelInstance + MODEL_INSTANCE_ANIMATION_B));
        *(u32 *)(modelInstance + MODEL_INSTANCE_RESOURCE_124) = resourceFile;
        attached = 1;
    }
    return attached;
}

#pragma push
#pragma optimization_level 2
/* Start each inactive animation slot at the requested frame and playback mode. */
void func_0210b198(Unk_0210b300 *instance, u16 animationIndex, u32 startFrame, s32 loop, s32 reverse) {
    u32 *animationFrame = *(u32 **)((u8 *)instance + MODEL_INSTANCE_ANIMATION_A);
    if (animationFrame) {
        if (!instance->sub.flags.bit3) {
            instance->sub.flags.bit3 = 1;
            ((volatile Flags_0210afcc *)&instance->sub.flags)->bit5 = (u16)loop;
            instance->sub.unkA2 = animationIndex;
            instance->sub.flags.bit7 = (u16)reverse;
            *animationFrame = startFrame;
        }
    }
    animationFrame = *(u32 **)&instance->sub;
    if (animationFrame) {
        if (!instance->sub.flags.bit4) {
            *(volatile u16 *)&instance->sub.flags = *(u16 *)&instance->sub.flags | 0x10;
            instance->sub.flags.bit3 = 1;
            instance->sub.flags.bit5 = (u16)loop;
            instance->sub.unkA2 = animationIndex;
            instance->sub.flags.bit7 = (u16)reverse;
            *animationFrame = startFrame;
        }
    }
}
#pragma pop
extern void func_0211cd24(u8 *, u8 *);
extern void func_02120bb0(void *);
/* Detach both model animations, optionally free them, and clear their playback-active flags. */
u8 *func_0210b27c(u8 *instance, s32 freeAnimations) {
    if (*(u8 **)(instance + MODEL_INSTANCE_ANIMATION_A) != NULL) {
        func_0211cd24(instance, *(u8 **)(instance + MODEL_INSTANCE_ANIMATION_A));
    }
    if (*(u8 **)(instance + MODEL_INSTANCE_ANIMATION_B) != NULL) {
        func_0211cd24(instance, *(u8 **)(instance + MODEL_INSTANCE_ANIMATION_B));
    }
    if (freeAnimations != 0) {
        if (*(u8 **)(instance + MODEL_INSTANCE_ANIMATION_A) != NULL) {
            ((void (*)(void *, u8 *))func_02120bb0)(data_02162648, *(u8 **)(instance + MODEL_INSTANCE_ANIMATION_A));
        }
        if (*(u8 **)(instance + MODEL_INSTANCE_ANIMATION_B) != NULL) {
            ((void (*)(void *, u8 *))func_02120bb0)(data_02162648, *(u8 **)(instance + MODEL_INSTANCE_ANIMATION_B));
        }
    }
    {
        u8 *animationSlotB = instance + MODEL_INSTANCE_ANIMATION_B;
        *(volatile u16 *)(animationSlotB + MODEL_INSTANCE_ANIMATION_FLAGS_FROM_B) &= ~MODEL_INSTANCE_ANIMATION_A_ACTIVE;
        *(volatile u16 *)(animationSlotB + MODEL_INSTANCE_ANIMATION_FLAGS_FROM_B) &= ~MODEL_INSTANCE_ANIMATION_B_ACTIVE;
        return animationSlotB;
    }
}

#pragma opt_propagation off
void func_0210b300(u8 *instance) {
/* Advance the active animation, fire callbacks, and draw the model with its attributes. */
u32 zero=0;
s32 *animation;
u8 *modelResource;
u32 scale[3];
u32 polygonAttributes;
if(!((Unk_0210b300 *)instance)->sub.flags.bit0)return;
animation=(*(s32 ***)(instance+0x140))[((Unk_0210b300 *)instance)->sub.unkA2];
if(animation && ((Unk_0210b300 *)instance)->sub.flags.bit3) {
if(*(void **)(instance+0x1b0)) {(*(void (**)(u32))(instance+0x1b0))(*(u32 *)(instance+0x1ac));*(u32 *)(instance+0x1b0)=zero;}
if(!((Unk_0210b300 *)instance)->sub.flags.bit7) {
s32 endFrame=(*(u16 *)((u8 *)animation[2]+4)<<12);
animation[0]+=*(s32 *)(instance+0x104);
if(animation[0]>=endFrame) {
if(((Unk_0210b300 *)instance)->sub.flags.bit5)animation[0]=zero;
else {func_0210b27c(instance,zero);if(*(void **)(instance+0x1b4)) {(*(void (**)(u32))(instance+0x1b4))(*(u32 *)(instance+0x1ac));*(u32 *)(instance+0x1b4)=zero;}}
}
} else {
animation[0]-=*(s32 *)(instance+0x104);
if(animation[0]<=0) {
if(((Unk_0210b300 *)instance)->sub.flags.bit5)animation[0]=*(u16 *)((u8 *)animation[2]+4)<<12;
else {func_0210b27c(instance,zero);if(*(void **)(instance+0x1b4)) {(*(void (**)(u32))(instance+0x1b4))(*(u32 *)(instance+0x1ac));*(u32 *)(instance+0x1b4)=zero;}}
}
}
}
modelResource=*(u8 **)(instance+0x108);
if(modelResource) {
func_02120754(modelResource,0,0,*(u32 *)(instance+0x10c));
scale[2]=scale[1]=scale[0]=*(u32 *)(*(u8 **)(modelResource+4)+0x1c);
func_021205ec(0x1b,scale,3);
}
func_021205ec(0x17,data_02170248,12);
zero=*(u32 *)(instance+0x130);
polygonAttributes=((*(u32 *)(instance+0x12c)<<4)|*(s8 *)(instance+0x128)|(zero<<6)|*(u32 *)(instance+0x138))|(*(s8 *)(instance+0x134)<<24)|(*(s8 *)(instance+0x135)<<16);
func_021205ec(0x29,&polygonAttributes,1);
func_0211e078(instance);
}
#pragma opt_propagation on
static inline void FreeArrays_0210b4cc(u8 *p, s32 count) { s32 i;
i=0;

for(;i<count;i++) {
if((*(void ***)(p+0x140))[i]) {((void (*)(void *,void *))func_02120bb0)(data_02162648,(*(void ***)(p+0x140))[i]);(*(void ***)(p+0x140))[i]=0;}
if((*(void ***)(p+0x144))[i]) {((void (*)(void *,void *))func_02120bb0)(data_02162648,(*(void ***)(p+0x144))[i]);(*(void ***)(p+0x144))[i]=0;}
if((*(void ***)(p+0x148))[i]) {((void (*)(void *,void *))func_02120bb0)(data_02162648,(*(void ***)(p+0x148))[i]);(*(void ***)(p+0x148))[i]=0;}
if((*(void ***)(p+0x14c))[i]) {((void (*)(void *,void *))func_02120bb0)(data_02162648,(*(void ***)(p+0x14c))[i]);(*(void ***)(p+0x14c))[i]=0;}
if((*(void ***)(p+0x150))[i]) {((void (*)(void *,void *))func_02120bb0)(data_02162648,(*(void ***)(p+0x150))[i]);(*(void ***)(p+0x150))[i]=0;}
if((*(void ***)(p+0x154))[i]) {func_0210c5dc((*(void ***)(p+0x154))[i]);(*(void ***)(p+0x154))[i]=0;}
if((*(void ***)(p+0x158))[i]) {func_0210c5dc((*(void ***)(p+0x158))[i]);(*(void ***)(p+0x158))[i]=0;}
if((*(void ***)(p+0x15c))[i]) {func_0210c5dc((*(void ***)(p+0x15c))[i]);(*(void ***)(p+0x15c))[i]=0;}
if((*(void ***)(p+0x160))[i]) {func_0210c5dc((*(void ***)(p+0x160))[i]);(*(void ***)(p+0x160))[i]=0;}
if((*(void ***)(p+0x164))[i]) {func_0210c5dc((*(void ***)(p+0x164))[i]);(*(void ***)(p+0x164))[i]=0;}
}
}
/* Detach animations and release a model instance, its VRAM, and owned resources. */
void func_0210b4cc(u8 *instance)
{
  s32 animationCount;
  long animationIndex;
  u8 *instanceAlias;
  if ((*((void **) (instance + MODEL_INSTANCE_MODEL_RESOURCE))) && (!func_02109f84(*((void **) (instance + MODEL_INSTANCE_MODEL_RESOURCE)))))
  {
    s32 zero = 0;
    func_02120a68(*((void **) (instance + MODEL_INSTANCE_MODEL_RESOURCE)));
  }
  Set34_0210b4cc((Header_0210b4cc *) instance, 0);
  Set38_0210b4cc((Header_0210b4cc *) instance, 0);
  if (*((void **) (instance + MODEL_INSTANCE_ANIMATION_A)))
  {
    func_0211cd24(instance, *((void **) (instance + MODEL_INSTANCE_ANIMATION_A)));
  }
  func_0211cd78(instance);
  if (*((void **) (instance + MODEL_INSTANCE_ANIMATION_B)))
  {
    func_0211cd24(instance, *((void **) (instance + MODEL_INSTANCE_ANIMATION_B)));
  }
  func_0211cd78(instance);
  animationIndex = 0;
  animationCount = instance[MODEL_INSTANCE_ANIMATION_COUNT];
  for (; animationIndex < animationCount; animationIndex++)
  {
    if ((*((void ***) (instance + MODEL_INSTANCE_ANIMATION_OBJECTS_0)))[animationIndex])
    {
      ((void (*)(void *, void *)) func_02120bb0)(data_02162648, (*((void ***) (instance + MODEL_INSTANCE_ANIMATION_OBJECTS_0)))[animationIndex]);
      (*((void ***) (instance + MODEL_INSTANCE_ANIMATION_OBJECTS_0)))[animationIndex] = 0;
    }
    if ((*((void ***) (instance + MODEL_INSTANCE_ANIMATION_OBJECTS_1)))[animationIndex])
    {
      ((void (*)(void *, void *)) func_02120bb0)(data_02162648, (*((void ***) (instance + MODEL_INSTANCE_ANIMATION_OBJECTS_1)))[animationIndex]);
      (*((void ***) (instance + MODEL_INSTANCE_ANIMATION_OBJECTS_1)))[animationIndex] = 0;
    }
    if ((*((void ***) (instance + MODEL_INSTANCE_ANIMATION_OBJECTS_2)))[animationIndex])
    {
      ((void (*)(void *, void *)) func_02120bb0)(data_02162648, (*((void ***) (instance + MODEL_INSTANCE_ANIMATION_OBJECTS_2)))[animationIndex]);
      (*((void ***) (instance + MODEL_INSTANCE_ANIMATION_OBJECTS_2)))[animationIndex] = 0;
    }
    instanceAlias = instance;
    if ((*((void ***) (instance + MODEL_INSTANCE_ANIMATION_OBJECTS_3)))[animationIndex])
    {
      ((void (*)(void *, void *)) func_02120bb0)(data_02162648, (*((void ***) (instance + MODEL_INSTANCE_ANIMATION_OBJECTS_3)))[animationIndex]);
      (*((void ***) (instance + MODEL_INSTANCE_ANIMATION_OBJECTS_3)))[animationIndex] = 0;
    }
    if ((*((void ***) (instance + MODEL_INSTANCE_ANIMATION_OBJECTS_4)))[animationIndex])
    {
      ((void (*)(void *, void *)) func_02120bb0)(data_02162648, (*((void ***) (instance + MODEL_INSTANCE_ANIMATION_OBJECTS_4)))[animationIndex]);
      (*((void ***) (instance + MODEL_INSTANCE_ANIMATION_OBJECTS_4)))[animationIndex] = 0;
    }
    if ((*((void ***) (instance + MODEL_INSTANCE_ANIMATION_RESOURCES_0)))[animationIndex])
    {
      func_0210c5dc((*((void ***) (instance + MODEL_INSTANCE_ANIMATION_RESOURCES_0)))[animationIndex]);
      (*((void ***) (instance + MODEL_INSTANCE_ANIMATION_RESOURCES_0)))[animationIndex] = 0;
    }
    if ((*((void ***) (instanceAlias + MODEL_INSTANCE_ANIMATION_RESOURCES_1)))[animationIndex])
    {
      func_0210c5dc((*((void ***) (instance + MODEL_INSTANCE_ANIMATION_RESOURCES_1)))[animationIndex]);
      (*((void ***) (instance + MODEL_INSTANCE_ANIMATION_RESOURCES_1)))[animationIndex] = 0;
    }
    if ((*((void ***) (instance + MODEL_INSTANCE_ANIMATION_RESOURCES_2)))[animationIndex])
    {
      func_0210c5dc((*((void ***) (instance + MODEL_INSTANCE_ANIMATION_RESOURCES_2)))[animationIndex]);
      (*((void ***) (instance + MODEL_INSTANCE_ANIMATION_RESOURCES_2)))[animationIndex] = 0;
    }
    if ((*((void ***) (instance + MODEL_INSTANCE_ANIMATION_RESOURCES_3)))[animationIndex])
    {
      func_0210c5dc((*((void ***) (instance + MODEL_INSTANCE_ANIMATION_RESOURCES_3)))[animationIndex]);
      (*((void ***) (instance + MODEL_INSTANCE_ANIMATION_RESOURCES_3)))[animationIndex] = 0;
    }
    if ((*((void ***) (instance + MODEL_INSTANCE_ANIMATION_RESOURCES_4)))[animationIndex])
    {
      func_0210c5dc((*((void ***) (instance + MODEL_INSTANCE_ANIMATION_RESOURCES_4)))[animationIndex]);
      (*((void ***) (instance + MODEL_INSTANCE_ANIMATION_RESOURCES_4)))[animationIndex] = 0;
    }
  }

  if (*((void **) (instance + MODEL_INSTANCE_ANIMATION_OBJECTS_0)))
  {
    func_0210c5dc(*((void **) (instance + MODEL_INSTANCE_ANIMATION_OBJECTS_0)));
    *((void **) (instance + MODEL_INSTANCE_ANIMATION_OBJECTS_0)) = 0;
  }
  if (*((void **) (instance + MODEL_INSTANCE_ANIMATION_A)))
  {
    func_0210c5dc(*((void **) (instance + MODEL_INSTANCE_ANIMATION_A)));
    *((void **) (instance + MODEL_INSTANCE_ANIMATION_A)) = 0;
  }
  if (*((void **) (instance + MODEL_INSTANCE_ANIMATION_B)))
  {
    func_0210c5dc(*((void **) (instance + MODEL_INSTANCE_ANIMATION_B)));
    *((void **) (instance + MODEL_INSTANCE_ANIMATION_B)) = 0;
  }
  if (*((void **) (instance + MODEL_INSTANCE_MODEL_RESOURCE)))
  {
    func_0210c5dc(*((void **) (instance + MODEL_INSTANCE_MODEL_RESOURCE)));
    *((void **) (instance + MODEL_INSTANCE_MODEL_RESOURCE)) = 0;
  }
  if (*((void **) (instance + MODEL_INSTANCE_RESOURCE_11C)))
  {
    func_0210c5dc(*((void **) (instance + MODEL_INSTANCE_RESOURCE_11C)));
    *((void **) (instance + MODEL_INSTANCE_RESOURCE_11C)) = 0;
  }
  if (*((void **) (instance + MODEL_INSTANCE_RESOURCE_120)))
  {
    func_0210c5dc(*((void **) (instance + MODEL_INSTANCE_RESOURCE_120)));
    *((void **) (instance + MODEL_INSTANCE_RESOURCE_120)) = 0;
  }
  if (*((void **) (instance + MODEL_INSTANCE_RESOURCE_124)))
  {
    func_0210c5dc(*((void **) (instance + MODEL_INSTANCE_RESOURCE_124)));
    *((void **) (instance + MODEL_INSTANCE_RESOURCE_124)) = 0;
  }
  if (instance)
  {
    func_0210c5dc(instance);
  }
}

extern void func_021167ac(void *, s32);
extern void func_0210dae0(void *);
extern u32 data_02155c18[];
extern u8 data_02162618[];
extern u8 data_02162624[];
extern u8 data_02162648[];
extern u8 *func_02120fe4(s32, s32);
extern u8 *func_02120b8c(void *, u8 *, u32);
void func_0210b750(u32 priority) {
    /* Initialize the model draw list and register its draw task at the requested priority. */
    u32 drawCallback;
    func_021167ac(data_02162624 - MODEL_DRAW_LIST_HEADER_BYTES, MODEL_DRAW_INSTANCE_LINK);
    drawCallback = data_02155c18[0];
    if (drawCallback == 0) {
        drawCallback = (u32)func_0210af80;
        data_02155c18[0] = drawCallback;
    }
    *(u32 *)(data_02162618 + MODEL_DRAW_TASK_CALLBACK) = drawCallback;
    *(u32 *)(data_02162618 + MODEL_DRAW_TASK_PRIORITY) = priority;
    func_0210dae0(data_02162624);
}

