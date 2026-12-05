#ifndef VBLANK_DISPATCH_H
#define VBLANK_DISPATCH_H

/* Frame dispatcher state offsets; callbacks use an intrusive list. */
enum FrameDispatcherOffset {
    FRAME_COUNT_LIMITED = 4,
    FRAME_MAIN_BRIGHTNESS = 8,
    FRAME_COUNT_TOTAL = 0x18,
    FRAME_CAPTURE_OAM_BUFFER = 0x20,
    FRAME_SWAP_CALLBACK_A = 0x48,
    FRAME_SWAP_CALLBACK_B = 0x4c,
    FRAME_SWAP_REQUESTED = 0x50,
    FRAME_SWAP_PHASE = 0x54,
    FRAME_SWAP_ENABLED = 0x58,
    FRAME_COUNT_VBLANK = 0x60,
    FRAME_DEBUG_HOOK_ENABLED = 0x64,
    FRAME_UPDATE_IN_PROGRESS = 0x6c,
    FRAME_CURRENT_CALLBACK_TAG = 0x70,
    FRAME_CALLBACK_HEAD = 0xbc,
    FRAME_CALLBACK_LINK_OFFSET = 0xc6
};
/* Nintendo DS held-button bits used by the soft-reset chord. */
enum FrameResetConstants {
    FRAME_RESET_START = 8, FRAME_RESET_SELECT = 4,
    FRAME_RESET_L = 0x200, FRAME_RESET_R = 0x100,
    FRAME_RESET_PARAMETER = 0x02fffc20
};
/* VBlank uses IRQ bit zero and the interrupt master-enable register. */
enum FrameInterruptConstants {
    FRAME_IRQ_VBLANK = 1,
    FRAME_REG_IME = 0x04000208,
    FRAME_INTERRUPTS_ENABLED = 1
};

enum FrameDisplayRegisters {
    FRAME_REG_VCOUNT = 0x04000006,
    FRAME_REG_CAPTURE = 0x04000064,
    FRAME_REG_POWER = 0x04000304,
    FRAME_REG_GX_STATUS = 0x04000600,
    FRAME_REG_SUB_DISPLAY = 0x04001000,
    FRAME_REG_SUB_BG2 = 0x0400100c
};

/* One hardware OAM entry; attr contains attr0/attr1, tile contains attr2/padding. */
typedef struct CaptureOamEntry {
    u32 attr;
    u32 tile;
} CaptureOamEntry;

enum CaptureSpriteLayout {
    CAPTURE_OAM_BYTES = 0x400,
    CAPTURE_OAM_ENTRIES = 128,
    CAPTURE_SPRITE_SIZE = 64,
    CAPTURE_SCREEN_WIDTH = 256,
    CAPTURE_SCREEN_HEIGHT = 192,
    CAPTURE_SPRITE_ATTR = 0xc0000c00,
    CAPTURE_SPRITE_PALETTE = 0xf000
};

/* Scheduler initialization: list links follow the callback/priority/context words. */
enum BattleFrameTasks {
    BATTLE_FRAME_TASK_BYTES = 0x14,
    BATTLE_FRAME_TASKS_BYTES = 0x3c,
    BATTLE_ENTITY_UPDATE_PRIORITY = 0x3ed,
    BATTLE_PART_SYNC_PRIORITY = 0x3fc,
    BATTLE_POSITION_UPDATE_PRIORITY = 0x3e8
};

enum FrameSchedulerInit {
    FRAME_TASK_LINK_OFFSET = 0xc,
    FRAME_UPDATE_STEP = 0x10,
    FRAME_UPDATE_STEP_SECONDARY = 0x14,
    FRAME_MAIN_CALLBACK = 0x1c,
    FRAME_TARGET_RATE = 0x24,
    FRAME_HALF_RATE = 0x28,
    FRAME_FULL_RATE_HZ = 60
};
/* Task priority sorting traverses the list's configurable embedded links. */
enum FrameTaskSortLayout {
    FRAME_TASK_PRIORITY = 4,
    FRAME_TASK_BYTES = 0x14,
    FRAME_TASK_LIST_LINK_OFFSET = 0xa,
    FRAME_TASK_LINK_NEXT = 4
};
/* Two task queues are selected by the scheduler's current queue selector. */
enum FrameTaskQueueLayout {
    FRAME_TASK_CURRENT = 0x7c, FRAME_TASK_RESUME = 0x30,
    FRAME_TASK_QUEUE_SELECTOR = 0x44,
    FRAME_TASK_PRIMARY_HEAD = 0xd4, FRAME_TASK_SECONDARY_HEAD = 0xa4,
    FRAME_TASK_NEXT = 0x10
};
/* Character drawing registration stores the callback and priority before its queue node. */
enum CharacterDrawTaskWord {
    CHARACTER_DRAW_TASK_CALLBACK = 0,
    CHARACTER_DRAW_TASK_PRIORITY = 1,
    CHARACTER_DRAW_TASK_QUEUE_NODE = 2
};
#endif
