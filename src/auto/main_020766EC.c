/* 23 functions from 0x02075C08 to 0x0207698C (main), found by ds-decomp. */
#include "common.h"
#include "touch_row.h"
extern u8 gSinCosTable[];
extern u32 func_020764e4(void);
typedef struct { u32 a, b, c; } Unk_02075c08;
extern void *func_02109b14(s32, void *);
extern void func_02006dc4(void *, u32);
extern void func_0200439c(void);
extern void func_020043f8(void *, u32, u32);
extern void func_02004544(void);
extern void func_02004588(void);
extern void func_020045bc(u32, u32, u32);
extern void func_0200462c(void);
extern void func_0203be4c(void *);

extern void linked_list_remove(void);

extern void func_0207630c(void);

extern u32 func_020764e4(void);

extern void func_020772b8(void);
extern void func_02077180(s32, s32);
extern void func_02077110(s32);
extern void func_020763ec(u32);
extern void func_02107104(void);
extern void func_0210c5dc(void *);
extern void func_0210dba0(void *);
extern void func_0210dbe8(void *);
extern void func_0210da14(void *);
extern void func_0210dc2c(void *);
extern void func_0210e290(s32);
extern void func_0210f138(void);
extern u32 data_02162858;
extern u32 data_02162854;
extern void func_0207763c(void);
extern void func_02108ea4(s32, s32, s32);
extern void func_02075fb8(s32);
extern u16 data_021626a8;
extern s16 data_02162908[4];
extern u16 data_021628f8;

extern u8 *data_021600ec;
extern void func_020766ec(void);

extern void func_0210968c(s32, s32, s32);
extern void func_02108eec(s32, s32);
extern s32 func_02109264(u32);
extern void func_021089e8(u32, s32, u32);
extern void func_0210dc88(void);
extern void func_02109790(s32);
extern void func_02008250(u32);
extern void func_020766ec(void);

/* Release credits resources and tasks, disable frame capture, and reset scene callbacks. */
void func_020766ec(void) {
    func_02107104();
    func_02075c98();
    if (data_021600ec != NULL) {
        if (*(void **)(data_021600ec + CREDITS_ENTRY_TABLE) != NULL) {
            func_0210c5dc(*(void **)(data_021600ec + CREDITS_ENTRY_TABLE));
            *(void **)(data_021600ec + CREDITS_ENTRY_TABLE) = NULL;
        }
        func_0210dba0(data_021600ec + CREDITS_MAIN_DRAW_TASK);
        func_0210dbe8(data_021600ec + CREDITS_SUB_DRAW_TASK);
        func_0210da14(data_021600ec);
        func_0210dc2c(data_021600ec + CREDITS_TRANSFER_TASK);
        if (data_021600ec != NULL) {
            func_0210c5dc(data_021600ec);
        }
        data_021600ec = NULL;
    }
    func_0210e290(0);
    data_02162858 = 0;
    data_02162854 = 0;
    func_0210f138();
}

/* Draw the upper credits image and scrolling text during playback. */
void func_020767a0(void) {
    u8 *credits = (u8 *)func_020764e4();
    switch (*(u8 *)(credits + CREDITS_PHASE)) {
    case CREDITS_PHASE_PLAYING:
        func_020772b8();
        if (*(s32 *)(credits + CREDITS_FRAME) <= CREDITS_LAST_IMAGE_FRAME) {
            func_02077180(0, *(s32 *)(credits + CREDITS_PAGE_FRAME));
        }
        func_02077110(*(s32 *)(credits + CREDITS_FRAME));
        break;
    case CREDITS_PHASE_SKIP_REQUESTED:
    case CREDITS_PHASE_ENDING:
    case CREDITS_PHASE_FINISHED:
        break;
    }
}

/* Draw the lower credits image and scrolling text, or the skip prompt while ending. */
void func_020767fc(void) {
    u8 *credits = (u8 *)func_020764e4();
    switch (*(u8 *)(credits + CREDITS_PHASE)) {
    case CREDITS_PHASE_PLAYING:
        func_020772b8();
        if (*(s32 *)(credits + CREDITS_FRAME) <= CREDITS_LAST_IMAGE_FRAME) {
            func_02077180(1, *(s32 *)(credits + CREDITS_PAGE_FRAME));
        }
        func_02077110(*(s32 *)(credits + CREDITS_FRAME) + CREDITS_SUB_TEXT_SCROLL_OFFSET);
        break;
    case CREDITS_PHASE_SKIP_REQUESTED:
        break;
    case CREDITS_PHASE_ENDING:
        func_020763ec(*(u32 *)(credits + CREDITS_SELECTED_OPTION));
        break;
    case CREDITS_PHASE_FINISHED:
        break;
    }
}

/* Advance credits playback, handle skipping, and prepare upcoming page textures. */
void func_02076868(void) {
    u8 *credits = (u8 *)func_020764e4();
    s32 frame = *(s32 *)(credits + CREDITS_FRAME);
    if (frame <= CREDITS_LAST_FRAME) {
        *(s32 *)(credits + CREDITS_FRAME) = frame + 1;
    } else {
        func_0207763c();
        *(u8 *)(credits + CREDITS_PHASE) = CREDITS_PHASE_ENDING;
        return;
    }
    frame = *(s32 *)(credits + CREDITS_FRAME);
    if (frame < CREDITS_START_FRAME) {
        *(s32 *)(credits + CREDITS_PAGE_FRAME) = 0;
    } else {
        *(s32 *)(credits + CREDITS_PAGE_FRAME) = (frame - CREDITS_START_FRAME) % CREDITS_PAGE_FRAMES;
    }
    if (data_021626a8 & CREDITS_SKIP_BUTTON) {
        *(u8 *)(credits + CREDITS_PHASE) = CREDITS_PHASE_SKIP_REQUESTED;
        func_02108ea4(0, CREDITS_MUSIC_STOP_TIME, 1);
        return;
    }
    func_02075fb8(*(s32 *)(credits + CREDITS_FRAME));
}

u8 func_02076914(unsigned long rowIndex)
{
  /* Test whether an enabled, valid touch lies inside the selected row. */
  s32 rowTop;
  s32 rowBottom;
  s16 touchX;
  s16 sampledY;
  s16 touchY;
  if ((*((u16 *) (((u8 *) data_02162908) + TOUCH_SAMPLE_VALID_OFFSET))) == 0)
  {
    return 0;
  }
  if (data_021628f8 == 0)
  {
    return 0;
  }
  rowTop = (rowIndex * TOUCH_ROW_STRIDE) + TOUCH_ROW_TOP;
  rowBottom = rowBottom;
  rowBottom = (rowIndex * TOUCH_ROW_STRIDE) + TOUCH_ROW_BOTTOM;
  sampledY = data_02162908[1];
  touchX = data_02162908[0];
  touchY = sampledY;
  return (u8) ((((touchX >= TOUCH_ROW_LEFT) && (touchX <= TOUCH_ROW_RIGHT)) && (touchY >= rowTop)) && (touchY <= rowBottom));
}

