/* 12 functions from 0x020C55BC to 0x020C641C (main), found by ds-decomp. */
#include "common.h"
#include "scene_setup.h"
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
void func_020c55bc(void) {
 u8 *g=data_021600e4;
 s32 three=3,two=2,one=1,zero=0;
 u8 *cur=(u8 *)func_020a5f14(g+0x124,*(u16 *)(g+0xd4));
 u8 *p;
 switch(g[0xe0]) {
 case 0:
 if(!func_020a6dd8(three,14)) {
 p=func_020a7154(101);
 if((data_021626a8&0x400)||func_020a6d54(p)) {
 func_020a6dd8(one,one);*(u16 *)(p+0x30)|=2;*(u16 *)(g+0x13f2)=one;g[0xe0]=two;func_0210d27c(11);
 }}
 if(!func_020a6dd8(3,13)) {
 p=func_020a7154(102);
 if((data_021626a8&8)||func_020a6d54(p)) {
 func_020a6dd8(1,two);*(u16 *)(p+0x30)|=2;*(u16 *)(g+0x13f2)=two;g[0xe0]=two;func_0210d27c(11);
 }}
 if(!func_020a6dd8(3,11)) {
 p=func_020a7154(103);
 if(((data_021626a8&0x800)||func_020a6d54(p)) && (*(u32 *)(data_02160200+0x18)&1)) {
 func_020a6dd8(1,4);*(u16 *)(g+0x13f2)=three;g[0xe0]=two;func_0210d27c(11);
 }}
 if(!func_020a6dd8(3,15)) {
 if(!(*(u16 *)(g+0x19c)&16)) {
 *(u16 *)(g+0x19c)|=16;
 p=func_020a6360(g+0x118,cur[24]);if(p && *(u32 *)(p+0x18))*(u16 *)(g+0x19c)|=1;
p=func_020a6360(g+0x118,cur[25]);if(p && *(u32 *)(p+0x18))*(u16 *)(g+0x19c)|=2;
p=func_020a6360(g+0x118,cur[26]);if(p && *(u32 *)(p+0x18))*(u16 *)(g+0x19c)|=4;
p=func_020a6360(g+0x118,cur[27]);if(p && *(u32 *)(p+0x18))*(u16 *)(g+0x19c)|=8;
 }
 if(!*(u32 *)(g+0x30)) {
 s32 hit=0;
 if(data_021628f8) {
 s32 tx=data_02162908[0];
 s32 x=*(s32 *)(g+0x1ac)>>12;
 if(x-10<=tx && tx<x+10) {
 s32 ty=data_02162908[1];
 s32 y=*(s32 *)(g+0x1b0)>>12;
 if(y-30<=ty && ty<y)hit=1;
 }}
 if(data_021626a8&1)hit=1;
 if(hit) {
 func_020a6dd8(one,8);
 *(u16 *)(data_02160204+0x72)=*(u16 *)((u8 *)data_021600e4+0xd4);
 data_02160204[0x85]=one;func_02065cb8(2);
 *(u32 *)((u8 *)data_021600e4+0x30)=one;func_0210d27c(11);return;
 }}
 {s32 mask=func_020c5f08();
 if((*(u16 *)(g+0x19c)&1) && (mask&1)) {*(u8 **)(g+0xd8)=func_020a6360(g+0x118,cur[24]);g[0xe0]=one;func_0210d27c(2);}
if((*(u16 *)(g+0x19c)&2) && (mask&2)) {*(u8 **)(g+0xd8)=func_020a6360(g+0x118,cur[25]);g[0xe0]=one;func_0210d27c(2);}
if((*(u16 *)(g+0x19c)&4) && (mask&4)) {*(u8 **)(g+0xd8)=func_020a6360(g+0x118,cur[26]);g[0xe0]=one;func_0210d27c(2);}
if((*(u16 *)(g+0x19c)&8) && (mask&8)) {*(u8 **)(g+0xd8)=func_020a6360(g+0x118,cur[27]);g[0xe0]=one;func_0210d27c(2);}
 }
 if(g[0xe0]==1) {
 u8 *link=*(u8 **)(g+0xd8);
 u8 *a,*b;
 if(!link){g[0xe0]=zero;return;}
 func_020a5cd4(*(void **)(g+0x18c));*(u16 *)(g+0x19c)=zero;
 a=*(u8 **)(link+4);b=*(u8 **)(link+8);
 if(*(s16 *)(cur+6)==*(s16 *)(a+6) && *(s16 *)(cur+8)==*(s16 *)(a+8)) {
 g[0xe1]=one;*(u8 **)(g+0xdc)=a;*(s32 *)(g+0xe4)=*(s16 *)(b+6)<<12;*(s32 *)(g+0xec)=*(s16 *)(b+8)<<12;
 } else if(*(s16 *)(cur+6)==*(s16 *)(b+6) && *(s16 *)(cur+8)==*(s16 *)(b+8)) {
 g[0xe1]=two;*(u8 **)(g+0xdc)=b;*(s32 *)(g+0xe4)=*(s16 *)(a+6)<<12;*(s32 *)(g+0xec)=*(s16 *)(a+8)<<12;
 }
 g[0xe2]=zero;
 }
 }
 p=func_020a7154(101);if(p){*(s32 *)p+=*(s16 *)(p+0x2c)/4;if(*(s32 *)p>0)*(s32 *)p=zero;}
 p=func_020a7154(102);if(p){*(s32 *)p+=(*(s16 *)(p+0x2c)/4)*2;if(*(s32 *)p>0)*(s32 *)p=zero;}
 p=func_020a7154(103);if(p){*(s32 *)p-=40;if(*(s32 *)p<0)*(s32 *)p=zero;}
 p=func_020a7154(104);if(p){*(s32 *)p-=40;if(*(s32 *)p<0)*(s32 *)p=zero;}
 p=func_020a7154(105);if(p){*(s32 *)p+=34;if(*(s32 *)p>0)*(s32 *)p=zero;}
 p=func_020a7154(106);if(p){*(s32 *)p+=36;if(*(s32 *)p>0)*(s32 *)p=zero;}
 if(!(*(u16 *)(g+0x19c)&32))func_020c6124();
 p=func_020a7154(107);if(p){*(s32 *)p-=40;if(*(s32 *)p<0)*(s32 *)p=zero;}
 break;
 case 1: {
 Vec_020c55bc start,end;
 s32 distance;
 u8 *node=*(u8 **)(g+0xdc);
 distance=zero;
 while(node) {
 start=*(Vec_020c55bc *)(g+0xc8);
 end.x=*(s16 *)(node+6)<<12;end.z=*(s16 *)(node+8)<<12;
 if(func_0210c2f4(&start,&end)>0x2000-distance)break;
 distance+=func_0210c2f4(&start,&end);
 *(s32 *)(g+0xc8)=*(s16 *)(node+6)<<12;
 *(s32 *)(g+0xd0)=*(s16 *)(node+8)<<12;
 if(g[0xe1]==1)node=*(u8 **)(node+16);else if(g[0xe1]==2)node=*(u8 **)(node+12);
 if(node && *(u16 *)(node+4))*(u16 *)(g+0xd4)=*(u16 *)(node+4);
 }
 if(node) {
 s32 angle=func_02002404(end.x-start.x,end.z-start.z);
 s32 index=(angle%65536)>>4;
 s32 step=(0x2000-distance)>>12;
 *(s32 *)(g+0xc8)+=step*gSinCosTable[index*2];
 *(s32 *)(g+0xd0)+=step*gSinCosTable[index*2+1];
 } else {
 *(u32 *)(g+0xdc)=zero;g[0xe0]=zero;*(u32 *)(g+0x34)=1;g[0xe2]=1;*(u16 *)(g+0x19c)=zero;
 }
 *(u8 **)(g+0xdc)=node;
 p=func_020a7154(101);if(p){*(s32 *)p-=*(s16 *)(p+0x2c)/4;if(*(s32 *)p< -*(s16 *)(p+0x2c))*(s32 *)p= -*(s16 *)(p+0x2c);}
 p=func_020a7154(102);if(p){*(s32 *)p-=(*(s16 *)(p+0x2c)/4)*2;if(*(s32 *)p< -*(s16 *)(p+0x2c))*(s32 *)p= -*(s16 *)(p+0x2c)*2;}
 p=func_020a7154(103);if(p){*(s32 *)p+=40;if(*(s32 *)p>160)*(s32 *)p=160;}
 p=func_020a7154(104);if(p){*(s32 *)p+=40;if(*(s32 *)p>160)*(s32 *)p=160;}
 {s32 id=105;p=func_020a7154(id);if(p){*(s32 *)p-=34;if(*(s32 *)p<id-243)*(s32 *)p=id-243;}}
 {s32 id=106;p=func_020a7154(id);if(p){*(s32 *)p-=36;if(*(s32 *)p<id-250)*(s32 *)p=id-250;}}
 {u8 *panel=*(u8 **)(g+0x18c);*(s32 *)(panel+0x6c)-=0x24000;if((*(s32 *)(panel+0x6c)>>12)<-144)*(s32 *)(panel+0x6c)=-144*4096;}
 func_020a5d0c(*(void **)(g+0x18c));
 p=func_020a7154(107);if(p){*(s32 *)p+=40;if(*(s32 *)p>160)*(s32 *)p=160;}
 break;
 }
 case 2:
 (*(volatile s16 *)(g+0x13f0))++;
 if(*(volatile s16 *)(g+0x13f0)<=2)return;
 *(s16 *)(g+0x13f0)=zero;
 *(u16 *)(data_02160204+0xf6)=*(u16 *)(g+0xd4);
 if(*(u16 *)(g+0x13f2)==1) {*(u16 *)(data_02160204+0x11a)=4;func_02065cb8(11);}
 else if(*(u16 *)(g+0x13f2)==2) {func_02065cb8(29);func_020cea64(zero);}
 else if(*(u16 *)(g+0x13f2)==3) {
 *(u16 *)(data_02160204+0x72)=2000;*(u16 *)(data_02160204+0xf4)=4;
 data_02160204[0x110]=two;*(u16 *)(data_02160204+0x74)=100;*(u16 *)(data_02160204+0x76)=100;func_02065cb8(18);
 }
 *(u32 *)(g+0x30)=one;
 break;
 }
}

