/* 28 functions from 0x020BA63C to 0x020BB558 (main), found by ds-decomp. */
#include "common.h"
#include "gx_registers.h"
extern u8 *data_02160204;
extern u16 data_021626a8,data_021628f8,data_021626aa;
extern s32 func_02064b3c(s32,s32,s32,s32);
extern void func_020a98f4(void *),func_020a994c(void *),func_020a98ac(void *);
extern void func_0210d27c(s32);

extern void func_02110b94(void *);
extern void func_02110d94(void *);
extern void func_020ba9c4(u8 *);
extern void func_020baae0(u8 *);
extern u8 *func_020c9b24(void *, u32, u32);
extern void func_020babe8(void);
extern void func_020ba948(u8 *);
extern void func_020baa74(u8 *);
extern void func_020c4c60(void *, s32);
extern void func_0211137c(void *, void *);
extern u8 *func_02111d7c(void *, u32);
extern void *func_02022068(u32);
extern void func_020a98a0(void *);
extern void func_020a9544(void *);
extern void func_0210c5dc(void *);
extern void func_020a9610(void *, void *, void *, void *, s32, s32);
extern void *ui_child_list_get(void *, u32);
extern void func_020c738c(void *, u32, u32);
extern void **data_021601ec;
extern void *func_020c8b10(void);
extern void func_020c7894(void *);
extern u16 data_02143954[];
extern void func_020c52c0(void);
extern u8 data_021601f0;
extern u32 data_02162868;
extern u32 data_0216bf84;
extern void draw_textbox_frame(u8 *);
extern void func_020c83f4(u8 *, s32, s32, s32);
extern void func_020c8640(u8 *, u32);
extern void func_020c4e00(void *, u32);
extern void func_020c4fa4(void *);
extern void func_0210968c(u32, u32, u32);
extern void func_02109790(u32);
extern void func_02108e54(u32);
extern void func_020bad3c(void);
extern void func_020baeb0(void);
extern void func_0210dc88(void);

extern u32 data_02162858[2];
extern u32 data_02162854;
extern u8 data_0216242c[20];
extern void *data_02155984;
extern void func_020a3b84(void);
extern void func_020eb344(u32, u32);
extern void func_020ec218(void);
extern void func_0210e290(u32);
extern void func_020c4bec(void *);
extern void func_020c4c1c(void *);
extern void func_020c4c4c(void *);
extern void func_0210da14(void *);
extern void func_0210dba0(void *);
extern void func_0210dbe8(void *);
extern void func_0210f138(void);


/* Release the active scene's resources and frame callbacks, then reset rendering. */
void func_020baeb0(void) {
    u8 **sceneSlots = (u8 **)&data_021601f0;
    if (sceneSlots[1] == NULL) {
        return;
    }
    data_0216bf84 = 0;
    func_020a3b84();
    func_020eb344(3, 1);
    func_020ec218();
    func_0210e290(0);
    data_02162858[0] = 0;
    data_02162854 = 0;
    data_02155984 = data_0216242c;
    if (sceneSlots[1] != NULL) {
        func_020c4bec(*(void **)(sceneSlots[1] + 0x40));
        *(void **)(sceneSlots[1] + 0x40) = NULL;
        func_020c4c1c(*(void **)(sceneSlots[1] + 0x3c));
        *(void **)(sceneSlots[1] + 0x3c) = NULL;
        func_020c4c4c(*(void **)(sceneSlots[1] + 0x44));
        *(void **)(sceneSlots[1] + 0x44) = NULL;
        func_020c4c4c(*(void **)(sceneSlots[1] + 0x4c));
        *(void **)(sceneSlots[1] + 0x4c) = NULL;
        func_0210da14(sceneSlots[1]);
        func_0210dba0(sceneSlots[1] + 0x14);
        func_0210dbe8(sceneSlots[1] + 0x28);
        if (sceneSlots[1] != NULL) {
            func_0210c5dc(sceneSlots[1]);
            sceneSlots[1] = NULL;
        }
    }
    func_0210f138();
}

void func_020bafb4(void) {
    /* Reset main BG3 scrolling and enable all backgrounds and sprites for the menu. */
    *(volatile u32 *)GX_REG_BG3_SCROLL = 0;
    *(volatile u32 *)GX_REG_DISPCNT = (*(volatile u32 *)GX_REG_DISPCNT & ~GX_DISPLAY_PLANES_MASK) | GX_DISPLAY_PLANES_MASK;
}

