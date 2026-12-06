/* 26 functions from 0x020A7598 to 0x020A84B8 (main), found by ds-decomp. */
#include "common.h"
#include "scene_setup.h"
typedef ScenePosition3D Position_020a7b18;
static inline void SetPosition_020a7b18(u8 *obj,s32 x,s32 y,s32 z) {u8 *m=*(u8 **)obj;*(s32 *)(m+0x6c)=x;*(s32 *)(m+0x70)=y;*(s32 *)(m+0x74)=z;*(s32 *)(m+0xf4)=1;}
extern void func_020a7b18(void);
extern void func_020a7fe8(void),func_020a8010(void),func_020a8064(void),func_020a809c(void),func_020a80cc(void),func_020a80d0(void),func_020a80d4(void),func_020a80d8(void);
extern u8 *func_020f0a5c(u32),*func_020f0aa4(u32);
extern void func_020f0898(Position_020a7b18,u32,u32),func_020f07b0(Position_020a7b18,u32,u32);

extern s32 data_02162868;
extern u8 *data_02160204;
extern void func_02108e54(s32);
extern void func_0210968c(s32,s32,s32);
extern void func_02109790(s32);
extern void func_0210dc88(void);
extern void func_020a7ec8(void);

extern u8 *data_02160140;
extern u32 data_02155c3c;
extern u32 data_02162830, data_02162834[3], data_0216281c, data_02162820[4];
extern void func_020a83a8(void),func_020a83c4(void),func_020a83e4(void);
extern u8 *func_0210c594(u32,u32);
extern void *func_020c3ca8(void),*func_020c3c78(void);
extern u8 data_02150088[16];
extern u8 data_021601d0[4];
extern u32 data_02160148[34];
extern u32 data_02160144;
extern u32 data_0216bf84;
extern u32 data_02162858[2];
extern u32 data_02162854;
extern u8 data_021436cc[264];
extern u32 (*data_02156158)(s32, s32, s32);
extern u32 func_02109c60(void *, void *);
extern void func_020a8440(void);
extern void func_020a3b84(void);
extern void func_0210e290(s32);
extern void func_020c3cd4(void *);
extern void func_020c3c94(void *);
extern void func_0210da14(void *);
extern void func_0210dba0(void *);
extern void func_0210dbe8(void *);
extern void func_0210c5dc(void *);
extern void func_0210f138(void);
extern void func_02004588(void);
extern void func_020045bc(void *, u32, s32);
extern void func_0200462c(void);
extern u8 *data_0216013c;
extern u32 data_02162850;
extern u8 data_0216242c[];
extern u8 *data_02155984;
extern void func_020c3df4(void *, s32);
extern void func_020c49ec(void *);
extern void func_020c3fa0(void *);
extern void func_020c48b8(void);
extern u8 *data_021600e4;
extern void func_020c3850(void *);
extern void func_020a78f0(void);
extern void *func_020c6d5c(s32);
extern void func_020c7654(void *, s32, u32, s32, s32, s32, s32, s32, s32);
extern void func_020a7834(void);
extern void func_020a773c(void);
extern s32 func_020aa818(void *, u16);
extern void func_020c7734(void *, s32);
extern void func_020c7760(void *, s16, s16);
extern void func_020c3df4(void *, s32);
extern void func_020c6d4c(u8 *);
extern void *func_020a6360(void *, u8);

typedef struct {
    u32 unk_00;
    u32 unk_04;
    u32 unk_08;
    u32 unk_0c;
    u32 unk_10;
} Struct20_020a7598;

typedef struct {
    u32 unk_00;
    u32 unk_04;
    u32 unk_08;
    u32 unk_0c;
    u32 unk_10;
    u32 unk_14;
    u32 unk_18;
    u32 unk_1c;
    u32 unk_20;
} Struct36_020a7598;

typedef struct {
    Struct36_020a7598 entries[3];
} Struct108_020a7598;

extern const Struct20_020a7598 data_0214364c;
extern const Struct108_020a7598 data_02143660;
extern void *func_020a7460(void);
extern void *func_020f4d40(u32);
extern void *func_020f4c2c(u32);
extern s32 func_020f50bc(void *, void *, void *);
extern void func_020f5114(void *, s32);
extern void func_021167f0(void *, void *);

