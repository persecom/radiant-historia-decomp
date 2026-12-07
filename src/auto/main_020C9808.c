/* 32 functions from 0x020C93F4 to 0x020CA10C (main), found by ds-decomp. */
#include "common.h"
extern u8 *data_02160a80;
extern u8 *data_0216020c;
extern u16 gCameraYaw;
extern u32 data_02162830,data_02162834[],data_0216281c,data_02162820[];
extern u8 *func_020ea100(void);
extern void func_020ea188(void *,s32,s32);
extern void func_02108680(void *,s32,s32);
extern void func_021167f0(void *,void *);
extern void func_02002fb0(s32,s32,s32,s32,s32);
extern void func_020ca10c(void);
extern void func_020be6a0(void);
extern void func_020be704(void);
extern void func_020cb1f4(void);
extern void func_020cb1f8(void);
extern void func_020be764(void);
extern void func_020be774(void);
extern void func_020be650(void);
extern void func_020be678(void);
extern void func_0210f6d4(void);
extern void func_0210b894(void);
extern void func_020f40a4(void);
extern void func_020be784(void);
extern void func_020be874(void);
extern void func_020e9eb0(void);
extern void func_021070c4(void);
extern void func_0210d9e4(void *);
extern void func_0210dab0(void *);
extern void func_0210db70(void *);
extern void func_0210dbd0(void *);
extern void func_0210dae0(void *);
extern void func_0210db40(void *);
extern void func_0210b750(s32);
extern void func_020bf414(s32);
extern void func_02120524(s32);
extern void func_020eff5c(s32);

extern u8 *data_02160234;
extern u32 data_02162858[], data_02162854, data_02162850;
extern u8 data_0216242c[];
extern void *data_02155984;

extern void func_020c9980();
extern void func_020c9404(u8 *, u16);
extern void func_020c94dc(u8 *);
extern void func_020c9348(u8 *, s32);
extern u8 *ui_child_list_get(void *, s32);
extern void func_020c9590(u8 *);
extern u16 func_020c9808(u8 *);
extern s32 func_020c9888(u8 *);
extern s32 func_0201f884(s32);
extern s32 func_02020604(s32, s32);
extern s32 func_02020888(s32, s32);
extern u16 data_021445f8[];
extern u16 data_02162908[];
extern s32 func_0201f8cc(u32);
extern s32 func_020201f4(s32, s32);
extern s32 func_0201ff0c(void);
extern void ui_widget_layout_slices(void *);
extern void func_020c9680(u8 *, s16 *, s16 *);
extern s32 func_020c992c(u8 *);
extern u16 func_020c9924(u8 *);

#pragma push
#pragma opt_lifetimes off

#pragma pop

u16 func_020c9808(u8 *scrollbar) {
    /* Compute the scrollbar track height after subtracting its two end widgets. */
    u16 childPairs[4];
    u16 *childIndices = childPairs;
    u16 endIndex;
    u16 trackHeight = *(u16 *)(scrollbar + UI_SCROLL_BOTTOM_OFFSET);
    childPairs[0] = data_021445f8[0];
    childPairs[1] = data_021445f8[1];
    childPairs[2] = data_021445f8[2];
    childPairs[3] = data_021445f8[3];
    for (endIndex = 0; endIndex < 2; endIndex++) {
        trackHeight -= *(u16 *)((u8 *)ui_child_list_get(*(void **)(scrollbar + UI_SCROLL_CHILDREN), childIndices[endIndex * 2]) + UI_SCROLL_CHILD_HEIGHT);
    }
    return trackHeight;
}

/* Return float bits for thumb travel per hidden item, or zero when all items fit. */
s32 func_020c9888(u8 *scrollbar) {
    s16 hiddenItemCount = (s16)(*(u16 *)(scrollbar + UI_SCROLL_ITEM_COUNT) - *(u16 *)(scrollbar + UI_SCROLL_VISIBLE_COUNT));
    s32 thumbTravelFloatBits = func_0201f8cc(func_020c9808(scrollbar));
    if (hiddenItemCount <= 0) {
        return 0;
    }
    thumbTravelFloatBits = func_02020604(thumbTravelFloatBits, func_0201f884(*(s16 *)((u8 *)ui_child_list_get(*(void **)(scrollbar + UI_SCROLL_CHILDREN), UI_SCROLL_THUMB_CHILD) + UI_SCROLL_CHILD_HEIGHT)));
    return func_02020888(thumbTravelFloatBits, func_0201f884(hiddenItemCount));
}

