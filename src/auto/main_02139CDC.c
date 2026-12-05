/* 7 functions from 0x02139CDC to 0x0213A394 (main), found by ds-decomp. */
#include "common.h"
extern u32 data_02155c3c,data_02162830,data_02162834,data_0216281c,data_02162820;
extern char data_0215ccfc[];
extern void func_02089550(void),func_02089578(void),func_0213a06c(void),func_0213a0b0(void),func_0213a0b4(void);
extern void func_0210f6d4(void),func_020a31c8(s32);
extern void *func_0210c594(u32,u32);
extern void func_0210d9e4(void *),func_0210db70(void *),func_0210dbd0(void *);
extern void *func_020a94b8(void *),*func_020a8604(s32,s32);
extern void func_020a8810(void *,s32);
extern void func_020a9830(void *,void *,s32,s32,s32,s32);
extern void func_020a9610(void *,void *,void *,void *,s32,s32);

#include "backup_message.h"
typedef BackupMessageState Unk_021769fc;

extern Unk_021769fc *data_021769fc;
extern u32 data_02162868;
extern u32 data_0216bf84;
extern void func_0210968c(u32, u32, u32);
extern void func_02109790(u32);
extern void func_02139cdc(void);
extern void func_02139ee4(void);
extern void func_0210dc88(void);
extern s32 func_0210723c(void);

extern u32 data_02162858;
extern u32 data_02162854;
extern void func_020a994c(void *);
extern void func_020a98a0(void *);
extern void func_020a9544(void *);
extern void func_020a3b84(void);
extern void func_0210da14(void *);
extern void func_0210dba0(void *);
extern void func_0210dbe8(void *);
extern void func_0210c5dc(void *);
extern void func_0210e290(s32);
extern void func_0210f138(void);
/* Initialize the backup message scene and its four textured text lines. */
void func_02139cdc(void) {
s16 lineIndex; u32 lineOffset;
#define BACKUP_SCENE ((u8 *)data_021769fc)
if(data_021769fc) return;
func_0210f6d4();
data_02162858=(u32)func_02089550; data_02162854=(u32)func_02089578;
data_021769fc=func_0210c594(BACKUP_MESSAGE_STATE_SIZE,data_02155c3c);
func_020a31c8(21);
*(u32 *)(BACKUP_SCENE)=(u32)func_0213a06c; *(u32 *)(BACKUP_SCENE+4)=1011;
func_0210d9e4(BACKUP_SCENE);
*(u32 *)(BACKUP_SCENE+0x14)=(u32)func_0213a0b0; *(u32 *)(BACKUP_SCENE+0x18)=1000;
func_0210db70(BACKUP_SCENE+0x14);
*(u32 *)(BACKUP_SCENE+0x28)=(u32)func_0213a0b4; *(u32 *)(BACKUP_SCENE+0x2c)=1000;
func_0210dbd0(BACKUP_SCENE+0x28);
*(void **)(BACKUP_SCENE+0x40)=func_020a94b8(data_0215ccfc);
for(lineIndex=0;lineIndex<BACKUP_MESSAGE_LINE_COUNT;lineIndex++){
if((u16)(s16)(lineIndex-2)<=1){lineOffset=lineIndex*BACKUP_MESSAGE_LINE_STRIDE;*(void **)(BACKUP_SCENE+lineOffset+0x44)=func_020a8604(5,1);}
else {lineOffset=lineIndex*BACKUP_MESSAGE_LINE_STRIDE;*(void **)(BACKUP_SCENE+lineOffset+0x44)=func_020a8604(4,1);}
func_020a8810(*(void **)(BACKUP_SCENE+lineOffset+0x44),20);
func_020a9830(BACKUP_SCENE+0x48+lineOffset,BACKUP_SCENE+0x7c+lineOffset,BACKUP_MESSAGE_TEXT_WIDTH,BACKUP_MESSAGE_TEXT_HEIGHT,0,0);
func_020a9610(BACKUP_SCENE+0x7c+lineOffset,*(void **)(BACKUP_SCENE+0x40),(void *)1,*(void **)(BACKUP_SCENE+lineOffset+0x44),0,0);
}
data_02162830=30;data_02162834=1;data_0216281c=2;data_02162820=2;
#undef BACKUP_SCENE
}