/* Create three preset sprites, bind their shared group, and append them to the list. */
void func_020a7598(void *spriteList) {
    Struct20_020a7598 spriteConfig = data_0214364c;
    Struct108_020a7598 spritePresets = data_02143660;
    u8 *spriteNode;
    u8 *sprite;
    u8 presetIndex;

    for (presetIndex = 0; presetIndex < 3; presetIndex++) {
        u32 groupId;
        u8 *spriteGroup;
        spriteNode = func_020a7460();
        sprite = *(u8 **)(spriteNode + 4);
        groupId = ((u32 *)&spritePresets)[presetIndex * 9 + 4];
        spriteGroup = func_020f4d40(groupId);
        if (spriteGroup == NULL) {
            spriteGroup = func_020f4c2c(groupId);
        }
        *(u16 *)(spriteNode + 8) = 0;
        *(u16 *)(spriteNode + 0xa) = 0;
        *(u8 *)(spriteNode + 0) = (u8)((u32 *)&spritePresets)[presetIndex * 9 + 8];
        *(u32 *)(spriteGroup + 0x20) = 0x1000;
        *(u32 *)(spriteGroup + 0x24) = 0x1000;
        *(u32 *)(sprite + 0x48) = ((u32 *)&spritePresets)[presetIndex * 9 + 5];
        *(u32 *)(sprite + 0x8) = ((u32 *)&spritePresets)[presetIndex * 9 + 0];
        *(u32 *)(sprite + 0xc) = ((u32 *)&spritePresets)[presetIndex * 9 + 1];
        *(u8 *)(sprite + 0x10) = 0;
        *(u16 *)(sprite + 0x44) = 3;
        spriteConfig.unk_04 = ((u32 *)&spritePresets)[presetIndex * 9 + 2];
        spriteConfig.unk_08 = ((u32 *)&spritePresets)[presetIndex * 9 + 3];
        spriteConfig.unk_0c = ((u32 *)&spritePresets)[presetIndex * 9 + 7];
        if (func_020f50bc(sprite, &spriteConfig, spriteGroup) == 0) {
            return;
        }
        func_020f5114(sprite, 1);
        func_021167f0(spriteList, spriteNode);
    }
}

void func_020a76cc(void)
{
    /* Rebuild title markers, initialize the animated cursor, and refresh marker styles. */
    u8 *titleState = data_021600e4;
    void **cursorHandle;
    void **cursorSlot;
    func_020a78f0();
    cursorSlot = (void **)(titleState + TITLE_MARKER_SPRITE);
    cursorHandle = cursorSlot;
    if ((*cursorHandle) == NULL)
    {
        *cursorHandle = func_020c6d5c(6);
        func_020c7654(*cursorHandle, 2, 0x80008000, 0, 0, 0xa0, 0, 6, 0);
        func_020a7834();
    }
    func_020a773c();
}

void func_020a773c(void) {
    /* Select each title marker's palette according to its membership in the active list. */
    u8 *titleState = data_021600e4;
    void *sprite;
    u8 *marker = *(u8 **)(titleState + TITLE_MARKER_LIST);
    if (marker == NULL) {
        return;
    }
    while (marker != NULL) {
        s32 palette = TITLE_MARKER_DEFAULT_PALETTE;
        sprite = *(void **)(marker + TITLE_MARKER_NODE_SPRITE);
        if (func_020aa818(*(void **)(titleState + TITLE_MARKER_MEMBERSHIP_LIST), *(u16 *)(marker + TITLE_MARKER_NODE_ID)) != 0) {
            palette = TITLE_MARKER_MEMBER_PALETTE;
        }
        func_020c7734(sprite, palette);
        marker = *(u8 **)(marker + TITLE_MARKER_NODE_NEXT);
    }
}

#pragma push
#pragma optimization_level 3
#pragma opt_propagation off
void func_020a779c(void) {
 const u8 *p = data_021600e4;
 const long c=*(s32 *)(p+0xc8), d=*(s32 *)(p+0xd0);
 s32 a=*(s32 *)(p+0x7c), b=*(s32 *)(p+0x80);
 s32 ax=a*-235, by=b*-235;
 register long cx=(c>>12)*a, dy=(d>>12)*b;
 ax/=4096; by/=4096; cx/=4096; dy/=4096;
 s32 x=ax+128+cx, y=by+96+dy;
 func_020c7760(*(void **)(p+0x154),(s16)(x-8),(s16)(y-24));
}
#pragma pop
/* Cycle the title selection marker through four tiles, honoring reverse playback. */
void func_020a7834(void) {
    u8 *titleState = data_021600e4;
    if (*(u8 *)(titleState + TITLE_MARKER_REVERSE) == 0) {
        (*(s8 *)(titleState + TITLE_MARKER_FRAME))++;
    } else {
        (*(s8 *)(titleState + TITLE_MARKER_FRAME))--;
    }
    if (*(s8 *)(titleState + TITLE_MARKER_FRAME) < 0) {
        *(u8 *)(titleState + TITLE_MARKER_REVERSE) = 0;
        func_020a7834();
        return;
    }
    if (*(s8 *)(titleState + TITLE_MARKER_FRAME) < TITLE_MARKER_STEP) {
        func_020c7734(*(void **)(titleState + TITLE_MARKER_SPRITE), 0);
        return;
    }
    if (*(s8 *)(titleState + TITLE_MARKER_FRAME) < 0x10) {
        func_020c7734(*(void **)(titleState + TITLE_MARKER_SPRITE), 6);
        return;
    }
    if (*(s8 *)(titleState + TITLE_MARKER_FRAME) < 0x18) {
        func_020c7734(*(void **)(titleState + TITLE_MARKER_SPRITE), 2);
        return;
    }
    if (*(s8 *)(titleState + TITLE_MARKER_FRAME) < TITLE_MARKER_CYCLE) {
        func_020c7734(*(void **)(titleState + TITLE_MARKER_SPRITE), 4);
        return;
    }
    *(s8 *)(titleState + TITLE_MARKER_FRAME) = 0;
    func_020a7834();
}

