/* 36 functions from 0x0210D6D8 to 0x0210E694 (main), found by ds-decomp. */
#include "common.h"
#include "vblank_dispatch.h"
#include "audio_sequence_update.h"
#include "gx_registers.h"
typedef struct { u64 state, multiplier, increment; } Rng64_0210ddfc;
typedef struct { u32 attr; u32 tile; } Sprite_0210e290;
extern s32 data_02155c3c;
extern void func_0210c5dc(void *);
extern void *func_0210c518(s32, s32);
extern void func_02006dc4(void *, s32);
extern void func_020037d4(void *, s32, s32);
extern s32 data_0216281c;
extern s16 data_0216274c[8][2];
extern void *data_02160c74[2];
extern void func_021138c0(void);
extern void func_0210d5dc(s32);
extern void func_0210d6a8(void *, s16);

typedef struct {
    s32 x;
    s32 y;
    s32 z;
} Vec3_0210dd1c;

extern const Vec3_0210dd1c data_02144bac;
extern Vec3_0210dd1c data_02155c30;
extern Vec3_0210dd1c data_02162670;
extern void func_020029a0(Vec3_0210dd1c *, Vec3_0210dd1c *, Vec3_0210dd1c *, s32, s32);
extern void func_02001834(u32 *);
extern void func_02002ae0(u32 *);
extern void func_02002a28(u32 *);
extern void func_02117994(void);

extern u8 data_02162730[12];
extern s32 data_02162834[3];
extern u8 data_0216280c[];
extern u8 data_021628e0[12];
extern u8 data_021628d4[12];
extern u8 data_021628a4[12];
extern u8 data_021628c8[12];
extern u8 data_021628bc[12];
extern u8 data_021628b0[12];
extern u8 data_02162898[12];
extern u8 data_0216288c[12];
extern void func_021167ac(void *, s32);
extern void func_0210e640(void);
extern void func_0210ddfc(void);
extern void func_021167f0(void *, void *);
extern void func_02116844(void *, void *);
extern void func_02116894(void *, void *, void *);
extern void linked_list_remove(void *, void *);
extern void func_02113d10(s32, s32, s32);
extern void func_02113b58(void *, s32);
extern void func_02113c18(void *);

extern u8 data_021628ec[];
extern u8 data_021626b0[];
extern u8 *data_02160204;
extern void func_02008250(u32);
extern void func_020081c0(void);
extern s32 func_02008128(void);
extern void func_0200813c(s32);
void func_0210d6d8(s32 arg0, s32 arg1, s32 arg2) {
    func_02113d10(arg0, arg1, arg2 >> data_02162834[0]);
}

void func_0210d6f4(void *arg0) {
    func_02113b58(arg0, 0);
    func_02113c18(arg0);
}

void func_0210d844(s16);
/* Service deferred audio requests, expire sound timers, and restart selected pending sequences. */
void func_0210d710(void) {
    s32 timerIndex;
    s16 elapsedFrames, sequenceId;
    func_021138c0();
    if (*(s32 *)(*(u8 **)data_02162730 + AUDIO_DEFERRED_SEQUENCE_ID) > AUDIO_SEQUENCE_NONE && *(s32 *)(data_02162730 + AUDIO_DEFERRED_SEQUENCE_BLOCKED) == 0)
        func_0210d5dc(*(s32 *)(*(u8 **)data_02162730 + AUDIO_DEFERRED_SEQUENCE_ID));
    elapsedFrames = data_0216281c;
    for (timerIndex = 0; timerIndex < AUDIO_SEQUENCE_TIMER_COUNT; timerIndex++) {
        if (data_0216274c[timerIndex][AUDIO_SEQUENCE_TIMER_ID] != AUDIO_SEQUENCE_NONE) {
            data_0216274c[timerIndex][AUDIO_SEQUENCE_TIMER_REMAINING] -= elapsedFrames;
            if (*(volatile s16 *)&data_0216274c[timerIndex][AUDIO_SEQUENCE_TIMER_REMAINING] <= 0) {
                data_0216274c[timerIndex][AUDIO_SEQUENCE_TIMER_REMAINING] = 0;
                data_0216274c[timerIndex][AUDIO_SEQUENCE_TIMER_ID] = AUDIO_SEQUENCE_NONE;
            }
        }
    }
    sequenceId = *(s16 *)(data_02162730 + AUDIO_PENDING_SEQUENCE_ID);
    if (sequenceId == AUDIO_SEQUENCE_NONE) return;
    if (*(s32 *)(data_02162730 + AUDIO_PENDING_SEQUENCE_HANDLED) != 0) return;
    if (sequenceId == 0x33 || sequenceId == 0x4f || sequenceId == 0x51 || sequenceId == 0x53 || sequenceId == 0x54 || sequenceId == 0x56 || sequenceId == 0x57 || sequenceId == 0x58 || sequenceId == 0x59 || sequenceId == 0x5a || sequenceId == 0x5d || sequenceId == 0x5f) {
        if (data_02160c74[0] == 0) return;
        func_0210d6f4(data_02160c74[0]);
        func_0210d6a8(data_02160c74[0], *(s16 *)(data_02162730 + AUDIO_PENDING_SEQUENCE_ID));
        func_0210d844(*(s16 *)(data_02162730 + AUDIO_PENDING_SEQUENCE_ID));
    }
}