void func_020bafdc(void) {
    func_020c52c0();
}

/* Draw the active menu's main-screen animated panel strips at depth ten. */
void func_020bafe8(void) {
    u8 *menuScreen = *(u8 **)(&data_021601f0 + 4);
    func_020c4c60(*(void **)(menuScreen + MENU_SCREEN_FRAME), 10);
}

void func_020bb008(void) {
    /* Draw the menu's sub-screen animated panel strips and frame. */
    func_020c4e00(*(void **)(*(u8 **)((u8 *)&data_021601f0 + 4) + MENU_SCREEN_FRAME), 10);
    func_020c4fa4(*(void **)(*(u8 **)((u8 *)&data_021601f0 + 4) + MENU_SCREEN_STATE));
}

extern void *data_02155c3c;
extern u8 data_02151034[];
extern u8 data_0215103c[];
extern u8 data_02151044[];
extern void *func_0210c594(s32, void *);
extern u8 *func_020a84b8(s32, s32);
extern u8 *func_020a8604(s32, s32);
extern void func_020a8810(void *, s32);
extern void *func_020a94b8(void *);
extern void func_020a9830(void *, void *, s32, s32, s32, s32);
extern void func_020bb294(u8 *, int);
void *func_020bb034(s32 taskMode) {
    /* Create the battle status, event-name, and system-message text panels. */
    BattleTextPanels *panels = func_0210c594(0x114, data_02155c3c);
    u16 panelIndex;

    for (panelIndex = 0; panelIndex < 3; panelIndex++) {
        if (panelIndex == 1) {
            if (taskMode == 0) {
                panels->textures[panelIndex] = (BattleTextPanelTexture *)func_020a84b8(5, 3);
            } else if (taskMode == 1) {
                panels->textures[panelIndex] = (BattleTextPanelTexture *)func_020a8604(5, 3);
            }
            panels->textures[panelIndex]->depth = 0x2bd000;
            panels->textures[panelIndex]->x = 0x1a000;
            panels->textures[panelIndex]->y = 0x14000;
        } else if (panelIndex == 0) {
            if (taskMode == 0) {
                panels->textures[panelIndex] = (BattleTextPanelTexture *)func_020a84b8(4, 1);
            } else if (taskMode == 1) {
                panels->textures[panelIndex] = (BattleTextPanelTexture *)func_020a8604(4, 1);
            }
            panels->textures[panelIndex]->depth = 0x2bd000;
            panels->textures[panelIndex]->x = 0x18000;
            panels->textures[panelIndex]->y = 0x2000;
        } else if (panelIndex == 2) {
            panels->textures[panelIndex] = (BattleTextPanelTexture *)func_020a84b8(4, 1);
            panels->textures[panelIndex]->depth = 0x2bd000;
            panels->textures[panelIndex]->x = 0x18000;
            panels->textures[panelIndex]->y = 0x2000;
        }

        func_020a8810(panels->textures[panelIndex], 7);
        if (panelIndex == 1) {
            panels->messages[panelIndex] = func_020a94b8(data_02151034);
            func_020a9830(panels->printTasks[panelIndex], panels->textCursors[panelIndex], 0xf0, 0x40, 0, 0);
        } else if (panelIndex == 0) {
            panels->messages[panelIndex] = func_020a94b8(data_0215103c);
            func_020a8810(panels->textures[panelIndex], 0x11);
            func_020a9830(panels->printTasks[panelIndex], panels->textCursors[panelIndex], 0x80, 0x10, 0, 0);
        } else if (panelIndex == 2) {
            panels->messages[panelIndex] = func_020a94b8(data_02151044);
            func_020a9830(panels->printTasks[panelIndex], panels->textCursors[panelIndex], 0x80, 0x10, 0, 0);
        }

        panels->messageIds[panelIndex] = 1;
        func_020bb294((u8 *)panels, (u8)panelIndex);
    }

    return panels;
}

void func_020bb234(BattleTextPanels *panels) {
    /* Remove print tasks and release all three panels' message resources and textures. */
    u16 panelIndex;
    if (panels == NULL) {
        return;
    }
    for (panelIndex = 0; panelIndex < BATTLE_TEXT_PANEL_COUNT; panelIndex++) {
        void *texture;
        func_020a98a0(panels->printTasks[panelIndex]);
        func_020a9544(panels->messages[panelIndex]);
        texture = panels->textures[panelIndex];
        ((void (*)(void *))(*(void **)((u8 *)texture + BATTLE_TEXT_TEXTURE_DESTROY_CALLBACK)))(texture);
    }
    if (panels != NULL) {
        func_0210c5dc(panels);
    }
}