void func_02139ee4(void) {
    /* Destroy the backup-message scene, its four text lines and registered tasks. */
    u8 lineIndex;

    if (data_021769fc == NULL) {
        return;
    }

    for (lineIndex = 0; lineIndex < BACKUP_MESSAGE_LINE_COUNT; lineIndex++) {
        u32 lineOffset = lineIndex * BACKUP_MESSAGE_LINE_STRIDE;
        void *textRenderer;

        func_020a994c((u8 *)data_021769fc + BACKUP_MESSAGE_LINE_TASK + lineOffset);
        func_020a98a0((u8 *)data_021769fc + BACKUP_MESSAGE_LINE_TASK + lineOffset);
        textRenderer = *(void **)((u8 *)data_021769fc + lineOffset + BACKUP_MESSAGE_LINE_TEXTURE);
        (*(void (**)(void *))((u8 *)textRenderer + 0xc))(textRenderer);
    }

    func_020a9544(*(void **)((u8 *)data_021769fc + BACKUP_MESSAGE_TEXT_BANK));
    func_020a3b84();
    func_0210da14(data_021769fc);
    func_0210dba0((u8 *)data_021769fc + 0x14);
    func_0210dbe8((u8 *)data_021769fc + 0x28);
    if (data_021769fc != NULL) {
        func_0210c5dc(data_021769fc);
        data_021769fc = NULL;
    }
    func_0210e290(0);
    data_02162858 = 0;
    data_02162854 = 0;
    func_0210f138();
}

s32 func_02139fc4(void) {
    /* Fade in the backup-message scene, wait for completion, then fade out and destroy it. */
    data_02162868 = 1;
    data_0216bf84 = 0;
    func_0210968c(3, 16, 1);
    func_02139cdc();
    func_0210968c(3, 0, 30);
    func_02109790(3);
    for (;;) {
        if (data_021769fc->complete != 0) break;
        func_0210dc88();
    }
    func_0210968c(3, -16, 20);
    func_02109790(3);
    func_02139ee4();
    func_0210dc88();
    data_02162868 = 0;
    return 36;
}

/* Probe backup access until it succeeds; show the message after a failed probe. */
void func_0213a06c(void) {
    if (data_021769fc->showMessage != 0) return;
    if (func_0210723c() == 0) {
        data_021769fc->showMessage++;
    } else {
        data_021769fc->complete = 1;
    }
}

void func_0213a0b0(void) {
}

extern void func_0213a248(int,int,int,int,void *,u8,int,int);
extern void func_0209250c(int,int,int,int,int,int,int,int,int,int,int,int,int);
extern void func_020a8810(void *, int);
/* Draw the backup message panel and position its four text lines while the message is visible. */
void func_0213a0b4(void) {
if(data_021769fc->showMessage != BACKUP_MESSAGE_SHOW) return;
func_0209250c(1,1,0x20,0x30,0xc2,0x38,8,16,2,2,2,2,0x66);
func_0213a248(0,(40 << 12),(56 << 12),BACKUP_MESSAGE_TEXT_Z,(void *)14,0,0,0);
*(s32 *)(*(u8 **)((u8 *)data_021769fc+BACKUP_MESSAGE_LINE_TEXTURE+0*BACKUP_MESSAGE_LINE_STRIDE)+0x40)=1;
func_020a8810(*(void **)((u8 *)data_021769fc+BACKUP_MESSAGE_LINE_TEXTURE+0*BACKUP_MESSAGE_LINE_STRIDE),22);
func_0213a248(1,(99 << 12),(56 << 12),BACKUP_MESSAGE_TEXT_Z,(void *)15,0,0,0);
*(s32 *)(*(u8 **)((u8 *)data_021769fc+BACKUP_MESSAGE_LINE_TEXTURE+1*BACKUP_MESSAGE_LINE_STRIDE)+0x40)=1;
func_020a8810(*(void **)((u8 *)data_021769fc+BACKUP_MESSAGE_LINE_TEXTURE+1*BACKUP_MESSAGE_LINE_STRIDE),22);
func_0213a248(2,(40 << 12),(70 << 12),BACKUP_MESSAGE_TEXT_Z,(void *)17,0,0,0);
*(s32 *)(*(u8 **)((u8 *)data_021769fc+BACKUP_MESSAGE_LINE_TEXTURE+2*BACKUP_MESSAGE_LINE_STRIDE)+0x40)=1;
func_020a8810(*(void **)((u8 *)data_021769fc+BACKUP_MESSAGE_LINE_TEXTURE+2*BACKUP_MESSAGE_LINE_STRIDE),22);
func_0213a248(3,(40 << 12),(84 << 12),BACKUP_MESSAGE_TEXT_Z,(void *)18,0,0,0);
*(s32 *)(*(u8 **)((u8 *)data_021769fc+BACKUP_MESSAGE_LINE_TEXTURE+3*BACKUP_MESSAGE_LINE_STRIDE)+0x40)=1;
func_020a8810(*(void **)((u8 *)data_021769fc+BACKUP_MESSAGE_LINE_TEXTURE+3*BACKUP_MESSAGE_LINE_STRIDE),22);
}