void func_020c98f8(u8 *scrollbar) {
    /* Refresh thumb geometry, reveal the selection, and clamp it to the item range. */
    func_020c9590(scrollbar);
    func_020c9610(scrollbar);
    func_020c9348(scrollbar, 1);
    ((void (*)(u8 *))func_020c9404)(scrollbar);
}

u16 func_020c9924(u8 *arg0) {
    return *(u16 *)(arg0 + 8);
}

s32 func_020c992c(u8 *arg0) {
    *(u32 *)arg0 = 0;
    *(u16 *)(arg0 + 4) = 0;
    return 0;
}

void func_020c9940(void) {
    func_020c9980();
}

extern void func_0210c5dc(void *);
extern void func_020c99e4(u8 *, void *);
/* Free the child-pointer array and reset the list's stored count. */
void func_020c994c(u8 *childList) {
    if (*(void **)childList == NULL) {
        return;
    }
    if (*(void **)childList != NULL) {
        func_0210c5dc(*(void **)childList);
        *(void **)childList = NULL;
    }
    *(void **)childList = NULL;
    *(u16 *)(childList + 4) = 0;
}

/* Destroy each child, clear its slot, and release the child pointer array. */
void func_020c9980(u8 *childList) {
    u16 childIndex;
    if (*(void **)childList == NULL) {
        return;
    }
    for (childIndex = 0; childIndex < *(u16 *)(childList + 4); childIndex++) {
        func_020c99e4(childList, (*(void ***)childList)[childIndex]);
        (*(void ***)childList)[childIndex] = NULL;
    }
    func_020c994c(childList);
}

/* Invoke a child's cleanup callback when both the list and child exist. */
void func_020c99e4(u8 *childList, void *child) {
    if (childList == NULL || child == NULL) {
        return;
    }
    ((void (*)(void *))(*(void **)((u8 *)child + 4)))(child);
}

extern u32 data_02155c3c;
extern void *func_0210c594(u32, u32);
void func_020c9a04(u8 *childList, u16 newCount) {
    /* Resize the child slots, preserving retained children and destroying removed ones. */
    void **savedChildren = func_0210c594(newCount * 4, data_02155c3c);
    u16 childIndex;
    for (childIndex = 0; childIndex < *(u16 *)(childList + 4); childIndex++) {
        if (childIndex >= newCount) break;
        savedChildren[childIndex] = (*(void ***)childList)[childIndex];
    }
    for (; childIndex < newCount; childIndex++) savedChildren[childIndex] = NULL;
    for (childIndex = newCount; childIndex < *(u16 *)(childList + 4); childIndex++)
        func_020c99e4(childList, (*(void ***)childList)[childIndex]);
    func_020c994c(childList);
    *(u16 *)(childList + 4) = newCount;
    *(void ***)childList = func_0210c594(newCount * 4, data_02155c3c);
    for (childIndex = 0; childIndex < newCount; childIndex++)
        (*(void ***)childList)[childIndex] = savedChildren[childIndex];
    if (savedChildren) func_0210c5dc(savedChildren);
}

extern u8 *func_020c641c(s32);
extern void func_0210968c(s32, s32, s32);
extern void func_02108eec(s32, s32);
extern void func_020c9cec(void);
extern void func_02109790(s32);
extern void func_0210dc88(void);
extern void func_020a2c20(void);
extern void func_020ca010(void);
extern s32 data_02162868;
extern s32 data_0216bf84;
extern u8 *data_02160234;
u8 *func_020c9b24(u8 *childList, s32 childIndex, s32 widgetType) {
    /* Return the cached child, or allocate and initialize it in its slot. */
    u8 *widget = (*(u8 ***)childList)[childIndex];
    if (widget != NULL) {
        return widget;
    }
    widget = func_020c641c(widgetType);
    (*(u8 ***)childList)[childIndex] = widget;
    ((void (*)(u8 *))(*(void **)widget))(widget);
    return widget;
}

