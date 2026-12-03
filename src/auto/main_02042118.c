/* 4 functions from 0x020416D4 to 0x02042634 (main), found by ds-decomp. */
#include "common.h"
extern s32 data_02162870[];
extern u8 *data_021600b8;
extern char data_02146384[],data_021463b0[],data_021463c8[],data_021463f0[];
extern s32 func_02044dd0(void),func_02052520(void *),func_02043964(u16),func_02052350(u16);
extern s32 func_0210c2f4(void *,void *);
extern void func_0204487c(void *),func_02044428(u16),func_0207af60(void);
extern char *func_0210eb98(const char *,...);
extern u8 *func_020f57e8(const char *);
extern void func_021167f0(void *,void *);
extern s32 func_020bdba0(u16);
extern void func_020477dc(void *,s32,s32),func_020bdb30(u16,s32),func_020f5714(s32,s32),func_02047490(void *);
extern u8 *data_02160204,*data_021600a8[2],*data_02160aec;
extern u16 data_02162908[4];
extern s32 data_02160144;
extern void func_02077684(void),func_02044618(void),func_02055fb8(void),func_02079874(void),func_020a4f04(void),field_update_node_warp(void),func_02056618(void),func_02056ac0(void);
extern s32 func_02042118(void);
extern s32 func_0203d960(s32),func_020a4f70(void);
extern u8 *func_02047820(u16);
extern void func_0203d970(void *),func_0203df40(void *);

extern u8 *data_02160200;
extern u16 data_021628f8;
extern u16 data_021626a8;
extern u8 *data_0216009c;
extern u8 *data_02155984;
extern s32 data_02146324[4];
extern void *data_02160c74[2];
extern u16 data_021626aa;
extern void func_02043b28(void);
extern s32 func_02043c10(void);
extern s32 func_020439a8(void);
extern void func_020441bc(void);
extern void func_02043de4(void);
extern void func_0207c17c(void);
extern void func_02044568(u16);
extern void func_020468b0(s32);
extern void func_0210d27c(s32);
extern void func_0210d6f4(void *);
extern void func_020522d4(void *, s32, s32);
extern void func_0207c5d8(void);
extern void func_0207c70c(void);
extern void func_0207c200(void);
extern void func_0207c3bc(void);
extern void func_02041a58(void);
extern s32 func_0207c578(void);
extern void func_0207b398(void);
extern u16 data_021628fa;
extern u8 *data_021600a8[2];
static inline s32 one_val(void) { return 1; }
extern u8 *data_021600f0;
extern u8 *data_02160204;
extern s32 func_02109754(s32);
extern s32 func_0207b32c(void);
extern s32 func_02044c98(void);
extern s32 func_0207ae24(void);
extern void func_0207c640(void);
extern void func_0207adbc(u8 *);
extern void func_0207c528(void);
extern void func_0207b2c0(void);
extern void func_0207c328(void);
extern void func_0207ace8(u8 *);
extern s32 func_0207ab34(u8 *);

#pragma push
#pragma optimization_level 2

#pragma pop