void func_0210d828(void) {
    *(s16 *)(data_02162730 + 4) = -1;
    *(s32 *)(data_02162730 + 8) = 0;
}

void func_0210d844(s16 arg0) {
    *(s16 *)(data_02162730 + 4) = arg0;
    *(s32 *)(data_02162730 + 8) = 1;
}

void func_0210d85c(s32 arg0) {
    *(s32 *)(data_02162730 + 8) = arg0;
}

/* Initialize scheduler task lists, install VBlank handling, and select 60 Hz updates. */
void func_0210d86c(void) {
    func_021167ac(data_021628e0, FRAME_TASK_LINK_OFFSET);
    func_021167ac(data_021628d4, FRAME_TASK_LINK_OFFSET);
    func_021167ac(data_021628a4, FRAME_TASK_LINK_OFFSET);
    func_021167ac(data_021628c8, FRAME_TASK_LINK_OFFSET);
    func_021167ac(data_021628bc, FRAME_TASK_LINK_OFFSET);
    func_021167ac(data_021628b0, FRAME_TASK_LINK_OFFSET);
    func_021167ac(data_02162898, FRAME_TASK_LINK_OFFSET);
    func_021167ac(data_0216288c, FRAME_TASK_LINK_OFFSET);
    func_0210e640();
    *(s32 *)(data_0216280c + FRAME_TARGET_RATE) = FRAME_FULL_RATE_HZ;
    *(s32 *)(data_0216280c + FRAME_HALF_RATE) = 0;
    *(s32 *)(data_0216280c + FRAME_UPDATE_STEP) = 1;
    *(s32 *)(data_0216280c + FRAME_UPDATE_STEP_SECONDARY) = 1;
    *(void (**)(void))(data_0216280c + FRAME_MAIN_CALLBACK) = func_0210ddfc;
}

/* Insert a task in ascending absolute priority, preserving order among equal priorities. */
void func_0210d92c(u8 *list, u8 *task) {
    s32 priority = *(s32 *)(task + FRAME_TASK_PRIORITY);
    u8 *current = NULL;
    if (priority < 0) {
        priority = -priority;
    }
    while ((current = (current != NULL) ? *(u8 **)(current + *(u16 *)(list + FRAME_TASK_LIST_LINK_OFFSET) + FRAME_TASK_LINK_NEXT) : *(u8 **)list) != NULL) {
        s32 currentPriority = *(s32 *)(current + FRAME_TASK_PRIORITY);
        if (currentPriority < 0) {
            currentPriority = -currentPriority;
        }
        if (priority < currentPriority) {
            break;
        }
    }
    if (current == NULL) {
        func_021167f0(list, task);
    } else if (current == *(u8 **)list) {
        func_02116844(list, task);
    } else {
        func_02116894(list, current, task);
    }
}

