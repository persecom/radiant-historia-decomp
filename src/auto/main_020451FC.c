/* 6 functions from 0x020451FC to 0x02045E60 (main), found by ds-decomp. */
#include "common.h"
extern void func_020be650(void),func_020be678(void);
extern u8 *gFieldMgr;
extern char gStrEvent[],gStrInfolist[],gStrNotmsg[],gStrEvname[];
extern s32 data_02162834[],data_02162830,data_0216281c,data_02162820;
extern u8 *func_02046f90(s32,s32),*func_020e9fe8(s32,s32),*func_02047820(s32);
extern void func_02052240(void *),func_020477dc(void *,s32,s32),func_02047490(void *);
extern void func_0204680c(void *,s32),func_02066eac(s32),func_02107168(s32,s32,s32,s32,s32);
extern u8 *func_020a8604(s32,s32),*func_020a94b8(void *);
extern void func_020a8810(void *,s32),func_020a9830(void *,void *,s32,s32,s32,s32);
extern void func_020a9610(void *,void *,s32,void *,s32,s32),func_020468b0(s32);
extern u32 data_02155c3c;
extern u8 *data_0216020c;
static inline void set_xyz_02045800(s32 x,s32 y,s32 z) {
u8 *dest=data_0216020c;
*(s32 *)(dest+0xa0)=x;*(s32 *)(dest+0xa4)=y;*(s32 *)(dest+0xa8)=z;
}
extern u8 *func_0210c594(s32,u32);
extern void func_02045e60(void),func_020be6a0(void),func_020be704(void),func_02046238(void),func_02046370(void),func_020be764(void),func_020be774(void);
extern u32 func_02045e28(void);
extern void func_0210d9e4(void *),func_0210dab0(void *),func_0210db70(void *),func_0210dbd0(void *),func_0210dae0(void *),func_0210db40(void *),func_021167ac(void *,s32),func_020a5d68(void *,s32),func_020a033c(void *),func_020a6cdc(void *);
extern void func_0209e78c(void),func_020a2850(void),func_020a28e0(void),func_020a2a08(void),func_020a2a98(void);
extern void *func_0209decc(void);
extern u32 data_02162858[2],data_02162854,data_02162850;
extern u8 data_0216242c[20];
extern void *data_02155984;
extern void func_020eec70(void),func_020be844(void),func_020f4144(void),func_020a3b84(void),func_0203e6bc(void),func_020e9f44(void),func_020ec218(void),func_02107104(void),func_0210b894(void),func_02066f9c(void),func_020789ec(void),func_020f5798(void),func_02046bcc(void),func_02046600(void),func_0210f138(void);
extern void func_0210829c(s32,s32,s32),func_020f0090(s32),func_0203ef0c(s32),func_020eaa10(s32),func_020eb344(s32,s32),func_020bf414(s32),func_0210e290(s32);
extern void linked_list_remove(void *,void *),func_0203be4c(void *),func_0210c5dc(void *),func_02046794(void *);
extern u8 *func_02044f70(void);

extern u8 *data_02160204;
extern u8 *data_021600ac;
extern void func_020a2c20(void), func_02002fb0(s32,s32,s32,s32), func_020f40a4(void), func_020be784(void), func_020be874(void), func_02120524(s32), func_020eff5c(s32), func_020bed54(s32,s32), func_0210f6d4(void), func_020eb180(s32,s32), func_020ec12c(void), func_020e9eb0(void), func_020ec98c(s32), func_0203e61c(void), func_0203ee20(s32), func_0210b750(s32), func_020f5760(void), func_021070c4(void), func_02046594(void), func_020469f4(void), func_02046b6c(void), func_020a31c8(s32);
extern u8 *data_021600b0;
extern void func_020a62d8(void *arg0);
extern void func_020a5ed4(void *arg0);
extern void func_020a0da8(void);
extern void func_020a0dc8(void *arg0);
extern void func_0210da14(void *arg0);
extern void func_0210dac8(void *arg0);
extern void func_0210dba0(void *arg0);
extern void func_0210dbe8(void *arg0);
extern void func_0210db10(void *arg0);
extern void func_0210db58(void *arg0);
extern void func_0209e85c(void);
extern void func_020a2898(void);
extern void func_020a2a50(void);
extern void func_0209df60(void *arg0);
extern u8 *data_021600ac;
extern void func_020a9544(void *arg0);
extern void func_020a994c(void *arg0);
extern void func_020a98a0(void *arg0);