extern void func_0203bc34(void *, void *, void *, int, int, int);
extern void func_020a9610(void *, void *, void *, void *, int, int);
extern void func_020a98ac(void *);
extern void func_020a98f4(void *);
/* Position a backup-message text line and render it with the requested alignment. */
void func_0213a248(int lineIndex, int xFx, int yFx, int depth, void *textId, u8 alignment, int textX, int textY) {
    u32 lineOffset = lineIndex * BACKUP_MESSAGE_LINE_STRIDE;
    func_020a994c((u8 *)data_021769fc + BACKUP_MESSAGE_LINE_TASK + lineOffset);
    if (!textId) return;
    *(int *)(*(u8 **)((u8 *)data_021769fc + lineOffset + BACKUP_MESSAGE_LINE_TEXTURE) + TEXT_RENDERER_Z) = (depth + BACKUP_MESSAGE_DEPTH_BIAS) << 12;
    *(int *)(*(u8 **)((u8 *)data_021769fc + lineOffset + BACKUP_MESSAGE_LINE_TEXTURE) + TEXT_RENDERER_X) = xFx;
    *(int *)(*(u8 **)((u8 *)data_021769fc + lineOffset + BACKUP_MESSAGE_LINE_TEXTURE) + TEXT_RENDERER_Y) = yFx;
    switch (alignment) {
    case TEXT_ALIGN_RIGHT:
        func_0203bc34(*(void **)((u8 *)data_021769fc + BACKUP_MESSAGE_TEXT_BANK), *(void **)((u8 *)data_021769fc + lineOffset + BACKUP_MESSAGE_LINE_TEXTURE), textId, textX, textY, TEXT_ALIGN_RIGHT);
        break;
    case TEXT_ALIGN_CENTER:
        func_0203bc34(*(void **)((u8 *)data_021769fc + BACKUP_MESSAGE_TEXT_BANK), *(void **)((u8 *)data_021769fc + lineOffset + BACKUP_MESSAGE_LINE_TEXTURE), textId, textX, textY, TEXT_ALIGN_CENTER);
        break;
    default:
        func_020a9610((u8 *)data_021769fc + BACKUP_MESSAGE_LINE_READER + lineOffset, *(void **)((u8 *)data_021769fc + BACKUP_MESSAGE_TEXT_BANK), textId, *(void **)((u8 *)data_021769fc + lineOffset + BACKUP_MESSAGE_LINE_TEXTURE), 0, 0);
        func_020a98ac((u8 *)data_021769fc + BACKUP_MESSAGE_LINE_TASK + lineOffset);
        func_020a98f4((u8 *)data_021769fc + BACKUP_MESSAGE_LINE_TASK + lineOffset);
    }
}