u32 func_020c9b64(u8 *childList) {
    /* Invoke each present child's callback at offset 8 and combine its result flags. */
    u16 childCount = *(u16 *)(childList + 4);
    u16 childIndex;
    u32 resultFlags = 0;
    for (childIndex = 0; childIndex < childCount; childIndex++) {
        u8 *child = (*(u8 ***)childList)[childIndex];
        if (child != NULL) {
            resultFlags |= ((u32 (*)(u8 *))(*(void **)(child + 8)))(child);
        }
    }
    return resultFlags;
}

#pragma opt_lifetimes off
/* Invoke each child's optional destruction callback and combine its return flags. */
u32 func_020c9bb8(u8 *childList) {
    u16 childCount = *(u16 *)(childList + 4);
    u16 childIndex;
    u32 resultFlags = 0;
    for (childIndex = 0; childIndex < childCount; childIndex++) {
        u8 *child = (*(u8 ***)childList)[childIndex];
        if (child != NULL && *(void **)(child + UI_WIDGET_DESTROY_CALLBACK) != NULL) {
            resultFlags |= ((u32 (*)(u8 *))(*(void **)(child + UI_WIDGET_DESTROY_CALLBACK)))(child);
        }
    }
    return resultFlags;
}
#pragma opt_lifetimes on
extern u16 func_020c9c34(u8 *);
/* Return the indexed child, or NULL for an index outside the child list. */
u8 *ui_child_list_get(void *childList, s32 childIndex) {
    if ((u32)childIndex >= func_020c9c34(childList)) {
        return NULL;
    }
    return (*(u8 ***)childList)[childIndex];
}

u16 func_020c9c34(u8 *arg0) {
    return *(u16 *)(arg0 + 4);
}

s32 func_020c9c3c(void) {
    /* Fade into the battle entrance, run frames until it finishes, then release the scene. */
    data_02162868 = 0;
    data_0216bf84 = 0;
    func_0210968c(3, -16, 1);
    func_02108eec(0, 1000);
    func_02108eec(1, 1000);
    func_020c9cec();
    func_0210968c(3, 0, 30);
    func_02109790(3);
    for (;;) {
        if (*(u32 *)(data_02160234 + BATTLE_ENTRANCE_FINISHED) != 0) {
            break;
        }
        func_0210dc88();
    }
    func_020a2c20();
    func_020ca010();
    func_0210dc88();
    data_02162868 = 0;
    return 2;
}