#pragma scheduling off
/* Combine directional buttons with taps on connected map nodes; confirm a tap on the current node. */
s32 func_020c5f08(void)
{
  Touch_020c5f08 touch;
  u8 *updatedMap;
  s32 nodeIndex;
  u8 *node;
  s32 y;
  int unusedSix;
  s32 x;
  u8 *map;
  s32 directionMask = 0;
  u16 *currentNode;
  if (data_021626a8 & 0x40)
  {
    directionMask |= 1;
    if (1)
    {
    }
  }
  if (data_021626a8 & 0x80)
  {
    directionMask |= 2;
  }
  if (data_021626a8 & 0x20)
  {
    directionMask |= 4;
  }
  unusedSix = 6;
  if (data_021626a8 & 0x10)
  {
    directionMask |= 8;
  }
  touch = *((Touch_020c5f08 *) data_02162908);
  map = data_021600e4;
  currentNode = func_020a5f14(map + 0x124, *((u16 *) (map + 0xd4)));
  if (data_021628f8)
  {
    y = touch.y;
    x = touch.x;
    for (nodeIndex = 0; nodeIndex < 37; nodeIndex++)
    {
      node = func_020a5f40(map + 0x124, (u16) nodeIndex);
      if (node)
      {
        s32 nodeX = *((s16 *)(node + 6));
        s32 nodeY = *((s16 *)(node + 8));
        nodeX *= *((s32 *)(map + 0x70));
        nodeX = (nodeX - 22) + *((s32 *)(map + 0x44));
        nodeY *= *((s32 *)(map + 0x70));
        nodeY = (nodeY + 4) + *((s32 *)(map + 0x48));
        s32 left = nodeX - 14;
        s32 right = nodeX + 14;
        s32 top = nodeY - 14;
        s32 bottom = nodeY + 14;
        s32 hit;
        if ((((x >= left) && (x <= right)) && (y >= top)) && (y <= bottom))
        {
          hit = 1;
        }
        else
        {
          hit = 0;
        }
        if (hit == 1)
        {
          u16 nodeId = *((u16 *) node);
          u16 currentId = *((u16 *) (map + 0xd4));
          if (currentId == nodeId)
          {
            s32 confirmed = 1;
            func_020a6dd8(confirmed, 8);
            *((u16 *) (data_02160204 + 0x72)) = *((u16 *) (((u8 *) data_021600e4) + 0xd4));
            data_02160204[0x85] = confirmed;
            func_02065cb8(2);
            updatedMap = (u8 *) data_021600e4;
            *((s32 *) (updatedMap + 0x30)) = confirmed;
            func_0210d27c(11);
            return 0;
          }
          else
          {
            s32 direction = func_020a5f6c(map + 0x124, currentNode, currentId, nodeId);
            if ((direction >= 0) && (func_020a5f6c(map + 0x124, node, *((u16 *) node), *((u16 *) (map + 0xd4))) >= 0))
            {
              switch (direction)
              {
                case 0:
                  return directionMask | 1;

                case 1:
                  return directionMask | 8;

                case 2:
                  return directionMask | 2;

                case 3:
                  return directionMask | 4;

              }

            }
          }
        }
      }
    }

  }
  return directionMask;
}
#pragma scheduling on
/* Display the selected entry's text and request a scene text refresh. */
void func_020c6124(void) {
    u8 *scene = data_021600e4;
    u16 *entry = func_020a5f14(scene + SCENE_TEXT_ENTRY_LIST, *(u16 *)(scene + SCENE_TEXT_SELECTED_ID));
    func_020a5c40(*(void **)(scene + SCENE_TEXT_DISPLAY), *entry);
    *(u16 *)(scene + SCENE_TEXT_FLAGS) |= SCENE_TEXT_REFRESH;
}