/* Update field interactions and actor animation, or begin the menu transition. */
s32 func_02042118(void) {
    u8 *player;
    u8 *field = data_021600a8[1];
    player = *(u8 **)(field + FIELD_CONTROLLER_PLAYER);
    if (*(s32 *)(field + FIELD_CONTROLLER_TRANSITION) != 0) {
        return 1;
    }
    func_02043b28();
    if (func_02043c10() != 0) {
        return 0;
    }
    if (data_02160204[0x85] == 0 || data_02160204[0x85] == 5) {
        if (func_020439a8() != 0) {
            return 0;
        }
    }
    func_020441bc();
    func_02043de4();
    if (*(u32 *)(data_02160200 + 0x34) & 0x40) {
        func_0207c17c();
    }
    if (field[FIELD_CONTROLLER_OBJECT_ACTION] == 2) {
        func_02044568(*(u16 *)(field + FIELD_CONTROLLER_OBJECT_ACTION_ID));
    }
    {
        u8 *currentField = data_021600a8[1];
        if (currentField[FIELD_CONTROLLER_TOUCH_MODE] == 3 && data_021628f8 != 0) {
            s32 touchX = data_02162908[0];
            s32 touchY = data_02162908[1];
            s32 menuTouched;
            if (touchX >= 0 && touchX <= 0x2e && touchY >= 0xb3 && touchY <= 0xc0) {
                menuTouched = 1;
            } else {
                menuTouched = 0;
            }
            if (menuTouched != 0) {
                goto open_menu;
            }
        }
        if (data_021626a8 & FIELD_INPUT_X) {
        open_menu:;
            {
                u32 actorFlags = *(u32 *)(*(u8 **)(currentField + FIELD_CONTROLLER_PLAYER) + FIELD_ACTOR_FLAGS);
                if (!(actorFlags & 0x400) && !(actorFlags & 0x800) && !(actorFlags & 0x1000) && *(s32 *)(currentField + FIELD_CONTROLLER_TRANSITION) == 0) {
                    u16 cameraMode;
                    data_02160204[0x7a] = 1;
                    func_020468b0(1);
                    func_0203d970(player);
                    func_0203df40(player);
                    cameraMode = *(u16 *)(data_0216009c + 0x60);
                    if (cameraMode != 0) {
                        if (cameraMode == 5) {
                            data_02160204[0x84] = 0;
                            *(s32 *)(data_02160204 + 0x80) = *(s32 *)(player + 8) - *(s32 *)(data_02155984 + 0x28);
                        } else if (cameraMode == 6) {
                            data_02160204[0x84] = 1;
                            *(s32 *)(data_02160204 + 0x80) = *(s32 *)(player + 0) - *(s32 *)(data_02155984 + 0x20);
                        }
                        data_02160204[0x85] = 5;
                    }
                    *(u16 *)(data_02160204 + 0x11a) = 2;
                    func_0210d27c(0xb);
                    data_02146324[3] = 0xb;
                    *(s32 *)(field + FIELD_CONTROLLER_TRANSITION) = 1;
                    func_0210d6f4(data_02160c74[0]);
                    return 1;
                }
            }
        }
    }
    {
        u32 actorFlags = *(u32 *)(player + FIELD_ACTOR_FLAGS);
        if (!(actorFlags & 0x800) || ((actorFlags & 0x800) && (actorFlags & 0x400))) {
            s32 useFastAnimation = 1;
            if (!(actorFlags & 0x800)) {
                if ((data_021626aa & 2) || (actorFlags & 0x80)) {
                    useFastAnimation = 0;
                }
            }
            if ((actorFlags & 2) || (actorFlags & 0x40) || (actorFlags & 0x400)) {
                func_020522d4(player, 1, useFastAnimation);
            } else {
                func_020522d4(player, 0, useFastAnimation);
            }
        }
    }
    func_0207c5d8();
    func_0207c70c();
    func_0207c200();
    func_0207c3bc();
    func_02041a58();
    if (func_0207c578() == 0) {
        func_0207b398();
    }
    return 0;
}

/* Dispatch field interaction modes, update the HUD, and synchronize the player position and camera. */
void func_020423f8(void) {
u8 *player,*field;
if(data_02160204[0x12a]&2) {func_02077684();return;}
field=data_021600a8[1];
if(data_02160204[0x7e]==0) {
player=*(u8 **)(field+FIELD_CONTROLLER_PLAYER);
switch(*(u32 *)(field+FIELD_CONTROLLER_MODE)) {
case 0:func_02042118();break;
case 1:
if(func_0203d960(1))*(s32 *)(field+FIELD_CONTROLLER_TRANSITION)=1;
{u8 *selectedActor=func_02047820(*(u16 *)(field+FIELD_CONTROLLER_SELECTED_ACTOR));if(selectedActor)*(s32 *)(selectedActor+0xc8)=1;}break;
case 4:if(data_02162908[2]==0)*(s32 *)(field+FIELD_CONTROLLER_MODE)=0;break;
case 6:func_02044618();break;
case 7:data_02160144=-1;func_02055fb8();data_02160144=0;break;
case 8:func_02079874();break;
case 10:
field[FIELD_CONTROLLER_HUD_FLAGS]&=0xdf;
if(func_020a4f70()) {
func_020a4f04();
*(u32 *)(player+FIELD_ACTOR_FLAGS)&=~0x800;
data_02160204[0x11e]=2;data_02160204[0xd8]=1;
*(s32 *)(field+FIELD_CONTROLLER_MODE)=1;*(s32 *)(field+FIELD_CONTROLLER_TRANSITION)=1;
}break;
case 13:field_update_node_warp();break;
}
func_02056618();func_02056ac0();
if(data_02160aec) {
*(s32 *)(data_02160aec+FIELD_MAP_PLAYER_X)=*(s32 *)player;
*(s32 *)(data_02160aec+FIELD_MAP_PLAYER_Y)=*(s32 *)(player+4);
*(s32 *)(data_02160aec+FIELD_MAP_PLAYER_Z)=*(s32 *)(player+8);
}
func_0203d970(player);func_0203df40(player);
}else{
if(*(s32 *)(field+FIELD_CONTROLLER_MODE)==7) {data_02160144=-1;func_02055fb8();data_02160144=0;}
if(*(s32 *)(data_021600a8[1]+FIELD_CONTROLLER_MODE)==10) {
data_021600a8[1][FIELD_CONTROLLER_HUD_FLAGS]&=0xdf;
if(func_020a4f70()) {
func_020a4f04();
data_02160204[0x11e]=2;data_02160204[0xd8]=1;
*(s32 *)(data_021600a8[1]+FIELD_CONTROLLER_MODE)=1;
*(s32 *)(data_021600a8[1]+FIELD_CONTROLLER_TRANSITION)=1;
}
}
func_02056618();func_02056ac0();
}
}