/* Boot the field scene: subsystems, Event archive, HUD widgets, and default player/NPC setup. */
void field_scene_init(void)
{
  s32 one;
  u8 *cur;
  u8 *next;
  u8 *actor;
  u8 *p;
  s32 i;
  s32 off;
  func_020a2c20();
  ((void (*)(s32, s32, s32, s32, s32)) func_02002fb0)(0, 0x1f, 0x7fff, 0, 0);
  func_020f40a4();
  func_020be784();
  func_020be874();
  one = 1;
  func_020bf414(one);
  func_02120524(one);
  func_020eff5c(one);
  p = func_02044f70();
  if ((((*((s32 *) (p + 4))) == 2001) && (!((*((u32 *) (p + 12))) & 2))) && (!((*((u32 *) (p + 12))) & 4)))
  {
    func_020bed54(one, one);
  }
  func_0210f6d4();
  data_02162858[0] = (u32) func_020be650;
  data_02162854 = (u32) func_020be678;
  func_020eb180(one, one);
  func_020ec12c();
  func_020e9eb0();
  func_020eaa10(one);
  func_020ec98c(0);
  func_0203e61c();
  func_0203ee20(one);
  func_0210b894();
  data_02162850 = one;
  func_0210b750(0x3ee);
  data_02162850 = 0;
  func_020f5760();
  data_021600ac = func_0210c594(0x908, data_02155c3c);
  *((s32 *) (data_021600ac + 0x35c)) = 0;
  *((s32 *) (data_021600ac + 0x360)) = 0;
  *((s32 *) (data_021600ac + 0x354)) = 0;
  *((s32 *) (data_021600ac + 0x358)) = 0;
  *((s32 *) (data_021600ac + 0x34c)) = 0;
  *((s32 *) (data_021600ac + 0x350)) = 0;
  *((s32 *) (data_021600ac + 0x364)) = 0;
  *((u16 *) (data_021600ac + 0x348)) = 0xd;
  func_021070c4();
  func_02046594();
  func_020469f4();
  func_02046b6c();
  func_020a31c8(0xe);
  *((s32 *) (data_021600ac + 0xc)) = 0;
  if (data_02160204[0x7e] == 0)
  {
    if (data_02160204[0x7a] == 0)
    {
      actor = func_02046f90(one, 0);
      p = func_020e9fe8(6001, 3001);
      *((s32 *) (p + 0x1c)) = 0;
      *((s32 *) (p + 0x20)) = 0;
      *((s32 *) (p + 0x24)) = 0x32000;
      *((u32 *) (p + 0x18)) &= ~1;
      p = func_020e9fe8(6011, 13001);
      *((s32 *) (p + 0x1c)) = 0;
      *((s32 *) (p + 0x20)) = 0;
      *((s32 *) (p + 0x24)) = 0x32000;
      *((u32 *) (p + 0x18)) &= ~1;
      *((u16 *) (actor + 0x92)) = 0;
      *((s32 *) actor) = 0xd3000;
      *((s32 *) (actor + 8)) = 0xc1000;
      func_02052240(actor);
      *((s32 *) (actor + 0x58)) = 0x1000;
      func_020477dc(actor, 2, 0);
      *((s32 *) (actor + 0x78)) = 3;
    }
    else
    {
      if (*((u8 **) (data_02160204 + 0x6c)))
      {
        cur = *(*((u8 ***) (data_02160204 + 0x6c)));
        while (cur)
        {
          next = *((u8 **) (cur + 12));
          if (cur[0] != 20)
          {
            p = func_02047820(*((u16 *) (cur + 4)));
            if (p)
            {
              func_02047490(p);
            }
          }
          linked_list_remove(*((void **) (data_02160204 + 0x6c)), cur);
          if (cur)
          {
            func_0210c5dc(cur);
          }
          cur = next;
        }
        if (*((void **) (data_02160204 + 0x6c)))
        {
          func_0210c5dc(*((void **) (data_02160204 + 0x6c)));
        }
        *((void **) (data_02160204 + 0x6c)) = 0;
      }
      if (data_02160204[0x85] == 5)
      {
        *((s32 *) (data_02160204 + 0x80)) *= -1;
        data_02160204[0x85] = 6;
      }
    }
  }
  else
  {
    func_0204680c(gStrEvent, one);
  }
  if (data_02160204[0x7e] == 0)
  {
    *((s32 *) (data_021600ac + 0x68)) = 0;
    *((u8 **) (data_021600ac + 0x68)) = func_02047820(0);
  }
  func_02066eac(18);
  *((s32 *) (data_021600ac + 0x10)) = 12;
  *((s32 *) (data_021600ac + 0x14)) = 0;
  data_021600ac[0x334] = 0;
  func_02107168(0, 0, 24, 24, 0);
  func_02107168(208, 168, 48, 24, one);
  data_021600ac[0x338] = 0;
  data_021600ac[0x368] = 0;
  *((u16 *) (data_021600ac + 0x36a)) = 0;
  data_021600ac[0x36c] = 0;
  data_021600ac[0x36d] = 0;
  if (data_02160204[0x7e])
  {
    gFieldMgr[0x29] = one;
  }
  *((u8 **) (data_021600ac + 0x78)) = func_020a8604(5, 3);
  *((s32 *) ((*((u8 **) (data_021600ac + 0x78))) + 0x4c)) = 0x2bc000;
  *((u8 **) (data_021600ac + 0x9c)) = func_020a94b8(gStrInfolist);
  for (i = 0; i < 5; i++)
  {
    if (i == 0)
    {
      off = i * 0x50;
      *((u8 **) ((data_021600ac + off) + 0xb4)) = func_020a8604(4, one);
    }
    else
    {
      off = i * 0x50;
      *((u8 **) ((data_021600ac + off) + 0xb4)) = func_020a8604(3, one);
    }
    func_020a8810(*((u8 **) ((data_021600ac + off) + 0xb4)), 3);
    func_020a9830((data_021600ac + 0xb8) + off, (data_021600ac + 0xec) + off, 240, 16, 0, 0);
    func_020a9610((data_021600ac + 0xec) + off, *((u8 **) (data_021600ac + 0x9c)), one, *((u8 **) ((data_021600ac + off) + 0xb4)), 0, 0);
  }
  *((u8 **) (data_021600ac + 0xa0)) = func_020a94b8(gStrNotmsg);
  *((u8 **) (data_021600ac + 0x244)) = func_020a8604(5, 3);
  func_020a8810(*((u8 **) (data_021600ac + 0x244)), 0);
  func_020a9830(data_021600ac + 0x248, data_021600ac + 0x27c, 240, 16, 0, 0);
  func_020a9610(data_021600ac + 0x27c, *((u8 **) (data_021600ac + 0xa0)), one, *((u8 **) (data_021600ac + 0x244)), 0, 0);
  *((u8 **) (data_021600ac + 0xa4)) = func_020a94b8(gStrEvname);
  if (data_02160204[0x7a])
  {
    func_020468b0(0);
  }
  data_02160204[0x7a] = 0;
  func_021167ac(data_021600ac + 0x8ac, 8);
  func_021167ac(data_021600ac + 0x384, 52);
  data_021600ac[0x3ac] = 32;
  data_02162830 = 30;
  data_02162834[0] = 0;
  data_0216281c = 1;
  data_02162820 = 2;
}