/* Destroy all title marker sprites and list nodes, then release the cursor sprite. */
void func_020a78f0(void) {
    u8 *titleState = data_021600e4;
    u8 *marker = *(u8 **)(titleState + TITLE_MARKER_LIST);
    while (marker != NULL) {
        u8 *next = *(u8 **)(marker + TITLE_MARKER_NODE_NEXT);
        linked_list_remove(titleState + TITLE_MARKER_LIST, marker);
        func_020c6d4c(*(u8 **)(marker + TITLE_MARKER_NODE_SPRITE));
        if (marker != NULL) {
            func_0210c5dc(marker);
        }
        marker = next;
    }
    if (*(void **)(titleState + TITLE_MARKER_SPRITE) != NULL) {
        func_020c6d4c(*(u8 **)(titleState + TITLE_MARKER_SPRITE));
        *(void **)(titleState + TITLE_MARKER_SPRITE) = NULL;
    }
}

/* Look up a world-map route and copy its two endpoint IDs to the caller. */
volatile char func_020a795c(u32 routeId, u32 *endpointA, u32 *endpointB)
{
  u8 *mapState = data_021600e4;
  u8 *route = func_020a6360(mapState + WORLD_MAP_ROUTE_LIST, ((routeId - (*((u32 *) (mapState + 0x184)))) + 1) & 0xff);
  *endpointA = *((u32 *) (route + WORLD_ROUTE_ENDPOINT_A));
  *endpointB = *((u32 *) (route + WORLD_ROUTE_ENDPOINT_B));
}

s32 func_020a79a4(void) {
    /* Run the title selection scene, initialize a new game or continue, then fade out and return the next mode. */
    s32 nextMode;
    s32 bothScreens = 3, zero = 0;
    data_02162868 = 1;
    data_0216bf84 = zero;
    func_0210968c(bothScreens, 16, 1);
    func_02108e54(zero);
    func_020a7b18();
    func_02109264(zero);
    func_021089e8(zero, zero, bothScreens);
    func_0210968c(bothScreens, zero, 30);
    func_02109790(bothScreens);
    for (;;) {
        if (*(u32 *)(data_0216013c + SCENE_SETUP_SELECTION_DONE) != 0) {
            break;
        }
        func_0210dc88();
    }
    if (data_0216013c[SCENE_SETUP_SELECTION] == SCENE_SETUP_NEW_GAME) {
        *(u16 *)(data_02160204 + 0x72) = 331;
        *(u16 *)(data_02160204 + 0xdc) = 231;
        *(u16 *)(data_02160204 + 0x74) = 0;
        *(u16 *)(data_02160204 + 0x76) = 0;
        *(u16 *)(data_02160204 + 0xd4) = 1;
        *(u16 *)(data_02160204 + 0xda) = 999;
        data_02160204[0x138] = 1;
        func_02021c7c();
        func_020bd690();
        nextMode = 2;
    } else if (data_0216013c[SCENE_SETUP_SELECTION] == SCENE_SETUP_CONTINUE) {
        nextMode = (u16)func_020f5574();
    }
    data_02160204[0x116] = 1;
    func_0210968c(3, -16, 30);
    func_02109790(3);
    func_02108eec(0, 1000);
    func_020a7ec8();
    func_0210dc88();
    data_02162868 = 0;
    data_0216bf84 = 0;
    return nextMode;
}