/* Advance scheduler cursors past a removed task, then unlink it from its queue. */
void func_0210d9ac(void *taskList, u8 *task) {
    if (*(u8 **)(data_0216280c + FRAME_TASK_CURRENT) == task) {
        *(u8 **)(data_0216280c + FRAME_TASK_RESUME) = *(u8 **)(task + FRAME_TASK_NEXT);
    }
    if (*(u8 **)(data_0216280c + FRAME_TASK_RESUME) == task) {
        *(u8 **)(data_0216280c + FRAME_TASK_RESUME) = *(u8 **)(*(u8 **)(data_0216280c + FRAME_TASK_RESUME) + FRAME_TASK_NEXT);
    }
    linked_list_remove(taskList, task);
}

/* Insert an update task into the selected frame queue in absolute-priority order. */
void func_0210d9e4(u8 *task) {
    u8 *taskQueue = (*(s32 *)(data_0216280c + FRAME_TASK_QUEUE_SELECTOR) == 0) ? data_021628e0 : data_021628b0;
    func_0210d92c(taskQueue, task);
}

/* Remove a task from the selected frame queue and advance any active cursors. */
void func_0210da14(u8 *task) {
    u8 *taskQueue = (*(s32 *)(data_0216280c + FRAME_TASK_QUEUE_SELECTOR) == 0) ? data_021628e0 : data_021628b0;
    func_0210d9ac(taskQueue, task);
}

/* Find a task in the selected scheduler queue and unlink it if present. */
void func_0210da44(u8 *task) {
    u8 *queuedTask = *(s32 *)(data_0216280c + FRAME_TASK_QUEUE_SELECTOR) == 0
        ? *(u8 **)(data_0216280c + FRAME_TASK_PRIMARY_HEAD)
        : *(u8 **)(data_0216280c + FRAME_TASK_SECONDARY_HEAD);
    while (queuedTask != NULL) {
        if (queuedTask == task) {
            func_0210d9ac(*(s32 *)(data_0216280c + FRAME_TASK_QUEUE_SELECTOR) == 0 ? data_021628e0 : data_021628b0, task);
        }
        queuedTask = *(u8 **)(queuedTask + FRAME_TASK_NEXT);
    }
}

void func_0210dab0(void *arg0) {
    func_0210d92c(data_021628b0, arg0);
}

void func_0210dac8(s32 arg0) {
    func_0210d9ac(data_021628b0, arg0);
}

/* Insert a task into the selected queue in ascending absolute-priority order. */
void func_0210dae0(u8 *task) {
    u8 *taskQueue = (*(s32 *)(data_0216280c + FRAME_TASK_QUEUE_SELECTOR) == 0) ? data_021628d4 : data_02162898;
    func_0210d92c(taskQueue, task);
}

/* Remove a task from the selected priority queue and advance scheduler cursors. */
void func_0210db10(u8 *task) {
    u8 *taskQueue = (*(s32 *)(data_0216280c + FRAME_TASK_QUEUE_SELECTOR) == 0) ? data_021628d4 : data_02162898;
    func_0210d9ac(taskQueue, task);
}

void func_0210db40(s32 arg0) {
    func_0210d92c(data_02162898, arg0);
}

void func_0210db58(s32 arg0) {
    func_0210d9ac(data_02162898, arg0);
}

/* Insert a task into the selected late-frame queue in absolute-priority order. */
void func_0210db70(u8 *task) {
    u8 *taskQueue = (*(s32 *)(data_0216280c + FRAME_TASK_QUEUE_SELECTOR) == 0) ? data_021628a4 : data_0216288c;
    func_0210d92c(taskQueue, task);
}

/* Remove a task from the selected late-frame queue and advance scheduler cursors. */
void func_0210dba0(u8 *task) {
    u8 *taskQueue = (*(s32 *)(data_0216280c + FRAME_TASK_QUEUE_SELECTOR) == 0) ? data_021628a4 : data_0216288c;
    func_0210d9ac(taskQueue, task);
}

void func_0210dbd0(s32 arg0) {
    func_0210d92c(data_0216288c, arg0);
}