/* Initialize the battle entrance sequence, its callbacks, cameras, and two sprite effects. */
void func_020c9cec(void) {
u8 *effectSprite;
s32 zero,one,two;
if(data_02160234)return;
data_02160234=func_0210c594(0xb4,data_02155c3c);
*(void (**)(void))(data_02160234+0)=func_020ca10c;
*(u32*)(*(u8* volatile*)&data_02160234+4)=1011;
func_0210d9e4(*(u8* volatile*)&data_02160234+0);
*(void (**)(void))(*(u8* volatile*)&data_02160234+20)=func_020be6a0;
*(u32*)(*(u8* volatile*)&data_02160234+24)=1016;
func_0210d9e4(*(u8* volatile*)&data_02160234+20);
*(void (**)(void))(*(u8* volatile*)&data_02160234+40)=func_020be704;
*(u32*)(*(u8* volatile*)&data_02160234+44)=1016;
func_0210dab0(*(u8* volatile*)&data_02160234+40);
*(void (**)(void))(*(u8* volatile*)&data_02160234+60)=func_020cb1f4;
*(u32*)(*(u8* volatile*)&data_02160234+64)=1000;
func_0210db70(*(u8* volatile*)&data_02160234+60);
*(void (**)(void))(*(u8* volatile*)&data_02160234+80)=func_020cb1f8;
*(u32*)(*(u8* volatile*)&data_02160234+84)=1000;
func_0210dbd0(*(u8* volatile*)&data_02160234+80);
*(void (**)(void))(*(u8* volatile*)&data_02160234+100)=func_020be764;
*(u32*)(*(u8* volatile*)&data_02160234+104)=1002;
func_0210dae0(*(u8* volatile*)&data_02160234+100);
*(void (**)(void))(*(u8* volatile*)&data_02160234+120)=func_020be774;
*(u32*)(*(u8* volatile*)&data_02160234+124)=1002;
func_0210db40(*(u8* volatile*)&data_02160234+120);
func_0210f6d4();
data_02162858[0]=(u32)func_020be650;data_02162854=(u32)func_020be678;
func_0210b894();
one=1;data_02162850=one;func_0210b750(1006);
zero=0;data_02162850=zero;func_020a2c20();
func_02002fb0(zero,31,32767,zero,zero);
func_020f40a4();func_020be784();func_020be874();
func_020bf414(one);func_02120524(one);func_020eff5c(one);
func_020e9eb0();
effectSprite=func_020ea100();two=2;
func_020ea188(effectSprite,one,two);
*(u32*)(effectSprite+SCENE_SPRITE_ID)=one;*(u32*)(effectSprite+SCENE_SPRITE_GROUP)=one;
*(s32*)(effectSprite+SCENE_SPRITE_X)=0x80000;*(s32*)(effectSprite+SCENE_SPRITE_Y)=0x60000;*(s32*)(effectSprite+SCENE_SPRITE_DEPTH)=0x1f4000;
*(u32*)(effectSprite+SCENE_SPRITE_FLAGS)|=1;
func_02108680(*(void**)effectSprite,3,one);
func_021167f0(data_02160a80+0x3c,effectSprite);
effectSprite=func_020ea100();
func_020ea188(effectSprite,5,two);
*(u32*)(effectSprite+SCENE_SPRITE_ID)=two;*(u32*)(effectSprite+SCENE_SPRITE_GROUP)=two;
*(s32*)(effectSprite+SCENE_SPRITE_X)=0x80000;*(s32*)(effectSprite+SCENE_SPRITE_Y)=0x60000;*(s32*)(effectSprite+SCENE_SPRITE_DEPTH)=0x1f4000;
*(u32*)(effectSprite+SCENE_SPRITE_FLAGS)|=1;
func_02108680(*(void**)effectSprite,3,one);
func_021167f0(data_02160a80+0x3c,effectSprite);
func_021070c4();
*(u32*)(data_02160234+0x90)=zero;
*(u32*)(*(u8* volatile*)&data_0216020c+0xac)=zero;
*(u32*)(*(u8* volatile*)&data_0216020c+0xb4)=zero;
*(u16*)(*(u8* volatile*)&data_02160234+0x8c)=4;
*(u16*)(*(u8* volatile*)&data_02160234+0xb0)=zero;
gCameraYaw=0x8000;
*(u8*)(data_0216020c+0xd8)=one;
data_02162830=30;data_02162834[0]=one;data_0216281c=two;
data_02162820[0]=two;data_0216bf84=one;
}

void func_020be844(void);
void func_020f4144(void);
void func_02107104(void);
void func_020f0090(s32);
void func_020e9f44(void);
void func_0210e290(s32);
void func_0210da14(void *);
void func_0210dac8(void *);
void func_0210dba0(void *);
void func_0210dbe8(void *);
void func_0210db10(void *);
void func_0210db58(void *);
void func_0210c5dc(void *);
void func_0210f138(void);
void func_020ca010(void) {
    /* Release battle entrance resources and unregister its frame callbacks. */
    s32 disabled;
    s32 enabled;
    if (data_02160234 == NULL) {
        return;
    }
    func_020be844();
    func_020f4144();
    disabled = 0;
    func_020bf414(disabled);
    func_02107104();
    enabled = 1;
    func_020f0090(enabled);
    func_020e9f44();
    func_0210e290(disabled);
    data_02162858[0] = disabled;
    data_02162854 = disabled;
    data_02155984 = data_0216242c;
    data_02162850 = enabled;
    func_0210b894();
    data_02162850 = disabled;
    if (data_02160234 != NULL) {
        func_0210da14(data_02160234);
        func_0210da14(data_02160234 + BATTLE_ENTRANCE_CAMERA_CALLBACK);
        func_0210dac8(data_02160234 + BATTLE_ENTRANCE_SUB_CAMERA_CALLBACK);
        func_0210dba0(data_02160234 + BATTLE_ENTRANCE_RENDER_CALLBACK);
        func_0210dbe8(data_02160234 + BATTLE_ENTRANCE_SUB_RENDER_CALLBACK);
        func_0210db10(data_02160234 + BATTLE_ENTRANCE_EFFECT_CALLBACK);
        func_0210db58(data_02160234 + BATTLE_ENTRANCE_SUB_EFFECT_CALLBACK);
        if (data_02160234 != NULL) {
            func_0210c5dc(data_02160234);
            data_02160234 = NULL;
        }
    }
    func_0210f138();
}