/* Initialize scene callbacks, model instances, effects and the two camera views. */
void func_020a7b18(void){
    s32 one=1;
    s32 zero;
    u8 *sceneObject;
    if(data_0216013c)return;
    func_020a2c20();
    func_0210f6d4();
    data_02162858[0]=(u32)func_020a7fe8;
    data_02162854=(u32)func_020a7fe8;
    func_0210b894();
    data_02162850=one;
    func_0210b750(1006);
    zero=0;
    data_02162850=zero;
    func_02120524(one);
    func_020eff5c(one);
    func_020a31c8(19);
    data_0216013c=func_0210c594(SCENE_SETUP_SIZE,data_02155c3c);
    *(u32 *)(data_0216013c+0)=(u32)func_020a8010;
    *(s32 *)(data_0216013c+4)=1011;
    func_0210d9e4(data_0216013c+0);
    *(u32 *)(data_0216013c+20)=(u32)func_020a8064;
    *(s32 *)(data_0216013c+24)=1000;
    func_0210db70(data_0216013c+20);
    *(u32 *)(data_0216013c+40)=(u32)func_020a809c;
    *(s32 *)(data_0216013c+44)=1000;
    func_0210dbd0(data_0216013c+40);
    *(u32 *)(data_0216013c+60)=(u32)func_020a80cc;
    *(s32 *)(data_0216013c+64)=1002;
    func_0210dae0(data_0216013c+60);
    *(u32 *)(data_0216013c+80)=(u32)func_020a80d0;
    *(s32 *)(data_0216013c+84)=1002;
    func_0210db40(data_0216013c+80);
    *(u32 *)(data_0216013c+100)=(u32)func_020a80d4;
    *(s32 *)(data_0216013c+104)=1016;
    func_0210d9e4(data_0216013c+100);
    *(u32 *)(data_0216013c+120)=(u32)func_020a80d8;
    *(s32 *)(data_0216013c+124)=1016;
    func_0210dab0(data_0216013c+120);
    *(u16 *)(data_0216013c + SCENE_SETUP_MODEL_ID)=996;
    {
        ScenePosition3D position;
        position.x=0;
        position.y=0;
        position.z=0;
        func_020f0154(*(u16 *)(data_0216013c + SCENE_SETUP_MODEL_ID));
        sceneObject=func_020f0a5c(*(u16 *)(data_0216013c + SCENE_SETUP_MODEL_ID));
        if(sceneObject){
            u8 *model=*(u8 **)sceneObject;
            *(s32 *)(model+0x6c)=position.x;
            *(s32 *)(model+0x70)=position.y;
            *(s32 *)(model+0x74)=position.z;
            *(s32 *)(model+0xf4)=one;
        }
        *(u16 *)(data_0216013c + SCENE_SETUP_FIRST_INSTANCE_ID)=501;
        func_020f0154(0x2764);
        func_020f0898(position,0x2764,501);
        *(u16 *)(data_0216013c + SCENE_SETUP_SECOND_INSTANCE_ID)=998;
        func_020f0154(0x2772);
        position.x=0;
        position.y=-0x32000;
        position.z=0;
        func_020f07b0(position,0x2711,*(u16 *)(data_0216013c + SCENE_SETUP_SECOND_INSTANCE_ID));
        sceneObject=func_020f0aa4(*(u16 *)(data_0216013c + SCENE_SETUP_SECOND_INSTANCE_ID));
        if(sceneObject){
            u8 *model=*(u8 **)sceneObject;
            *(u32 *)(sceneObject+20)|=1;
            *(s32 *)(model+0x6c)=*(s32 *)(sceneObject+4);
            *(s32 *)(model+0x70)=*(s32 *)(sceneObject+8);
            *(s32 *)(model+0x74)=*(s32 *)(sceneObject+12);
            *(s32 *)(model+0xf4)=one;
            func_020f1dd4(sceneObject,0);
        }
    }
    *(void **)(data_0216013c + SCENE_SETUP_EFFECTS)=func_020c3ca8();
    *(void **)(data_0216013c + SCENE_SETUP_CONTROLLER)=func_020c3c78();
    func_020c3660(*(void **)(data_0216013c + SCENE_SETUP_EFFECTS));
    func_020c46c4();
    func_020c4454();
    if(data_02160204[0xd6]==39){
        *(s32 *)(*(u8 **)(data_0216013c + SCENE_SETUP_CONTROLLER)+4)=0;
        data_02162830=30;
        data_02162834[0]=one;
        data_0216281c=2;
        data_02162820[0]=2;
    }
    else{
        *(s32 *)(*(u8 **)(data_0216013c + SCENE_SETUP_CONTROLLER)+4)=one;
        data_02162830=30;
        data_02162834[0]=0;
        data_0216281c=one;
        data_02162820[0]=2;
    }
    data_0216bf84=one;
}