void func_0210dbe8(s32 arg0) {
    func_0210d9ac(data_0216288c, arg0);
}

extern s32 func_02008128(void);
extern void func_0200813c(s32);
extern void linked_list_remove(void *, void *);
/* Insert a frame task in priority order with interrupts disabled. */
void func_0210dc00(void *task) {
    s32 interruptState = func_02008128();
    func_0210d92c(data_021628c8, task);
    func_0200813c(interruptState);
}

/* Remove a frame task from the queue with interrupts disabled. */
void func_0210dc2c(void *task) {
    s32 interruptState = func_02008128();
    linked_list_remove(data_021628c8, task);
    func_0200813c(interruptState);
}

void func_0210dc58(s32 arg0) {
    func_0210d92c(data_021628bc, arg0);
}

void func_0210dc70(s32 arg0) {
    linked_list_remove(data_021628bc, arg0);
}

/* Run the main frame callback once, then honor the soft-reset chord when allowed. */
void func_0210dc88(void) {
    u16 heldKeys;
    if (*(s32 *)(data_0216280c + FRAME_UPDATE_IN_PROGRESS) != 0) {
        return;
    }
    *(s32 *)(data_0216280c + FRAME_UPDATE_IN_PROGRESS) = 1;
    ((void (*)(void))(*(void **)(data_0216280c + FRAME_MAIN_CALLBACK)))();
    heldKeys = *(u16 *)data_021626b0;
    *(s32 *)(data_0216280c + FRAME_UPDATE_IN_PROGRESS) = 0;
    if ((heldKeys & FRAME_RESET_START) == 0 || (heldKeys & FRAME_RESET_SELECT) == 0 || (heldKeys & FRAME_RESET_L) == 0) {
        return;
    }
    if ((heldKeys & FRAME_RESET_R) != 0) {
        u32 mode = data_02160204[0xd7];
        if (mode == 0xc || mode == 0xd || mode == 0x1d || mode == 0x27) {
            return;
        }
        func_02008250(*(u32 *)FRAME_RESET_PARAMETER + 1);
    }
}

void func_0210dd1c(void) {
    /* Prepare frame matrices, alpha rendering and white vertex/material colors. */
    Vec3_0210dd1c cameraPosition = data_02144bac;
    u32 identityMatrix[16];

    func_020029a0(&cameraPosition, &data_02155c30, &data_02162670, 1, 0);
    func_02117994();
    *(volatile u32 *)GX_FRAME_MATRIX_MODE = GX_FRAME_TEXTURE_MATRIX;
    func_02001834(identityMatrix);
    func_02002ae0(identityMatrix);
    func_02002a28(identityMatrix);
    *(volatile u32 *)GX_FRAME_MATRIX_MODE = GX_FRAME_POSITION_MATRIX;
    *(volatile u32 *)GX_FRAME_MATRIX_IDENTITY = 0;
    *(volatile u32 *)GX_FRAME_VERTEX_COLOR = GX_FRAME_WHITE;
    *(volatile u16 *)GX_FRAME_DISP3DCNT = (*(volatile u16 *)GX_FRAME_DISP3DCNT & ~0x3000) | 4;
    *(volatile u16 *)GX_FRAME_ALPHA_TEST = 1;
    *(volatile u16 *)GX_FRAME_DISP3DCNT = (*(volatile u16 *)GX_FRAME_DISP3DCNT & ~0x3000) | 8;
    *(volatile u16 *)GX_FRAME_DISP3DCNT &= 0xffffcffd;
    *(volatile u32 *)GX_FRAME_DIFFUSE_AMBIENT = GX_FRAME_WHITE_MATERIAL;
    *(volatile u32 *)GX_FRAME_SPECULAR_EMISSION = GX_FRAME_WHITE_MATERIAL;
    *(volatile u32 *)GX_FRAME_TEXCOORD = 0;
}