void func_02045800(void) {
/* Allocate field UI state, register its callbacks, and load its lists and widgets. */
s32 priority;
s32 x,y,z;
u8 *player,*unusedDestination;
if(data_021600b0)return;
data_021600b0=func_0210c594(FIELD_UI_STATE_SIZE,data_02155c3c);
*(void (**)(void))data_021600b0=func_02045e60;
*(s32 *)(data_021600b0+4)=FIELD_UI_MAIN_TASK_PRIORITY;
func_0210d9e4(data_021600b0);
*(u32 (**)(void))(data_021600b0+0x14)=func_02045e28;
*(s32 *)(data_021600b0+0x18)=FIELD_UI_INPUT_TASK_PRIORITY;
func_0210d9e4(data_021600b0+0x14);
priority=FIELD_UI_RENDER_TASK_PRIORITY;
*(void (**)(void))(data_021600b0+0x28)=func_020be6a0;
*(s32 *)(data_021600b0+0x2c)=priority;
func_0210d9e4(data_021600b0+0x28);
*(void (**)(void))(data_021600b0+0x3c)=func_020be704;
*(s32 *)(data_021600b0+0x40)=priority;
func_0210dab0(data_021600b0+0x3c);
priority=FIELD_UI_OVERLAY_TASK_PRIORITY;
*(void (**)(void))(data_021600b0+0x50)=func_02046238;
*(s32 *)(data_021600b0+0x54)=priority;
func_0210db70(data_021600b0+0x50);
*(void (**)(void))(data_021600b0+0x64)=func_02046370;
*(s32 *)(data_021600b0+0x68)=priority;
func_0210dbd0(data_021600b0+0x64);
priority+=2;
*(void (**)(void))(data_021600b0+0x78)=func_020be764;
*(s32 *)(data_021600b0+0x7c)=priority;
func_0210dae0(data_021600b0+0x78);
*(void (**)(void))(data_021600b0+0x8c)=func_020be774;
*(s32 *)(data_021600b0+0x90)=priority;
func_0210db40(data_021600b0+0x8c);
func_021167ac(data_021600b0+0xa8,16);
func_021167ac(data_021600b0+0xb4,160);
func_021167ac(data_021600b0+0x1d4,4);
priority=1;
func_020a5d68(data_021600b0+0xb4,priority);
func_020a033c(data_021600b0+FIELD_UI_LIST_1D4);
*(s16 *)(data_021600b0+0x1e2)=priority-11;
priority=0;
*(s16 *)(data_021600b0+0xc0)=priority;
func_020a6cdc(data_021600b0+FIELD_UI_ENTRIES);
*(s16 *)(data_021600b0+0xde)=priority;
func_0209e78c();
func_021167ac(data_021600b0+0x134,12);
func_021167ac(data_021600b0+0x140,24);
func_020a2850();func_020a28e0();func_020a2a08();func_020a2a98();
player=*(u8 **)(data_021600ac+0x68);
set_xyz_02045800(*(s32 *)player-0xc8000,*(s32 *)(player+4)-0xa000,*(s32 *)(player+8));
*(void **)(data_021600b0+FIELD_UI_WIDGET)=func_0209decc();
data_021600b0[FIELD_UI_SAVED_D6]=data_02160204[0xd6];
}