/* Create an inactive sprite and append its instance reference to the scene list. */
void func_020c6160(void *resourceId, u16 instanceId) {
    u8 *reference;
    u8 *sprite;
    if (data_021600e4 == NULL) {
        return;
    }
    reference = func_0210c594(SCENE_SPRITE_REFERENCE_BYTES, data_02155c3c);
    sprite = func_020e9fe8(resourceId, instanceId);
    *(u32 *)(sprite + SCENE_REFERENCED_SPRITE_FLAGS) &= ~SCENE_REFERENCED_SPRITE_ACTIVE;
    *(void **)(reference + SCENE_SPRITE_REFERENCE_OBJECT) = sprite;
    *(u16 *)reference = instanceId;
    func_021167f0((u8 *)data_021600e4 + SCENE_SPRITE_REFERENCE_LIST, reference);
}

/* Find a scene-owned sprite by its reference ID. */
void *func_020c61cc(u16 spriteId) {
    u8 *reference = *(u8 **)((u8 *)data_021600e4 + SCENE_SPRITE_REFERENCE_LIST);
    while (reference != NULL) {
        if (*(u16 *)reference == spriteId) {
            return *(void **)(reference + SCENE_SPRITE_REFERENCE_OBJECT);
        }
        reference = *(u8 **)(reference + SCENE_SPRITE_REFERENCE_NEXT);
    }
    return NULL;
}

void func_020c6208(void) {
    void *resourceId = (void *)0x1b5b;
    u16 instanceId = 0;
    u8 *sprite;
    /* Create the map's five sprites and initialize the first sprite's transform words. */
    func_020c6160(resourceId, instanceId);
    sprite = func_020c61cc(instanceId);
    *(u32 *)(sprite + 0x1c) = 0xc8000;
    *(u32 *)(sprite + 0x20) = 0x79000;
    *(u32 *)(sprite + 0x24) = 0x14000;
    resourceId = (void *)((u32)resourceId - 0x3e0);
    func_020c6160(resourceId, 1);
    func_020c6160(resourceId, 2);
    func_020c6160(resourceId, 3);
    func_020c6160(resourceId, 4);
}