/* Reset one battle text panel's cursor to its selected message and texture. */
void func_020bb294(u8 *panels, s32 panelIndex) {
    func_020a9610(((BattleTextPanels *)panels)->textCursors[panelIndex], ((BattleTextPanels *)panels)->messages[panelIndex], (void *)((BattleTextPanels *)panels)->messageIds[panelIndex], ((BattleTextPanels *)panels)->textures[panelIndex], 0, 0);
}

/* Handle dialogue reveal/advance input and animate the waiting prompt. */
void func_020bb2d8(u8 *dialogue){
s32 newSkipPress=0;
if(!dialogue)return;
if(*(u32 *)(dialogue+DIALOGUE_FLAGS)&1)data_02160204[0x121]|=1;
if((*(u32 *)(dialogue+DIALOGUE_FLAGS)&1)&&!(*(u32 *)(dialogue+DIALOGUE_FLAGS)&4)){
if((data_021626a8&1)||data_021628f8||(data_021626aa&0x400)||func_02064b3c(216,4,40,14)){
if((data_021626aa&0x400)||func_02064b3c(216,4,40,14)){
if(!(data_02160204[0x121]&2))newSkipPress=1;
data_02160204[0x121]|=2;
}
if(*(u32 *)(dialogue+DIALOGUE_TEXT_REMAINING)==0)*(u32 *)(dialogue+DIALOGUE_FLAGS)|=2;
if(!(*(u32 *)(dialogue+DIALOGUE_FLAGS)&2)){
func_020a98f4(dialogue+DIALOGUE_TEXT_RUN);
*(u32 *)(dialogue+DIALOGUE_FLAGS)|=2;*(u16 *)(dialogue+DIALOGUE_PROMPT_FLAGS)|=0x40;
}else{
func_020a994c(dialogue+DIALOGUE_TEXT_RUN);
if((data_021626a8&1)||data_021628f8||newSkipPress)func_0210d27c(2);
*(u32 *)(dialogue+DIALOGUE_FLAGS)&=~2;
if(*(u32 *)(dialogue+DIALOGUE_FLAGS)&8)*(u32 *)(dialogue+DIALOGUE_FLAGS)|=4;
else{
++*(u32 *)(dialogue+DIALOGUE_PAGE_INDEX);func_020bb294(dialogue,1);
if(!*(u32 *)(dialogue+0xdc))*(u32 *)(dialogue+DIALOGUE_FLAGS)|=4;
else{func_020a98ac(dialogue+DIALOGUE_TEXT_RUN);*(u16 *)(dialogue+DIALOGUE_PROMPT_FLAGS)&=0xffbf;}
}
}
}
}
if(!*(u32 *)(dialogue+DIALOGUE_TEXT_REMAINING))*(u16 *)(dialogue+DIALOGUE_PROMPT_FLAGS)|=0x40;
if(!(*(u16 *)(dialogue+DIALOGUE_PROMPT_FLAGS)&0x40)){dialogue[DIALOGUE_PROMPT_FRAME]=0;return;}
++*(s8 *)(dialogue+DIALOGUE_PROMPT_FRAME);*(s8 *)(dialogue+DIALOGUE_PROMPT_FRAME)=*(s8 *)(dialogue+DIALOGUE_PROMPT_FRAME)%30;
}

/* Draw the textbox frame when dialogue input is enabled. */
void func_020bb508(u8 *dialogue) {
    if (dialogue == NULL) {
        return;
    }
    if (*(u32 *)(dialogue + DIALOGUE_FLAGS) & DIALOGUE_INPUT_ENABLED) {
        draw_textbox_frame(dialogue);
    }
}

extern void func_020bbb1c(void);
extern void func_020bbc24(void);
extern void func_020a98a0(void *);
extern void func_020a9544(void *);
extern void func_0210c5dc(void *);
extern void func_020a9610(void *, void *, void *, void *, s32, s32);
/* Draw the dialogue decorations selected by flag bits 0x10 and 0x20. */
void func_020bb528(u8 *dialogue) {
    if (dialogue == NULL) {
        return;
    }
    if (*(u32 *)(dialogue + DIALOGUE_FLAGS) & 0x10) {
        func_020bbb1c();
    }
    if (*(u32 *)(dialogue + DIALOGUE_FLAGS) & 0x20) {
        func_020bbc24();
    }
}