void func_02045a78(void) {
    /* Release field UI lists and widgets, unregister tasks, and free its state. */
    u8 **fieldUiState = &data_021600b0;

    if (*fieldUiState == NULL) {
        return;
    }
    func_020a62d8(*fieldUiState + FIELD_UI_LIST_A8);
    func_020a5ed4(*fieldUiState + FIELD_UI_ENTRIES);
    func_020a0da8();
    func_020a0dc8(*fieldUiState + FIELD_UI_LIST_1D4);
    func_0210da14(*fieldUiState);
    func_0210da14(*fieldUiState + 0x14);
    func_0210da14(*fieldUiState + 0x28);
    func_0210dac8(*fieldUiState + 0x3c);
    func_0210dba0(*fieldUiState + 0x50);
    func_0210dbe8(*fieldUiState + 0x64);
    func_0210db10(*fieldUiState + 0x78);
    func_0210db58(*fieldUiState + 0x8c);
    func_0209e85c();
    func_020a2898();
    func_020a2a50();
    func_0209df60(*(void **)(*fieldUiState + FIELD_UI_WIDGET));
    if (*fieldUiState != NULL) {
        func_0210c5dc(*fieldUiState);
        *fieldUiState = NULL;
    }
}

void func_02045d84(void);
/* Tear down the field scene, its subsystems, owned lists, and UI resources. */
void func_02045b44(void) {
s32 zero,one;
u8 *nextEntry,*entry;
func_020eec70();func_020be844();func_020f4144();
zero=0;
func_0210829c(zero,zero,zero);func_020a3b84();
one=1;
func_020f0090(one);func_0203e6bc();func_0203ef0c(one);
func_020eaa10(zero);func_020e9f44();func_020ec218();
func_020eb344(one,one);func_02107104();
func_020bf414(zero);func_0210e290(zero);
data_02162858[0]=zero;data_02162854=zero;
data_02155984=data_0216242c;data_02162850=one;
func_0210b894();data_02162850=zero;func_02066f9c();
entry=*(u8 **)(data_021600ac+FIELD_SCENE_OWNED_LIST);
while(entry) {
nextEntry=*(u8 **)(entry+0xc);
linked_list_remove(data_021600ac+FIELD_SCENE_OWNED_LIST,entry);
func_0203be4c(*(void **)entry);
if(entry)func_0210c5dc(entry);
entry=nextEntry;
}
entry=*(u8 **)(data_021600ac+FIELD_SCENE_LIST_384);
while(entry) {
nextEntry=*(u8 **)(entry+0x38);
linked_list_remove(data_021600ac+FIELD_SCENE_LIST_384,entry);
if(entry)func_0210c5dc(entry);
entry=nextEntry;
}
if((*(u16 *)(data_021600ac+FIELD_SCENE_FLAGS)&1)||(*(u16 *)(data_021600ac+FIELD_SCENE_FLAGS)&2))func_020789ec();
if(*(void **)(data_021600ac+FIELD_SCENE_BUFFER)) {func_0210c5dc(*(void **)(data_021600ac+FIELD_SCENE_BUFFER));*(s32 *)(data_021600ac+FIELD_SCENE_BUFFER)=zero;}
if(*(void **)(data_021600ac+FIELD_SCENE_ACTOR_MANAGER)) {func_02046794(*(void **)(data_021600ac+FIELD_SCENE_ACTOR_MANAGER));data_021600ac[FIELD_SCENE_ACTIVE]=zero;}
*(s8 *)(data_02160204+0x86)=-1;func_020f5798();data_02160204[0x7a]=zero;
func_02046bcc();func_02046600();
if(data_021600ac) {
u8 *widget=*(u8 **)(data_021600ac+FIELD_SCENE_WIDGET);
(*(void (**)(void *))(widget+0xc))(widget);
func_02045d84();
if(data_021600ac) {func_0210c5dc(data_021600ac);data_021600ac=(u8 *)zero;}
}
func_0210f138();
if(data_02160204[0x7e]==1)data_02160204[0x7e]=zero;
if(!func_02044f70())return;
if(*(s32 *)func_02044f70()==4) {
*(u16 *)(data_02160204+0x74)=zero;*(u16 *)(data_02160204+0x76)=zero;
}
}