extern void func_02002d30(void);
extern void func_02002e58(void);
extern void func_02125448(void);
extern void func_02108ffc(void);
extern void func_02002858(void *, void *);
extern void func_02107820(void);
extern void func_02107840(void);
extern void func_0210763c(void);
extern void func_02107774(void);
extern void func_02109040(void);
extern void func_0210d710(void);
extern void func_0210c6e0(void);
extern void func_0210e740(void);
extern void func_0210c898(void);
extern void func_0210e6f0(void);
extern void func_0210c470(void);
extern void func_0210dd1c(void);
extern u8 data_02155c84[];
extern u32 data_02162b80;
extern u32 data_021624f8;
extern u32 data_021626f8;
extern u32 gLcgState;
extern u32 data_02162658;
extern void *data_0216267c;
#pragma push
#pragma opt_propagation off
#pragma opt_schedule off
void func_0210ddfc(void) {
    u8 *cfg = data_02155c84;
    u8 *base = data_0216280c;
    u8 *null = 0;
    u8 *node, *list2, *list3, *list1, *p;
    s32 v;

    if (*(u8 *)base != 0 && *(s32 *)(base + 0x54) == 0 && *(void **)(base + 0x2c) != NULL) {
        if (((s32 (*)(void))*(void **)(base + 0x2c))() == 0) {
            func_020081c0();
            if (*(void **)(base + 0xc) != NULL)
                ((void (*)(void))*(void **)(base + 0xc))();
            return;
        }
    }

    if (*(s32 *)(base + 0x54) == 0) {
        list1 = data_021628e0; list2 = data_021628d4; list3 = data_021628a4;
    } else {
        list1 = data_021628b0; list2 = data_02162898; list3 = data_0216288c;
    }

    if (*(s32 *)(cfg + 4) != 0) {
        node = *(u8 **)list1;
        while (node != NULL) {
            *(u32 *)(base + 0x74) = *(u32 *)(node + 8);
            *(u8 **)(base + 0x7c) = node;
            if (*(s32 *)(node + 4) >= 0)
                ((void (*)(void))*(void **)node)();
            if (*(u8 **)(base + 0x30) == NULL)
                node = *(u8 **)(node + 0x10);
            else
                node = *(u8 **)(base + 0x30);
            *(u8 **)(base + 0x7c) = null;
            *(u8 **)(base + 0x30) = null;
        }
    }

    func_02002d30();
    func_02002e58();

    if (*(s32 *)(cfg + 8) != 0) {
        node = *(u8 **)list2;
        while (node != NULL) {
            *(u32 *)(base + 0x74) = *(u32 *)(node + 8);
            *(u8 **)(base + 0x7c) = node;
            if (*(s32 *)(node + 4) >= 0)
                ((void (*)(void))*(void **)node)();
            if (*(u8 **)(base + 0x30) == NULL)
                node = *(u8 **)(node + 0x10);
            else
                node = *(u8 **)(base + 0x30);
            *(u8 **)(base + 0x7c) = null;
            *(u8 **)(base + 0x30) = null;
        }
    }

    if (*(s32 *)cfg != 0) {
        func_0210dd1c();
        node = *(u8 **)list3;
        while (node != NULL) {
            *(u32 *)(base + 0x74) = *(u32 *)(node + 8);
            *(u8 **)(base + 0x7c) = node;
            if (*(s32 *)(node + 4) >= 0)
                ((void (*)(void))*(void **)node)();
            if (*(u8 **)(base + 0x30) == NULL)
                node = *(u8 **)(node + 0x10);
            else
                node = *(u8 **)(base + 0x30);
            *(u8 **)(base + 0x7c) = null;
            *(u8 **)(base + 0x30) = null;
        }
    }

    if (*(s32 *)(base + 0x58) == 0) {
        *(volatile u32 *)0x04000540 = *(u32 *)(cfg + 0xc);
        if (*(s32 *)(base + 0x5c) != 0) {
            func_020081c0();
            func_02125448();
            func_02108ffc();
            p = *(u8 **)(base + 0xb0);
            while (p != NULL) {
                *(u32 *)(base + 0x74) = *(u32 *)(p + 8);
                *(u8 **)(base + 0x7c) = p;
                if (*(s32 *)(p + 4) >= 0)
                    ((void (*)(void))*(void **)p)();
                if (*(u8 **)(base + 0x30) == NULL)
                    p = *(u8 **)(p + 0x10);
                else
                    p = *(u8 **)(base + 0x30);
                *(u8 **)(base + 0x7c) = null;
                *(u8 **)(base + 0x30) = null;
            }
        }
        func_020081c0();
        func_02125448();
        func_02108ffc();
        *(u8 **)(base + 0x60) = null;
    } else {
        v = func_02008128();
        if (*(u32 *)(base + 0x40) != *(u32 *)(base + 0x3c)) {
            if (*(s32 *)(base + 0x54) == 0) {
                if (*(u32 *)(base + 0x40) != 0) {
                    *(volatile u16 *)0x04000060 = (*(volatile u16 *)0x04000060 & ~0x3000) | 0x20;
                } else {
                    *(volatile u16 *)0x04000060 &= 0xcfdf;
                }
            } else {
                if (*(u32 *)(base + 0x3c) != 0) {
                    *(volatile u16 *)0x04000060 = (*(volatile u16 *)0x04000060 & ~0x3000) | 0x20;
                } else {
                    *(volatile u16 *)0x04000060 &= 0xcfdf;
                }
            }
        }
        {
          volatile unsigned long *disp3dcnt = (volatile u32 *)0x04000540;
          *disp3dcnt = *(u32 *)(cfg + 0xc);
          *(s32 *)(base + 0x50) = 1;
        }
        func_0200813c(v);
        func_020081c0();
        func_02125448();
        func_02108ffc();
    }

    if (*(u8 *)base != 0 && *(void **)(base + 0xc) != NULL)
        ((void (*)(void))*(void **)(base + 0xc))();

    if (*(s32 *)(base + 0x58) == 0 || *(s32 *)(base + 0x54) != 0) {
        func_02002858((void *)0x0400006c, *(void **)(base + 8));
        func_02002858((void *)0x0400106c, *(void **)(base + 0x78));
    } else {
        func_02002858((void *)0x0400006c, *(void **)(base + 0x78));
        func_02002858((void *)0x0400106c, *(void **)(base + 8));
    }
    if (*(s32 *)(base + 0x58) != 0 && *(void **)(base + 0x38) != NULL)
        func_02107820();
    if (*(s32 *)(base + 0x58) == 0) {
        if (*(void **)(base + 0x38) != NULL) func_02107820();
        if (*(void **)(base + 0x34) != NULL) func_02107840();
    }
    func_0210763c();
    func_02107774();
    if (data_02162b80 != 0 && (*(s32 *)(base + 0x58) == 0 || *(s32 *)(base + 0x54) != 0))
        func_02125448();
    if (data_021624f8 != 0) func_02109040();
    if (*(u32 *)data_02162730 != 0) func_0210d710();
    if (*(s32 *)(base + 0x54) != 0) return;

    if (data_021626f8 == 0) {
        func_0210c6e0();
        func_0210e740();
    } else {
        func_0210c898();
        func_0210e6f0();
    }

    (*(s32 *)(base + 0x68))++;
    ((u32 *)&gLcgState)[0] = ((u32 *)&gLcgState)[1] * ((u32 *)&gLcgState)[0] + ((u32 *)&gLcgState)[2];
    {
        const u64 *q = (u64 *)&data_02162658;
        void *cb = data_0216267c;
        *(u64 *)q = q[1] * q[0] + q[2];
        if (cb != NULL && *(void **)((u8 *)cb + 0x24) != NULL)
            func_0210c470();
    }
}
#pragma pop
/* Enable display swapping and build the sub-screen capture sprite grid, or release it. */
void func_0210e290(s32 enabled) {
    s32 spriteIndex, x, y, clearIndex;
    CaptureOamEntry *sprites;
    *(volatile s32 *)(data_0216280c + FRAME_SWAP_PHASE) = 0;
    *(volatile s32 *)(data_0216280c + FRAME_SWAP_REQUESTED) = 0;
    if (*(void **)(data_0216280c + FRAME_CAPTURE_OAM_BUFFER)) {
        func_0210c5dc(*(void **)(data_0216280c + FRAME_CAPTURE_OAM_BUFFER));
        *(void **)(data_0216280c + FRAME_CAPTURE_OAM_BUFFER) = 0;
    }
    if (!enabled) {
        *(volatile s32 *)(data_0216280c + FRAME_SWAP_ENABLED) = 0;
        *(volatile s32 *)(data_0216280c + 0x40) = 0;
        *(volatile s32 *)(data_0216280c + 0x3c) = 0;
        return;
    }
    *(volatile s32 *)(data_0216280c + FRAME_SWAP_ENABLED) = 1;
    *(volatile s32 *)(data_0216280c + 0x24) = 30;
    *(volatile s32 *)(data_0216280c + 0x28) = 1;
    *(volatile s32 *)(data_0216280c + 0x10) = 2;
    *(volatile s32 *)(data_0216280c + 0x14) = 2;
    spriteIndex = 0;
    sprites = func_0210c518(CAPTURE_OAM_BYTES, *(volatile s32 *)&data_02155c3c);
    *(void **)(data_0216280c + FRAME_CAPTURE_OAM_BUFFER) = sprites;
    *(volatile u32 *)FRAME_REG_SUB_DISPLAY = (*(volatile u32 *)FRAME_REG_SUB_DISPLAY & ~0x60) | 0x20;
    for (clearIndex = 0; clearIndex < CAPTURE_OAM_ENTRIES; clearIndex++) {
        sprites[clearIndex].attr = 0;
        sprites[clearIndex].tile = 0;
    }
    for (y = 0; y < CAPTURE_SCREEN_HEIGHT; y += CAPTURE_SPRITE_SIZE) {
        for (x = 0; x < CAPTURE_SCREEN_WIDTH; x += CAPTURE_SPRITE_SIZE) {
            *(volatile u32 *)&sprites[spriteIndex].attr = CAPTURE_SPRITE_ATTR | (y & 255) | ((x & 511) << 16);
            *(volatile u16 *)&sprites[spriteIndex].tile = CAPTURE_SPRITE_PALETTE | (x / 8 + (y / 8) * 32);
            spriteIndex++;
        }
    }
    func_02006dc4(sprites, CAPTURE_OAM_BYTES);
    func_020037d4(*(void **)(data_0216280c + FRAME_CAPTURE_OAM_BUFFER), 0, CAPTURE_OAM_BYTES);
}