void func_02045d84(void) {
    /* Release the six presentation resources, unregister animations and destroy their objects. */
    s32 slotIndex;
    s32 slotOffset;
    void *animatedObject;
    void (*destroyObject)(void *);

    func_020a9544(((FieldPresentationPrefix *)data_021600ac)->resources[0]);
    func_020a9544(((FieldPresentationPrefix *)data_021600ac)->resources[1]);
    func_020a9544(((FieldPresentationPrefix *)data_021600ac)->resources[2]);
    func_020a9544(((FieldPresentationPrefix *)data_021600ac)->resources[3]);
    func_020a9544(((FieldPresentationPrefix *)data_021600ac)->resources[4]);
    func_020a9544(((FieldPresentationPrefix *)data_021600ac)->resources[5]);
    for (slotIndex = 0; slotIndex < FIELD_PRESENTATION_SLOT_COUNT; slotIndex++) {
        slotOffset = slotIndex * FIELD_PRESENTATION_SLOT_STRIDE;
        func_020a994c(((FieldPresentationPrefix *)data_021600ac)->firstAnimation + slotOffset);
        func_020a98a0(((FieldPresentationPrefix *)data_021600ac)->firstAnimation + slotOffset);
        animatedObject = *(void **)((u8 *)data_021600ac + slotOffset + 0xb4);
        destroyObject = *(void (**)(void *))((u8 *)animatedObject + 0xc);
        destroyObject(animatedObject);
    }
}

#pragma optimization_level 3