/* Wait for VBlank unless the main screen is fully brightened or darkened. */
void func_0210e3dc(void) {
    s32 mainBrightness = *(s32 *)(data_0216280c + FRAME_MAIN_BRIGHTNESS);
    if (mainBrightness <= -0x10 || mainBrightness >= 0x10) {
        return;
    }
    func_020081c0();
}

extern void func_020081a4(s32);
extern void func_02005468(void);
extern void func_02005454(void);
extern void func_0200518c(s32);
extern void func_02005168(s32);
extern void func_02005228(s32);
extern void func_0200283c(s32);
extern void func_021091b0(void);
extern u8 data_027e0000[];
/* Swap capture displays when requested, dispatch VBlank callbacks, and advance frame counters. */
void func_0210e404(void) {
register u8 *callbackNode=0; u8 *dispatcher; dispatcher=data_0216280c;
if(*(volatile u32 *)(dispatcher+FRAME_SWAP_ENABLED)) {
if((s32)*(volatile u16 *)FRAME_REG_VCOUNT<=193) func_020081a4(392);
if(!(*(volatile u32 *)FRAME_REG_GX_STATUS&0x8000000) && *(volatile u32 *)(dispatcher+FRAME_SWAP_REQUESTED)) {
if(!*(volatile u32 *)(dispatcher+FRAME_SWAP_PHASE)) {
*(volatile u16 *)FRAME_REG_POWER|=0x8000;
func_02005468(); func_0200518c(4); func_02005168(8);
*(volatile u32 *)FRAME_REG_CAPTURE=0x80330010;
if(*(void (**)(void))(dispatcher+FRAME_SWAP_CALLBACK_B)) (*(void (**)(void))(dispatcher+FRAME_SWAP_CALLBACK_B))();
func_0200283c(5);
*(volatile u32 *)FRAME_REG_SUB_DISPLAY=(*(volatile u32 *)FRAME_REG_SUB_DISPLAY&~0x1f00)|0x400;
*(volatile u16 *)FRAME_REG_SUB_BG2=(*(volatile u16 *)FRAME_REG_SUB_BG2&0x43)|0x4084;
*(volatile u16 *)FRAME_REG_SUB_BG2&=~3;
*(volatile u16 *)FRAME_REG_SUB_BG2&=0xffbf;
} else {
*(volatile u16 *)FRAME_REG_POWER&=~0x8000;
func_02005454();func_02005228(8);func_02005168(4);
*(volatile u32 *)FRAME_REG_CAPTURE=0x80320010;
if(*(void (**)(void))(dispatcher+FRAME_SWAP_CALLBACK_A)) (*(void (**)(void))(dispatcher+FRAME_SWAP_CALLBACK_A))();
func_0200283c(5);
*(volatile u32 *)FRAME_REG_SUB_DISPLAY=(*(volatile u32 *)FRAME_REG_SUB_DISPLAY&~0x1f00)|0x1000;
}
*(volatile u32 *)(dispatcher+FRAME_SWAP_REQUESTED)=0;
*(volatile u32 *)(dispatcher+FRAME_SWAP_PHASE)=!*(volatile u32 *)(dispatcher+FRAME_SWAP_PHASE);
}
}
goto next;
loop: {
*(volatile u32 *)(dispatcher+FRAME_CURRENT_CALLBACK_TAG)=*(u32 *)(callbackNode+8);
(*(void (**)(void))callbackNode)();
}
next: if(!callbackNode) callbackNode=*(u8 **)(dispatcher+FRAME_CALLBACK_HEAD); else callbackNode=*(u8 **)(callbackNode+*(u16 *)(dispatcher+FRAME_CALLBACK_LINK_OFFSET)+4); if(callbackNode) goto loop;
(*(volatile u32 *)(dispatcher+FRAME_COUNT_TOTAL))++;
(*(volatile u32 *)(dispatcher+FRAME_COUNT_VBLANK))++;
{ s32 frameCount=*(volatile s32 *)(dispatcher+FRAME_COUNT_LIMITED); if(frameCount!=-1) *(volatile s32 *)(dispatcher+FRAME_COUNT_LIMITED)=frameCount+1; }
if(*(volatile u32 *)(dispatcher+FRAME_DEBUG_HOOK_ENABLED)==1) func_021091b0();
*(volatile u32 *)((u32)data_027e0000+0x3ff8)|=1;
}

/* Read the limited frame counter with IRQs disabled to protect the snapshot. */
s32 func_0210e600(void) {
    s32 previousIrqMask = func_02008128();
    s32 frameCount = *(s32 *)(data_0216280c + FRAME_COUNT_LIMITED);
    func_0200813c(previousIrqMask);
    return frameCount;
}

extern void func_0210e404(void);
extern void func_020057e8(s32, void (*)(void));
extern void func_020059b4(s32);
extern void func_02002708(s32, u16);
/* Set the limited frame counter while IRQs are disabled. */
void func_0210e620(s32 frameCount) {
    s32 savedInterruptMask = func_02008128();
    *(s32 *)(data_0216280c + FRAME_COUNT_LIMITED) = frameCount;
    func_0200813c(savedInterruptMask);
}

void func_0210e640(void) {
    /* Install the frame VBlank handler and enable VBlank and master interrupts. */
    u16 previousInterruptMasterEnable;
    func_020057e8(FRAME_IRQ_VBLANK, func_0210e404);
    func_020059b4(FRAME_IRQ_VBLANK);
    previousInterruptMasterEnable = *(volatile u16 *)FRAME_REG_IME;
    *(volatile u16 *)FRAME_REG_IME = FRAME_INTERRUPTS_ENABLED;
    func_02002708(FRAME_INTERRUPTS_ENABLED, previousInterruptMasterEnable);
}

void func_0210e67c(void) {
    func_021167ac(data_021628ec, 8);
}

