/* Basic types for this decompilation (CodeWarrior for DS conventions). Agents add structs and prototypes here or
 * in new headers next to it. */
#ifndef COMMON_H
#define COMMON_H

/* Frames remaining before a widget's pressed flags may be cleared. */
enum { UI_WIDGET_RELEASE_COUNTDOWN = 0x46 };
/* Word one of the sound resource masks tracks reserved hardware alarms. */
enum { SOUND_RESOURCE_ALARM_MASK_WORD = 1 };
/* Shared cartridge-bus lock; release masks IRQ and FIQ while returning the bus to ARM7. */
enum { OS_CARTRIDGE_LOCK_ADDRESS = 0x02ffffe8, OS_LOCK_MASK_IRQ_AND_FIQ = 1 };
/* Kept set during the widget's press/release delay. */
enum { UI_WIDGET_FLAG_PRESSED = 2 };

/* ADXCS singleton words: published version string and default sound server. */
/* Slot two forwards the AHX decoder's word-0x10 setting. */
enum { AHX_DECODER_SETTING_CALLBACK = 2 };

enum AdxcsSingletonWord {
    ADXCS_VERSION_STRING_WORD = 0, ADXCS_DEFAULT_SERVER_WORD = 1
};

/* Nonzero enables the graphics task's queued cell-transfer updates. */
enum { GRAPHICS_RESOURCE_CELL_TRANSFER_ENABLED = 0x18 };

/* Entry zero of each 2D background palette supplies the backdrop color. */
enum BackdropPalette {
    BACKDROP_ENGINE_MAIN = 0, BACKDROP_ENGINE_SUB = 1,
    BACKDROP_PALETTE_MAIN = 0x05000000, BACKDROP_PALETTE_SUB = 0x05000400
};

/* ARM946 protection-region size encoding starts at 4 KiB; bit zero enables it. */
enum OsProtectionRegionEncoding {
    OS_PROTECTION_REGION_4KB = 0x16,
    OS_PROTECTION_REGION_BASE_MASK = -0x1000,
    OS_PROTECTION_REGION_ENABLE = 1
};

/* Sign bit in the high word of an IEEE 754 double on little-endian ARM. */
#define DBL_HIGH_WORD_SIGN_MASK 0x80000000

/* Shared scratch string overwritten by each formatting call. */
enum { SHARED_FORMAT_BUFFER_BYTES = 256 };

/* Menu stepping can ignore a boundary, clamp to it, or jump to the opposite end. */
enum MenuStepBoundaryMode {
    MENU_STEP_UNBOUNDED = 0,
    MENU_STEP_CLAMP = 1,
    MENU_STEP_WRAP = 2
};

/* Default perspective values in signed 20.12 fixed point. */
enum CameraProjectionDefaults {
    CAMERA_DEFAULT_SIN_HALF_FOV = 0x165,
    CAMERA_DEFAULT_COS_HALF_FOV = 0xff0,
    CAMERA_DEFAULT_ASPECT_RATIO = 0x1555,
    CAMERA_DEFAULT_NEAR_PLANE = 0x64000,
    CAMERA_DEFAULT_FAR_PLANE = 0x800000
};

/* Fixed-point perspective parameters at the start of a camera view. */
enum CameraProjectionLayout {
    CAMERA_PROJECTION_SIN_HALF_FOV = 0, CAMERA_PROJECTION_COS_HALF_FOV = 4,
    CAMERA_PROJECTION_ASPECT_RATIO = 8, CAMERA_PROJECTION_NEAR_PLANE = 0xc,
    CAMERA_PROJECTION_FAR_PLANE = 0x10
};

/* CRISS player manager callback receiving a formatted diagnostic string. */
enum { CRISS_ERROR_CALLBACK = 0x1fc };

/* Deferred transfer ring: storage pointer, capacity, indices, count and pending bytes. */
enum TransferQueueLayout {
    TRANSFER_QUEUE_STORAGE = 0, TRANSFER_QUEUE_CAPACITY = 4,
    TRANSFER_QUEUE_READ_INDEX = 8, TRANSFER_QUEUE_WRITE_INDEX = 0xa,
    TRANSFER_QUEUE_COUNT = 0xc, TRANSFER_QUEUE_PENDING_BYTES = 0x10
};

/* XOR folds Shift-JIS lead-byte ranges 0x81-0x9f and 0xe0-0xfc into one interval. */
enum ShiftJisLeadByteTest {
    SJIS_LEAD_RANGE_XOR = 0x20,
    SJIS_FOLDED_LEAD_FIRST = 0xa1,
    SJIS_FOLDED_LEAD_COUNT = 0x3c
};

/* Intrusive link shared by battle skill/item effect records. */
enum { BATTLE_EFFECT_RECORD_NEXT = 0x1c };

/* Temporary buffer used when joining two SVM diagnostic message fragments. */
enum { SVM_JOINED_DIAGNOSTIC_BYTES = 0x40 };

/* Status parameters in a battle effect definition, before conversion to a live entry. */
enum BattleStatusEffectLayout {
    BATTLE_STATUS_EFFECT_KIND = 2,
    BATTLE_STATUS_EFFECT_ARG0 = 6, BATTLE_STATUS_EFFECT_ARG1 = 8,
    BATTLE_STATUS_EFFECT_ARG2 = 0xa, BATTLE_STATUS_EFFECT_DURATION = 0x10
};

/* Save-menu sprite lists share a 16-bit identifier and intrusive next pointer. */
enum SaveSpriteLookupLayout {
    SAVE_SPRITE_LIST_MODE_0 = 1, SAVE_SPRITE_LIST_MODE_1 = 2,
    SAVE_SPRITE_NODE_ID = 0, SAVE_SPRITE_NODE_NEXT = 0x30
};

/* Pending transfer spans merge only when source and destination are contiguous. */
enum TransferBatchWord {
    TRANSFER_BATCH_OPERATION = 0, TRANSFER_BATCH_DESTINATION = 1,
    TRANSFER_BATCH_SOURCE = 2, TRANSFER_BATCH_BYTES = 3
};

/* Halfword stream scanning uses 0x80 as its marker and INT_MAX for no match. */
enum HalfwordStreamScanConstants {
    HALFWORD_STREAM_MARKER = 0x80,
    HALFWORD_STREAM_NOT_FOUND = 0x7fffffff
};

/* Save header validation reads four words and requires the 'cm' signature. */
enum { SAVE_HEADER_MAGIC = 0x6d63, SAVE_HEADER_BYTES = 0x10 };

/* ARM code cipher wrappers use a fixed 128-bit key. */
enum { ARM_CODE_CIPHER_KEY_BYTES = 16 };

/* Save payload checksums rotate byte-dependent sums and never return zero. */
#define SAVE_CHECKSUM_SEED 0x23456789U
#define SAVE_CHECKSUM_NONZERO_FALLBACK 0xaaaaaaaaU

/* A zero byte-sum key uses this nonzero XOR mask. */
enum { BUFFER_XOR_FALLBACK_MASK = 0xaa };

/* Queued battle actions own motion work; their manager tracks live entries. */
enum BattleQueuedActionLayout {
    BATTLE_QUEUED_ACTION_MOTION_WORK = 0x0c,
    BATTLE_QUEUED_ACTION_COUNT = 0x16,
    BATTLE_QUEUED_ACTION_LIST = 0x18
};

/* Menu entry types select the field-opening transition variant. */
enum MenuEntryOpeningVariant {
    MENU_ENTRY_OPENING_DEFAULT = 0,
    MENU_ENTRY_OPENING_VARIANT_1 = 1,
    MENU_ENTRY_OPENING_VARIANT_2 = 2
};

/* Unassigned battle group actions sort by descending score then ascending tie rank. */
enum BattleGroupActionSelectionLayout {
    BATTLE_GROUP_ACTION_ASSIGNMENT = 1, BATTLE_GROUP_ACTION_UNASSIGNED = 0xff,
    BATTLE_GROUP_ACTION_SCORE = 0x10, BATTLE_GROUP_ACTION_TIE_RANK = 0x14,
    BATTLE_GROUP_ACTION_NEXT = 0x24
};
/* Battle actors keep their pending motion-command queue at offset 0x120. */
typedef struct BattleMotionQueueOwner {
    unsigned char unk_00[0x120];
    void *motionCommands;
} BattleMotionQueueOwner;
/* Motion-list headers track the remaining commands separately from intrusive-list count. */
enum BattleMotionListLayout {
    BATTLE_MOTION_LIST_REMAINING = 0x0e
};
enum BattleMotionEffectCommand {
    BATTLE_MOTION_SPAWN_OBJECT = 6, BATTLE_MOTION_SPAWN_EFFECT = 7,
    BATTLE_MOTION_COMMAND_08 = 8, BATTLE_MOTION_SPAWN_OBJECT_EXTENDED = 0x18
};

/* Event task script paths select either a battle event part or a time-move script. */
enum EventScriptPathConstant {
    EVENT_SCRIPT_PATH_BYTES = 0x20, EVENT_SCRIPT_PATH_BATTLE = 0,
    EVENT_SCRIPT_PATH_TIME_MOVE = 1
};

/* Object-grid cell visibility bits and marker chain link. */
enum ObjectGridMarkerLayout {
    OBJECT_GRID_CELL_ACTIVE_MASK = 3, OBJECT_GRID_CELL_HIDE_MARKERS = 4,
    OBJECT_GRID_MARKER_NEXT = 0x10
};

/* Word layout of a 24-byte texture VRAM allocation region. */
enum TextureVramRegionLayout {
    TEXTURE_VRAM_LOW_EDGE = 0, TEXTURE_VRAM_HIGH_EDGE = 1,
    TEXTURE_VRAM_REGION_ENABLED = 2, TEXTURE_VRAM_REGION_HALF_SIZE = 3,
    TEXTURE_VRAM_REGION_COUNT = 5,
    TEXTURE_VRAM_PRIORITY_FIRST = 2, TEXTURE_VRAM_PRIORITY_SECOND = 3,
    TEXTURE_VRAM_PRIORITY_THIRD = 4, TEXTURE_VRAM_PRIORITY_FOURTH = 5,
    TEXTURE_VRAM_PRIORITY_FIFTH = 6,
    TEXTURE_VRAM_HALF_REGION_SIZE = 0x10000,
    TEXTURE_VRAM_FULL_REGION_SIZE = 0x20000
};

/* ACSV player points to its automatic fade controller at byte 0x10. */
enum AcsvSoundUpdateLayout {
    ACSV_SOUND_FADE_CONTROLLER = 0x10,
    ACSV_SOUND_ACTIVE = 0x74, ACSV_SOUND_UNK_78 = 0x78, ACSV_SOUND_UNK_7C = 0x7c,
    ACSV_SOUND_PRE_UPDATE_CALLBACK = 0x80, ACSV_SOUND_PRE_UPDATE_ARGUMENT = 0x84,
    ACSV_SOUND_POST_UPDATE_CALLBACK = 0x88, ACSV_SOUND_POST_UPDATE_ARGUMENT = 0x8c
};

/* Script-runner links and embedded callback state used during destruction. */
enum ScriptRunnerRemovalLayout {
    SCRIPT_RUNNER_RESOURCE = 0x128, SCRIPT_RUNNER_TEXT_STATE = 0x12c,
 SCRIPT_RUNNER_TEXT_DRAWABLE = 0x130, SCRIPT_RUNNER_CALLBACK = 0x144,
    SCRIPT_RUNNER_STOP_COUNT = 0x178, SCRIPT_RUNNER_NEXT = 0x1dc,
    SCRIPT_RUNNER_UNK_1E8 = 0x1e8
};

/* Nitro render-object animation categories and their chain/target-mask slots. */
enum NitroRenderAnimationLayout {
    NITRO_RENDER_OBJECT_SIZE = 0x54, NITRO_RENDER_MODEL = 4,
    NITRO_RENDER_MATERIAL_BLEND = 0xc, NITRO_RENDER_JOINT_BLEND = 0x14,
    NITRO_RENDER_VISIBILITY_BLEND = 0x1c,
    NITRO_ANIMATION_RESOURCE = 8,
    NITRO_ANIMATION_MATERIAL = 'M', NITRO_ANIMATION_JOINT = 'J',
    NITRO_ANIMATION_VISIBILITY = 'V',
    NITRO_RENDER_MATERIAL_ANIMATIONS = 8,
    NITRO_RENDER_JOINT_ANIMATIONS = 0x10,
    NITRO_RENDER_VISIBILITY_ANIMATIONS = 0x18,
    NITRO_RENDER_MATERIAL_TARGETS = 0x3c,
    NITRO_RENDER_JOINT_TARGETS = 0x44,
    NITRO_RENDER_VISIBILITY_TARGETS = 0x4c
};

/* Word indices in the SVM worker state and startup configuration. */
enum SvmWorkerStateIndex {
    SVM_WORKER_RUNNING = 0, SVM_WORKER_STOPPED = 1,
    SVM_WORKER_LOOP_COUNT = 0x270 / 4,
    SVM_STARTUP_CALLBACK_CALLED = 9
};

/* Fixed scratch size used when extracting decimal digits from an AI script token. */
enum { BATTLE_BRAIN_TOKEN_BUFFER_SIZE = 32 };

/* Battle HUD fade records supply polygon alpha, color selection, and depth. */
enum BattleHudFadeLayout {
    BATTLE_HUD_FADE_FIRST = 0, BATTLE_HUD_FADE_SECOND = 1,
    BATTLE_HUD_FADE_COLOR = 0, BATTLE_HUD_FADE_ALPHA = 1,
    BATTLE_HUD_FADE_DEPTH = 2
};

/* Nine hardware VRAM banks participate in the OS bank ownership bitmap. */
enum { OS_VRAM_BANK_MASK = 0x1ff, OS_BITMAP_HIGHEST_BIT = 31 };

/* Conditions allowing touch-panel waits to service PXI without normal IRQ delivery. */
enum TouchPanelWaitConstants {
    TP_WAIT_POLL_IN_IRQ = 2, TP_WAIT_POLL_IRQ_DISABLED = 4,
    TP_WAIT_POLL_IME_DISABLED = 8,
    TP_WAIT_CPU_IRQ_MODE = 0x12, TP_WAIT_CPU_IRQ_DISABLED = 0x80,
    TP_WAIT_IME_ADDRESS = 0x04000208
};

/* Operations on the battle controller's flag words at offsets 0x68 and 0x70. */
enum BattleControllerFlagOperation {
    BATTLE_CONTROLLER_TEST_FLAGS_68 = 2,
    BATTLE_CONTROLLER_CLEAR_FLAGS_70 = 3,
    BATTLE_CONTROLLER_SET_FLAGS_70 = 4,
    BATTLE_CONTROLLER_TEST_FLAGS_70 = 5
};

/* Per-party-member battle feedback, looked up by party index. */
typedef struct BattlePartyFeedbackEntry {
    unsigned char unk_00[6];
    unsigned char partyIndex;
    unsigned char unk_07[5];
    struct BattlePartyFeedbackEntry *next;
} BattlePartyFeedbackEntry;

/* Partial views of battle trick combo records and active effect records. */
typedef struct BattleTrickComboEntry {
    unsigned char unk_0; /* combo lookup ID */
    unsigned char pad_1[0xf];
    struct BattleTrickComboEntry *next;
} BattleTrickComboEntry;
typedef struct BattleTrickEffectEntry {
    signed short unk_0; /* effect kind */
    unsigned char pad_2[0x12];
    struct BattleTrickEffectEntry *next;
} BattleTrickEffectEntry;

/* Shared Nitro animation object fields used when blending mapped results. */
enum NitroAnimationObjectLayout {
    NITRO_ANIM_RESOURCE = 8,
    NITRO_ANIM_EVALUATE = 0xc, NITRO_ANIM_NEXT = 0x10,
    NITRO_ANIM_MAP_COUNT = 0x19, NITRO_ANIM_MAP = 0x1a,
    NITRO_ANIM_MAP_FLAGS = 0x300, NITRO_ANIM_MAP_ENABLED = 0x100,
    NITRO_ANIM_MAP_INDEX = 0xff
};

/* ARM7 power-manager backlight command selection. */
enum PMBacklightCommand {
    PM_BACKLIGHT_TARGET_0 = 0, PM_BACKLIGHT_TARGET_1 = 1, PM_BACKLIGHT_BOTH = 2,
    PM_BACKLIGHT_OFF = 0, PM_BACKLIGHT_ON = 1,
    PM_COMMAND_NONE = 0,
    PM_COMMAND_BACKLIGHT_1_ON = 4, PM_COMMAND_BACKLIGHT_1_OFF = 5,
    PM_COMMAND_BACKLIGHT_0_ON = 6, PM_COMMAND_BACKLIGHT_0_OFF = 7,
    PM_COMMAND_BACKLIGHT_BOTH_ON = 8, PM_COMMAND_BACKLIGHT_BOTH_OFF = 9,
    PM_COMMAND_READ_REGISTER = 0xf,
    PM_REGISTER_CONTROL = 3,
    PM_CONTROL_BACKLIGHT_TOP = 8, PM_CONTROL_BACKLIGHT_BOTTOM = 4,
    PM_INVALID_ARGUMENT = 0xffff,
    /* Two-word ARM7 utility request: command byte followed by a 16-bit argument. */
    PM_UTILITY_COMMAND_WORD = 0x02006100,
    PM_UTILITY_ARGUMENT_WORD = 0x01010000,
    PM_UTILITY_WORD_COUNT = 2,
    PM_COMMAND_POWER_OFF = 0xe
};

/* Inclusive first and exclusive end item IDs for the five inventory categories. */
enum { INVENTORY_CATEGORY_COUNT = 5, ITEM_RANGE_FIRST = 0, ITEM_RANGE_END = 1 };
typedef struct ItemCategoryIdRanges {
    unsigned short a[INVENTORY_CATEGORY_COUNT][2]; /* [category][first/end] */
} ItemCategoryIdRanges;

/* Input cursor passed to the C runtime string-scanning reader. */
typedef struct RuntimeStringInput {
    const char *cursor;
    signed int endOfInput;
} RuntimeStringInput;
enum RuntimeConversionLimits {
    RUNTIME_SCAN_MAX_CHARS = 0x7fffffff,
    RUNTIME_RANGE_ERROR = 0x22
};

/* Four-word linear tween; values retain unsigned arithmetic for wraparound. */
typedef struct LinearTween {
    unsigned int value;
    unsigned int target;
    unsigned int step;
    unsigned int remainingTicks;
} LinearTween;

/* Cursor through a sound bank's instruments and their drum/key regions. */
typedef struct SoundInstrumentIterator {
    unsigned int instrumentIndex;
    unsigned int regionIndex;
} SoundInstrumentIterator;

/* Priority-ordered power-management callback record. */
typedef struct PMCallbackRecord {
    void (*callback)(void *);
    void *argument;
    signed int priority;
    struct PMCallbackRecord *next;
} PMCallbackRecord;
enum PMCallbackInsertOrder {
    PM_CALLBACK_DEFAULT_PRIORITY = 0xff,
    PM_CALLBACK_AFTER_EQUAL = 0,
    PM_CALLBACK_BEFORE_EQUAL = 1
};
/* Deduplicated battle-result notification; skillMessageId zero denotes a level up. */
typedef struct LevelUpNotification {
    unsigned char characterId;
    unsigned char pad_1;
    unsigned short skillMessageId;
    unsigned char pad_4[4];
    struct LevelUpNotification *next;
} LevelUpNotification;
/* First resource in each character's paired equipment-menu portrait. */
enum EquipmentPortraitResource {
    EQUIPMENT_PORTRAIT_CHARACTER_1 = 0x1f41,
    EQUIPMENT_PORTRAIT_CHARACTER_2 = 0x1f55,
    EQUIPMENT_PORTRAIT_CHARACTER_3 = 0x1f91,
    EQUIPMENT_PORTRAIT_CHARACTER_4 = 0x1f5f,
    EQUIPMENT_PORTRAIT_CHARACTER_5 = 0x1f69,
    EQUIPMENT_PORTRAIT_CHARACTER_7 = 0x1f4b,
    EQUIPMENT_PORTRAIT_CHARACTER_8 = 0x1f9b
};
/* The info-list renderer owns seven 128-by-16 texture surfaces. */
enum InfoListRendererLayout {
    INFO_LIST_RENDERER_SIZE = 0x94,
    INFO_LIST_SURFACE_COUNT = 7,
    INFO_LIST_SURFACE_HANDLE_SIZE = 4,
    INFO_LIST_WIDTH_SHIFT = 4,
    INFO_LIST_HEIGHT_SHIFT = 1,
    INFO_LIST_PALETTE_INDEX = 7
};
/* Geometry matrix commands and GXSTAT stack control. */
/* TimeMove page owns a list of transient nodes and three message files. */
/* Shared graphics resource state stores three allocation keys and two task records. */
/* Item reward lists retain a saturated count for each (item, kind) pair. */
#define BIT_COUNT_PAIRS_U64 0x5555555555555555ull
#define BIT_COUNT_QUADS_U64 0x3333333333333333ull
#define BIT_COUNT_NIBBLES_U64 0x0f0f0f0f0f0f0f0full

enum ItemRewardListLayout {
    ITEM_REWARD_LIST_SIZE = 0x10,
    ITEM_REWARD_LINK_OFFSET = 0,
    ITEM_REWARD_NODE_SIZE = 0x10,
    ITEM_REWARD_ID = 8,
    ITEM_REWARD_COUNT = 0xa,
    ITEM_REWARD_KIND = 0xc,
    ITEM_REWARD_DISTINCT_COUNT = 0xc,
    ITEM_REWARD_COUNT_MAX = 99
};
/* A 2D character resource owns character data, a sprite and a cell-transfer slot. */
enum Character2DResourceLayout {
    CHARACTER2D_RESOURCE_BYTES = 0x28,
    CHARACTER2D_RESOURCE_FILE = 0,
    CHARACTER2D_RESOURCE_DATA = 4,
    CHARACTER2D_RESOURCE_SPRITE = 8,
    CHARACTER2D_RESOURCE_TRANSFER = 0x10,
    CHARACTER2D_RESOURCE_UNK18 = 0x18,
    CHARACTER2D_RESOURCE_UNK1C = 0x1c
};
enum GraphicsResourceCleanupLayout {
    GRAPHICS_RESOURCE_SECOND_KEY = 8,
    GRAPHICS_RESOURCE_THIRD_KEY = 0x10,
    GRAPHICS_RESOURCE_PRIMARY_TASK = 0x1c,
    GRAPHICS_RESOURCE_SECONDARY_TASK = 0x30
};
enum TimeMoveCleanupLayout {
    TIMEMOVE_TRANSIENT_LIST = 0x1d4,
    TIMEMOVE_MENU_STATE = 0x3f,
    TIMEMOVE_MENU_CLOSED = 7,
    TIMEMOVE_MESSAGE_FILES = 0x64,
    TIMEMOVE_MESSAGE_FILE_COUNT = 3
};
/* Text display state embeds a text cursor and keeps its initial position and motion. */
/* Word indices of the six fixed memory-backed stream records. */
/* Heap pressure checkpoints in the resource loader's pointed-to state. */
enum ResourceHeapCheckpoint {
    RESOURCE_HEAP_HANDLE_WORD = 0, RESOURCE_HEAP_CHECKPOINT_WORD = 4,
    RESOURCE_HEAP_CHECKPOINT_KIB = 128, RESOURCE_HEAP_ROLLBACK_KIB = 30,
    SOUND_ARCHIVE_HEAP_BYTES = 0x40000
};
enum MemoryStreamRecordWord {
    MEMORY_STREAM_SLOT_COUNT = 6,
    MEMORY_STREAM_POOL_BYTES = 216,
    MEMORY_STREAM_VTABLE = 0, MEMORY_STREAM_ALLOCATED = 1,
    MEMORY_STREAM_INTERFACE_ID = 2, MEMORY_STREAM_BASE = 5,
    MEMORY_STREAM_AVAILABLE_BYTES = 3, MEMORY_STREAM_READ_OFFSET_WORD = 4,
    MEMORY_STREAM_SIZE = 6, MEMORY_STREAM_ERROR_CALLBACK = 7,
    MEMORY_STREAM_ERROR_CONTEXT = 8
};
enum TextDisplaySetupLayout {
    TEXT_DISPLAY_RESOURCES = 0,
    TEXT_DISPLAY_RENDERER = 4,
    TEXT_DISPLAY_CURSOR = 0x40,
    TEXT_DISPLAY_TEXT = 0x50,
    TEXT_DISPLAY_INITIAL_POSITION = 0x60,
    TEXT_DISPLAY_MOTION_X = 0x6c,
    TEXT_DISPLAY_MOTION_Y = 0x70,
    TEXT_DISPLAY_MOTION_Z = 0x74,
    TEXT_DISPLAY_WIDTH = 0x78,
    TEXT_RENDERER_POSITION_X = 0x44,
    TEXT_RENDERER_POSITION_Y = 0x48,
    TEXT_RENDERER_POSITION_Z = 0x4c
};
/* Name-entry resources stored in the shared UI state. */
enum NameEntryResourceLayout {
    NAME_ENTRY_WORK_BUFFER = 0x44,
    NAME_ENTRY_ARCHIVE_HANDLE = 0x58,
    NAME_ENTRY_WORK_BUFFER_BYTES = 0x20
};
enum G3MatrixRegisters {
    G3_MATRIX_MODE_REGISTER = 0x04000440,
    G3_MATRIX_POP_REGISTER = 0x04000448,
    G3_MATRIX_IDENTITY_REGISTER = 0x04000454,
    G3_STATUS_REGISTER = 0x04000600,
    G3_STACK_ERROR_RESET = 0x8000,
    G3_MATRIX_PROJECTION = 0, G3_MATRIX_POSITION_VECTOR = 2,
    G3_MATRIX_TEXTURE = 3
};
/* Callback polling chooses the highest-priority enabled entry. */
/* A single-child wrapper tracks its previous position to preserve the child's offset. */
enum ActionOverlayScrollLayout {
    ACTION_SCROLL_NEXT = 4, ACTION_SCROLL_GROUP = 8, ACTION_SCROLL_ACTIVE = 0x15,
    ACTION_SCROLL_ROW_HEIGHT = 19, ACTION_SCROLL_LAST_ROW = 21, ACTION_SCROLL_STEP = -8
};
enum UiSingleChildPosition {
    UI_SINGLE_CHILD_LIST = 0x30, UI_SINGLE_CHILD_X = 0x38, UI_SINGLE_CHILD_Y = 0x3a
};
enum UiChildGroupPosition {
    UI_CHILD_GROUP_LIST = 0x30, UI_CHILD_GROUP_X = 0x34, UI_CHILD_GROUP_Y = 0x36
};
enum CallbackSelectionLayout {
    CALLBACK_SELECTION_UPDATE = 4, CALLBACK_SELECTION_DRAW = 0x18,
    CALLBACK_SELECTION_UPDATE_PRIORITY = 8, CALLBACK_SELECTION_UPDATE_CONTEXT = 0xc,
    CALLBACK_SELECTION_STORAGE = 0x30,
    CALLBACK_SELECTION_FOUND = 0x2c, CALLBACK_SELECTION_DISABLED = 0x2d,
    CALLBACK_SELECTION_ENTRIES = 0x34, CALLBACK_SELECTION_BEST = 0x38,
    CALLBACK_SELECTION_COUNT = 0x3c, CALLBACK_ENTRY_PRIORITY = 4,
    CALLBACK_ENTRY_DISABLED = 0xb, CALLBACK_ENTRY_POLL = 0x10,
    CALLBACK_ENTRY_DESTROY = 0x14
};
/* DSProt combines the six-byte MAC with the SDK owner-info record. */
/* DSProt checksum uses the reflected CRC-32 polynomial, applying it when the low bit is zero. */
#define DSPROT_CHECKSUM_POLYNOMIAL 0xedb88320U

enum DsProtOwnerCheck {
    DSPROT_MAC_BYTES = 6, DSPROT_PROFILE_BUFFER_BYTES = 0x5c,
    DSPROT_PROFILE_BIRTH_MONTH = 8, DSPROT_PROFILE_BIRTH_DAY = 9,
    DSPROT_PROFILE_NICKNAME_LENGTH = 0x20,
    DSPROT_PROFILE_TOKEN_A = 0xfb, DSPROT_PROFILE_TOKEN_B = 0xf1,
    DSPROT_PROFILE_TOKEN_SCALE = 0xc5
};
/* Value widgets share selected/normal style pairs and optional inline entry values. */
enum UiListValuePairLayout {
    UI_LIST_VALUE_VISIBILITY_FLAGS = 0x74, UI_LIST_VALUE_HIDDEN = 1,
    UI_LIST_VALUE_FIRST_CHILD = 4, UI_LIST_VALUE_SECOND_CHILD = 5,
    UI_LIST_VALUE_NUMBER_TYPE = 2, UI_LIST_VALUE_GLYPH_TYPE = 1
};
enum UiListValueLayout {
    UI_LIST_STYLE_NORMAL_VALUES = 0x22,
    UI_LIST_STYLE_SELECTED_VALUES = 0x26,
    UI_LIST_ENTRY_INLINE_VALUE = 4,
    UI_LIST_ENTRY_VALUE = 8,
    UI_LIST_VALUE_WIDGET_STYLE = 0x30
};
/* ADX service state words: callbacks, their arguments, and the reentry phase. */
enum AdxServiceStateWord {
    ADX_SERVICE_AFTER_CALLBACK = 0,
    ADX_SERVICE_BEFORE_ARGUMENT = 1,
    ADX_SERVICE_BEFORE_CALLBACK = 2,
    ADX_SERVICE_PHASE = 3,
    ADX_SERVICE_AFTER_ARGUMENT = 4
};
/* Widget image descriptors bind their texture before emitting a positioned quad. */
/* Image widgets embed the image descriptor after their callback table. */
enum { EXP_HEAP_MIN_REGION_SIZE = 0x4c };

enum UiImageWidgetLayout {
    UI_IMAGE_WIDGET_IMAGE = 0x30, UI_IMAGE_WIDGET_ALPHA = 0x42,
    UI_IMAGE_WIDGET_Z = 0x43, UI_IMAGE_WIDGET_BIND_CALLBACK = 0x48,
    UI_IMAGE_ALPHA_OPAQUE = 0x1f, UI_IMAGE_DEFAULT_Z = 0x2d,
    UI_IMAGE_POLYGON_DRAW_BOTH_FACES = 0xc0
};

enum UiImageDescriptorLayout {
    UI_IMAGE_SOURCE_X = 2, UI_IMAGE_SOURCE_Y = 4,
    UI_IMAGE_WIDTH = 6, UI_IMAGE_HEIGHT = 8,
    UI_IMAGE_X = 0xa, UI_IMAGE_Y = 0xc,
    UI_IMAGE_TEXTURE_WIDTH = 0xe, UI_IMAGE_TEXTURE_HEIGHT = 0x10,
    UI_IMAGE_Z = 0x13, UI_IMAGE_INSET_X = 0x14, UI_IMAGE_INSET_Y = 0x15,
    UI_IMAGE_BIND_CALLBACK = 0x18
};
/* SVM dispatches six callback slots for each of eight server types. */
/* Each server callback occupies three words: function, argument, and diagnostic name. */
enum TextBackgroundControlLayout {
    TEXT_BG_SIZE_SHIFT = 14, TEXT_BG_SCREEN_BASE_SHIFT = 8,
    TEXT_BG_CHARACTER_BASE_SHIFT = 2, TEXT_BG_PALETTE_SLOT_SHIFT = 13,
    TEXT_BG_COLOR_MODE_SHIFT = 7, TEXT_BG_PRESERVE_MASK = 0x43
};
enum SvmCallbackLayout {
    SVM_CALLBACK_BYTES = 0xc, SVM_CALLBACK_TYPE_BYTES = 0x48,
    SVM_CALLBACK_ARGUMENT_OFFSET = 4, SVM_CALLBACK_NAME_OFFSET = 8
};
enum SvmServerLayout {
    SVM_SERVER_TYPE_COUNT = 8, SVM_CALLBACKS_PER_TYPE = 6,
    SVM_ACTIVE_FLAGS_BYTES = 0x20, SVM_STATE_PAIR_BYTES = 8,
    SVM_RESET_COUNTER_COUNT = 6, SVM_CALLBACK_TABLE_BYTES = 0x240
};
/* Battle AI modes and shared formation-selection scratch fields. */
enum BattleAiMode {
    BATTLE_AI_ACTION = 1, BATTLE_AI_FORMATION = 2,
    BATTLE_AI_FOLLOW_UP = 4, BATTLE_AI_FORMATION_PREVIEW = 8,
    BATTLE_AI_FORMATION_CAPTURE = 16, BATTLE_AI_CLEAR_ACTION = 0xfffe
};
enum BattleFormationScratchLayout {
    BATTLE_FORMATION_SELECTED_ID = 0xf6,
    BATTLE_FORMATION_REMAINING_MATCHES = 0xf8
};
/* UI context owns a widget list, render state and three scheduler records. */
/* Resource chains are ordered by their unsigned byte priority. */
/* Inventory menu groups use their own ordering of item ID ranges. */
enum InventoryMenuCategory {
    INVENTORY_MENU_IDS_001_050 = 0, INVENTORY_MENU_IDS_301_424 = 1,
    INVENTORY_MENU_IDS_520_619 = 2, INVENTORY_MENU_IDS_701_797 = 3,
    INVENTORY_MENU_IDS_201_270 = 4
};
enum ResourceChainLayout {
    RESOURCE_CHAIN_NEXT = 0x10, RESOURCE_CHAIN_PRIORITY = 0x18
};
enum UiContextCleanupLayout {
    UI_CONTEXT_DRAW_TASK = 0, UI_CONTEXT_TASK_14 = 0x14,
    UI_CONTEXT_TASK_28 = 0x28, UI_CONTEXT_WIDGET_LIST = 0x3c,
    UI_CONTEXT_RENDER_STATE = 0x40
};
/* RTC dates count years from 2000; weekday arithmetic uses a March-based month. */
/* Affine coefficients occupy the fourth halfword of each OAM attribute record. */
enum OamAffineAllocationLayout {
    OAM_AFFINE_FIRST = 10, OAM_AFFINE_LAST = 12, OAM_AFFINE_CURRENT = 14,
    OAM_AFFINE_MATRIX_BYTES = 32, OAM_AFFINE_FX32_TO_FX16_SHIFT = 4
};
/* Byte offsets in the SDK's asynchronous RTC request state. */
enum RtcRequestLayout {
    RTC_INITIALIZED = 0, RTC_REQUEST_BUSY = 4, RTC_REQUEST_CALLBACK = 8,
    RTC_DATE_OUTPUT = 0xc, RTC_TIME_OUTPUT = 0x10,
    RTC_ALARM_CALLBACK = 0x20, RTC_PXI_TAG = 5, RTC_ARM7_PROCESSOR = 1
};

enum RtcCalendarConstants {
    RTC_YEAR_EPOCH = 2000, RTC_YEAR_WORD = 0, RTC_MONTH_WORD = 1,
    RTC_DAY_WORD = 2, RTC_MONTHS_PER_YEAR = 12, RTC_DAYS_PER_WEEK = 7
};
/* Six selection-dependent widths copied from the menu's read-only table. */
typedef struct MenuSelectionWidths { short values[6]; } MenuSelectionWidths;
enum MenuSelectionFrameLayout {
    MENU_SELECTION_CHILDREN = 0x4c, MENU_SELECTION_FRAME_CHILD = 14,
    MENU_SELECTION_RECT_X = 0x32, MENU_SELECTION_RECT_Y = 0x34,
    MENU_SELECTION_RECT_WIDTH = 0x36, MENU_SELECTION_RECT_HEIGHT = 0x38,
    MENU_SELECTION_FRAME_WIDTH = 0x3e, MENU_SELECTION_FRAME_HEIGHT = 0x40,
    MENU_SELECTION_ROW_HEIGHT = 13, MENU_SELECTION_FRAME_PADDING = 12
};
/* Retained effect requests own a position copy only in position-copy attachment mode. */
/* Field action eligibility reads player state and scene input blockers. */
enum FieldActionEligibilityLayout {
    FIELD_ACTION_PLAYER_STATE = 0x10, FIELD_ACTION_PLAYER_CONTROL = 0x68,
    FIELD_ACTION_CONTROL_FLAGS = 0xac, FIELD_ACTION_SCENE_BLOCKED = 0x85,
    FIELD_ACTION_NEEDS_GROUP_0 = 0x800, FIELD_ACTION_CONTROL_BLOCKED = 0x400,
    FIELD_ACTION_CHANNEL_MASK = 3
};
enum EffectRequestLayout {
    EFFECT_REQUEST_SIZE = 0x2c, EFFECT_REQUEST_ID = 0,
    EFFECT_REQUEST_EFFECT_ID = 2, EFFECT_REQUEST_ATTACHMENT = 4,
    EFFECT_REQUEST_PARAMS = 8, EFFECT_REQUEST_FIELD_20 = 0x20,
EFFECT_REQUEST_NEXT = 0x28,
MENU_ENTRY_POOL_LIST = 0x134, MENU_ENTRY_POOL_COUNT = 32,
    EFFECT_MANAGER_REQUEST_LIST = 0x54
};
/* Geometry FIFO DMA uses 32-bit words, a fixed destination and a completion IRQ. */
enum GeometryFifoDmaConstants {
    GEOMETRY_FIFO_REGISTER = 0x04000400,
    GEOMETRY_FIFO_DMA_TIMING = 0x38000000,
    GEOMETRY_FIFO_DMA_CONTROL = -0x3c00000
};
/* Power-management commands wait between retries and callback polls. */
enum PmCommandWait {
    PM_COMMAND_POLL_DELAY = 0x51d23,
    PM_COMMAND_RESULT_PENDING = -0x10000
};
/* Embedded callback records and owned lists in the field model manager. */
enum FieldModelManagerLayout {
    FIELD_MODEL_UPDATE_CALLBACK = 0,
    FIELD_MODEL_DRAW_CALLBACK = 0x14,
    FIELD_MODEL_ALTERNATE_DRAW_CALLBACK = 0x28,
    FIELD_MODEL_SECOND_DRAW_CALLBACK = 0x3c,
    FIELD_MODEL_ALTERNATE_SECOND_DRAW_CALLBACK = 0x50,
    FIELD_MODEL_LIST = 0x64,
    FIELD_MODEL_SECOND_LIST = 0x70
};
/* Word-at-a-time string copying: subtract one per byte and test high bits. */
/* Battle text resources pair ten font surfaces with loaded text assets. */
enum BattleTextResourceLayout {
    BATTLE_TEXT_ASSETS = 0x18, BATTLE_TEXT_SURFACES = 0x40,
    BATTLE_TEXT_LAST_ASSET = 0x3c, BATTLE_TEXT_LAST_SURFACE = 0x64,
    BATTLE_TEXT_ROW_WIDTH = 0x20, BATTLE_TEXT_COLUMNS = 0x10,
    BATTLE_TEXT_ROWS = 2, BATTLE_TEXT_LIST_END = 9
};
/* Actor cleanup restores saved ground coordinates before returning to idle. */
/* Idle selection prioritizes low HP over the alternate stance flag. */
enum BattleActorIdleSelection {
    BATTLE_IDLE_AUX_STATE = 0x128, BATTLE_IDLE_AUX_FLAGS = 0x18,
    BATTLE_IDLE_ALTERNATE_STANCE = 2, BATTLE_IDLE_SUPPRESS_MASK = 0x30,
    BATTLE_IDLE_UNIT_SIDE = 0, BATTLE_IDLE_LOW_HP_PERCENT = 30,
    BATTLE_IDLE_LOW_HP_ANIMATION = 7, BATTLE_IDLE_ALTERNATE_ANIMATION = 13,
    BATTLE_IDLE_RESET_FIELD_F8 = 0xf8
};
enum BattleActorIdleResetLayout {
    BATTLE_IDLE_ACTOR_LIST = 0xb8,
    BATTLE_IDLE_POSITION_X = 0, BATTLE_IDLE_POSITION_Z = 8,
    BATTLE_IDLE_SAVED_X = 0xec, BATTLE_IDLE_SAVED_Z = 0xf4,
    BATTLE_IDLE_RESTORE_POSITION = 0x1c0,
    BATTLE_IDLE_ACTOR_FIELD_98 = 0x98, BATTLE_IDLE_ACTOR_FLAGS = 0xa2,
    BATTLE_IDLE_UNIT_FLAGS = 0x78, BATTLE_IDLE_UNIT_INHIBIT = 0x10,
    BATTLE_IDLE_ANIMATION = 0, BATTLE_IDLE_PRESERVED_STATE_13 = 0x13
};
#define STRING_ZERO_BYTE_BIAS 0xfefefeffu
#define STRING_BYTE_HIGH_BITS 0x80808080u
/* Wave archive header: loaded-wave pointers precede the original file-offset table. */
enum WaveArchiveLoadLayout {
    WAVE_ARCHIVE_FILE_SIZE = 8, WAVE_ARCHIVE_WAVE_COUNT = 0x38,
    WAVE_ARCHIVE_TABLE = 0x3c, WAVE_ARCHIVE_NEXT_TABLE_WORD = 0x40,
    WAVE_ARCHIVE_LOAD_PADDING = 0x20,
    WAVE_ARCHIVE_ABSOLUTE_ADDRESS_MIN = 0x02000000
};
/* Numeric display nodes used by the save-screen rendering lists. */
enum SaveNumberNodeLayout {
    SAVE_NUMBER_BYTES = 0x28, SAVE_NUMBER_ID = 0,
    SAVE_NUMBER_VISIBLE = 2, SAVE_NUMBER_ALPHA = 3,
    SAVE_NUMBER_VALUE = 4, SAVE_NUMBER_X = 8, SAVE_NUMBER_Y = 0xa,
    SAVE_NUMBER_Z = 0xc, SAVE_NUMBER_SPACING = 0xe,
    SAVE_NUMBER_OFFSET_X = 0x10, SAVE_NUMBER_OFFSET_Y = 0x14,
    SAVE_NUMBER_OFFSET_Z = 0x18, SAVE_NUMBER_FONT = 0x1c,
    SAVE_NUMBER_ALIGNMENT = 0x1e,
    SAVE_NUMBER_LIST_1 = 0x758, SAVE_NUMBER_LIST_2 = 0x764,
    SAVE_NUMBER_MODE_1 = 1, SAVE_NUMBER_MODE_2 = 2,
    SAVE_NUMBER_ALPHA_OPAQUE = 0x1f
};
/* Actor data stores a shared status list and a second bank of active status bits. */
enum BattleSecondaryStatusLayout {
    BATTLE_SECONDARY_ACTOR_DATA = 0x118,
    BATTLE_SECONDARY_STATUS_LIST = 0x60,
    BATTLE_SECONDARY_STATUS_FLAGS = 0x8c
};
/* Row-major 3x3 matrix with signed 20.12 fixed-point elements. */
typedef struct Matrix33Fx {
    int m00, m01, m02;
    int m10, m11, m12;
    int m20, m21, m22;
} Matrix33Fx;
enum Matrix33FxConstants { MATRIX33_FRACTION_BITS = 12 };
/* Rules position widgets relative to the top or bottom of a sliding list panel. */
typedef struct UiListEdgeRule {
    unsigned short widgetId;
    short edge;
} UiListEdgeRule;
typedef struct UiListEdgeRuleTriple {
    unsigned short words[6];
} UiListEdgeRuleTriple;
enum UiListEdgeLayout {
    UI_LIST_EDGE_BOTTOM = 0, UI_LIST_EDGE_TOP = 1,
    UI_LIST_EDGE_RULE_COUNT = 3,
    UI_LIST_EDGE_WIDGETS_OFFSET = 0x4c,
    UI_LIST_EDGE_DISPLACEMENT_OFFSET = 0x94,
    UI_LIST_EDGE_BOTTOM_Y = 0xa0
};
/* Field message setup: resource, drawing context, and embedded message reader. */
enum FieldMessageLayout {
    FIELD_MESSAGE_STATE = 4, FIELD_MESSAGE_RESOURCE = 0xa4,
    FIELD_MESSAGE_DRAW_CONTEXT = 0xb4, FIELD_MESSAGE_PRINTER = 0xb8,
    FIELD_MESSAGE_READER = 0xec, FIELD_MESSAGE_TEXT = 0xfc,
    FIELD_MESSAGE_DRAW_MODE = 0x40, FIELD_MESSAGE_DRAW_X = 0x44,
    FIELD_MESSAGE_DRAW_Y = 0x48, FIELD_MESSAGE_DRAW_DEPTH = 0x4c,
    FIELD_MESSAGE_STYLE = 0x11
};
/* Cached actor-target pairs use intrusive links beginning at offset 0x10. */
enum BattleCachedTargetLayout {
    BATTLE_CACHED_TARGET_OWNER = 0, BATTLE_CACHED_TARGET_ACTOR = 4,
    BATTLE_CACHED_TARGET_NEXT = 0x14
};
/* Battle queue storage and offsets of embedded intrusive-list links. */
enum BattleQueueInitLayout {
    BATTLE_QUEUE_STATE_SIZE = 0x84,
    BATTLE_QUEUE_ACTION_LIST = 8, BATTLE_QUEUE_SECONDARY_LIST = 0x14,
    BATTLE_QUEUE_LIST_24 = 0x24, BATTLE_QUEUE_LIST_30 = 0x30,
    BATTLE_QUEUE_LIST_3C = 0x3c, BATTLE_QUEUE_GROUP_LIST = 0x48,
    BATTLE_QUEUE_LIST_54 = 0x54, BATTLE_QUEUE_LIST_60 = 0x60,
    BATTLE_QUEUE_LIST_6C = 0x6c,
    BATTLE_QUEUE_ACTION_LINK = 0x18, BATTLE_QUEUE_SECONDARY_LINK = 0x20,
    BATTLE_QUEUE_LINK_10 = 0x10, BATTLE_QUEUE_LINK_08 = 8
};
/* Initial party selection uses one-based character indices; zero means an empty slot. */
enum DebugPartySetupLayout {
    DEBUG_PARTY_PATH_BYTES = 0x30, DEBUG_PARTY_SLOT_COUNT = 3,
    DEBUG_PARTY_OVERRIDE_CHARACTERS = 0x12b
};
/* Sprite actions select animation sequences; restarting invalidates the cached direction. */
enum SpriteActionLayout {
    SPRITE_ACTION_DIRECTION = 0xc, SPRITE_ACTION_TABLE = 0x10,
    SPRITE_ACTION_ENTRY_BYTES = 4, SPRITE_ACTION_SEQUENCE = 2,
    SPRITE_ACTION_NONE = 0, SPRITE_ACTION_KIND_1 = 1, SPRITE_ACTION_KIND_3 = 3,
    SPRITE_SIMPLE_ACTION_TABLE = 0xc, SPRITE_ACTION_KIND_4 = 4,
    SPRITE_ACTION_KIND_14 = 14, SPRITE_ACTION_KIND_15 = 15,
    SPRITE_ACTION_DIRECTION_INVALID = 0xffff,
    SPRITE_ANIMATION_RESOURCES = 0x58, SPRITE_ANIMATION_BANK = 0xc
};
/* Scoped allocation groups retain cleanup callbacks beside 32-byte-aligned payloads. */
enum ScopedHeapLayout {
    SCOPED_HEAP_GROUPS = 4, SCOPED_HEAP_GROUP_COUNT = 0xc,
    SCOPED_ALLOCATION_SIZE = 8, SCOPED_ALLOCATION_CLEANUP = 0xc,
    SCOPED_ALLOCATION_CLEANUP_ARG1 = 0x10, SCOPED_ALLOCATION_CLEANUP_ARG2 = 0x14,
    SCOPED_ALLOCATION_PAYLOAD = 0x20,
    SCOPED_CHILD_HEAP_HANDLE = 8, SCOPED_CHILD_HEAP_OWNER = 0xc,
    SCOPED_CHILD_HEAP_CATEGORY = 0x10, SCOPED_CHILD_HEAP_STORAGE = 0x14,
    SCOPED_HEAP_CATEGORY_BYTES = 0x24, SCOPED_HEAP_CHILD_LIST = 0xc
};
/* Common list records loaded from prm/list CSV tables; unknown column meanings retain offsets. */
enum ListItemRecordLayout {
    LIST_ITEM_RECORD_SIZE = 0x2c, LIST_ITEM_ID = 0,
    LIST_ITEM_FIELD_04 = 4, LIST_ITEM_FLAGS = 8, LIST_ITEM_FIELD_10 = 0x10,
    LIST_ITEM_VALUABLES_LIST = 0x30, LIST_ITEM_FLAG_COLUMN_BOOLEAN = 1
};
/* AFS archive directory words are big-endian; StartMemIdx uses a memory-backed SJ. */
enum AdxMemoryArchiveLayout {
    ADX_AFS_FILE_COUNT = 4, ADX_AFS_DIRECTORY = 8, ADX_AFS_ENTRY_SIZE = 8,
    ADX_MEMORY_SJ_CAPACITY = 0x40000000, ADX_PLAYER_SOURCE_KIND = 2,
    ADX_SOURCE_MEMORY = 2
};
/* Fixed-point view rectangles and OAM callbacks for the two 2D render surfaces. */
/* Cell rendering callbacks may suppress drawing; matrix caches track surfaces used. */
enum CellRenderDispatchLayout {
    CELL_SURFACE_ENABLED = 0x10, CELL_SURFACE_BEFORE = 0x18,
    CELL_SURFACE_AFTER = 0x1c, CELL_RENDER_DRAW_ENABLED = 0x30,
    CELL_MATRIX_SURFACES_USED = 0x20, CELL_MATRIX_CACHE_NONE = -1,
    CELL_SURFACE_TEXTURE = 0, CELL_SURFACE_MAIN_OBJ = 1,
    CELL_SURFACE_SUB_OBJ = 2, CELL_SURFACE_INVALID = 3
};

enum ScreenRenderSurfaceLayout {
    SCREEN_SURFACE_X = 0, SCREEN_SURFACE_Y = 4,
    SCREEN_SURFACE_WIDTH = 8, SCREEN_SURFACE_HEIGHT = 12,
    SCREEN_SURFACE_TARGET = 0x14, SCREEN_SURFACE_OAM_CALLBACK = 0x28,
    SCREEN_SURFACE_AFFINE_CALLBACK = 0x2c, SCREEN_SURFACE_SIZE = 72,
    SCREEN_SURFACE_VISIBILITY_CALLBACK = 0x34,
    SCREEN_RENDERER_Z = 0x80, SCREEN_WIDTH_FX = 0x100000,
    SCREEN_HEIGHT_FX = 0xc0000, SCREEN_TARGET_MAIN = 1, SCREEN_TARGET_SUB = 2
};
/* Cell-animation VRAM transfers: texture, main OBJ, and sub OBJ destinations. */
enum CellTransferLayout {
    CELL_TRANSFER_CALLBACK_WORD = 0, CELL_TRANSFER_COUNT_WORD = 1,
    CELL_TRANSFER_STATES_WORD = 2, CELL_TRANSFER_STATE_SIZE = 0x30,
    CELL_TRANSFER_DESTINATION_BYTES = 0xc, CELL_TRANSFER_SOURCE_BYTES = 0x18,
    CELL_TRANSFER_TARGET_COUNT = 3, CELL_TRANSFER_TEXTURE_SOURCE = 0x14,
    CELL_TRANSFER_OBJ_SOURCE = 0x10, CELL_TRANSFER_ACTIVE = 0x1c,
    CELL_TRANSFER_DRAWN_MASK = 0x20, CELL_TRANSFER_REQUEST_MASK = 0x24,
    CELL_TRANSFER_SOURCE_OFFSET = 0x28, CELL_TRANSFER_BYTE_SIZE = 0x2c
};
/* Hardware memory cleared at startup and NitroSDK linear-congruential RNG defaults. */
#define STARTUP_VRAM_BANKS 0x1ff
#define STARTUP_LCDC_VRAM 0x06800000
#define STARTUP_VRAM_BYTES 0xa4000
#define STARTUP_MAIN_OAM 0x07000000
#define STARTUP_SUB_OAM 0x07000400
#define STARTUP_MAIN_PALETTE 0x05000000
#define STARTUP_SUB_PALETTE 0x05000400
#define STARTUP_OAM_PALETTE_BYTES 0x400
#define STARTUP_HIDDEN_OBJ 0xc0
#define RNG32_MULTIPLIER 0x5d588b65
#define RNG64_MULTIPLIER 0x5d588b656c078965ULL
#define RNG_INCREMENT 0x269ec3
/* RNG fields are stored relative to the main-heap handle in the startup state block. */
enum StartupRandomLayout {
    STARTUP_RNG32_SEED_WORD = 1, STARTUP_RNG32_MULTIPLIER_WORD = 2,
    STARTUP_RNG32_INCREMENT_WORD = 3, STARTUP_RNG64_SEED = 0x20,
    STARTUP_RNG64_MULTIPLIER = 0x28, STARTUP_RNG64_INCREMENT = 0x30
};
/* Counted synchronization objects retain their kind in the high byte. */
#define OS_COUNTED_LOCK_KIND_MASK 0xff000000u
enum OSCountedLockLayout {
    OS_COUNTED_LOCK_OWNER = 8, OS_COUNTED_LOCK_STATE = 12,
    OS_COUNTED_LOCK_KIND_1 = 0x10000000,
    OS_COUNTED_LOCK_KIND_2 = 0x20000000,
    OS_COUNTED_LOCK_KIND_3 = 0x30000000
};
/* NitroSDK ARM9 thread/context offsets; stacks grow down from stackBottom. */
enum OSThreadLayout {
    OS_THREAD_ARGUMENT = 4, OS_THREAD_RETURN = 0x3c,
    OS_THREAD_STATE = 0x64, OS_THREAD_NEXT = 0x68,
    OS_THREAD_ID = 0x6c, OS_THREAD_PRIORITY = 0x70,
    OS_THREAD_SUSPEND_COUNT = 0x74, OS_THREAD_QUEUE = 0x78,
    OS_THREAD_QUEUE_PREV = 0x7c, OS_THREAD_QUEUE_NEXT = 0x80,
    OS_THREAD_MUTEX_HEAD = 0x84, OS_THREAD_MUTEX_TAIL = 0x88,
    OS_THREAD_MUTEX = 0x8c, OS_THREAD_STACK_TOP = 0x90,
    OS_THREAD_STACK_BOTTOM = 0x94, OS_THREAD_STACK_WARNING = 0x98,
    OS_THREAD_JOIN_HEAD = 0x9c, OS_THREAD_JOIN_TAIL = 0xa0,
    OS_THREAD_SPECIFIC = 0xa4, OS_THREAD_SLEEP_ALARM = 0xb0,
    OS_THREAD_DESTRUCTOR = 0xb4
};
#define OS_THREAD_STACK_BOTTOM_MAGIC 0xfddb597d
#define OS_THREAD_STACK_TOP_MAGIC 0x7bf9dd5b
/* Field overlay widgets own optional text resources and an embedded printer task. */
/* Interaction setup selects the directional field indicator animation. */
enum FieldInteractionIndicatorLayout {
    FIELD_INTERACTION_MODE = 0x10, FIELD_INTERACTION_TARGET = 0x370,
    FIELD_INTERACTION_INDICATOR_ACTIVE = 0x374, FIELD_INTERACTION_MODE_ACTIVE = 8,
    FIELD_MANAGER_INTERACTION_LIST = 0x40,
    FIELD_INDICATOR_LIST = 0x3c, FIELD_INDICATOR_ID = 8,
    FIELD_INDICATOR_NEXT = 0x38, FIELD_INTERACTION_INDICATOR_ID = 0x32c9,
    FIELD_INDICATOR_VERTICAL = 5, FIELD_INDICATOR_HORIZONTAL = 4,
    FIELD_INDICATOR_DIRECTION_INVALID = 4, FIELD_TOUCH_ACTIVE = 4
};
enum FieldOverlayWidgetLayout {
    FIELD_OVERLAY_WIDGET_LIST = 0, FIELD_OVERLAY_SECOND_WIDGET_LIST = 0xc,
    FIELD_OVERLAY_MANAGER_SIZE = 0x2c,
    FIELD_OVERLAY_FIRST_WIDGET_LINK = 0x1d8,
    FIELD_OVERLAY_SECOND_WIDGET_LINK = 0x1e0,
    FIELD_OVERLAY_OTHER_LIST = 0x20, FIELD_OVERLAY_OTHER_LINK = 0x1ec,
    FIELD_OVERLAY_WIDGET_TEXT_RESOURCE = 0x128,
    FIELD_OVERLAY_WIDGET_PRINTER = 0x144,
    FIELD_OVERLAY_WIDGET_TEXT_REQUEST = 0x178
};
/* Main-engine BG extended palettes use VRAM E, F, G, or the F/G pair. */
enum MainBgExtendedPaletteLayout {
    VRAM_STATE_MAIN_BG_EXT_PALETTE = 7,
    VRAM_BANK_FG = 0x60,
    GX_MAIN_DISPLAY_CONTROL = 0x04000000,
    GX_VRAM_CONTROL_E = 0x04000244,
    GX_VRAM_CONTROL_F = 0x04000245,
    GX_VRAM_CONTROL_G = 0x04000246,
    GX_BG_EXT_PALETTE_ENABLE = 0x40000000,
    VRAM_BG_EXT_PALETTE_SLOT_0 = 0x84,
    VRAM_BG_EXT_PALETTE_SLOT_1 = 0x8c
};
/* Query dispatch for a hexadecimal memory-file handle; unsupported queries return -1. */
enum HexFileQueryLayout {
    HEX_FILE_BYTE_SIZE = 8,
    HEX_FILE_QUERY_300 = 300, HEX_FILE_QUERY_301 = 301, HEX_FILE_QUERY_302 = 302,
    HEX_FILE_QUERY_200 = 200, HEX_FILE_QUERY_201 = 201, HEX_FILE_QUERY_202 = 202,
    HEX_FILE_QUERY_203 = 203, HEX_FILE_QUERY_204 = 204, HEX_FILE_QUERY_205 = 205,
    HEX_FILE_QUERY_299 = 299, HEX_FILE_QUERY_600 = 600, HEX_FILE_QUERY_400 = 400
};
/* Expand-burst children are initialized from thirty packed six-byte sprite records. */
enum FxExpandBurstLayout {
    FX_BURST_CHILD_COUNT = 30, FX_BURST_RECORD_SIZE = 6,
    FX_BURST_CHILDREN = 0x54, FX_BURST_CHILD_ID = 0x2a,
    FX_BURST_CHILD_ACTIVE = 0x30, FX_BURST_CHILD_NEXT = 0x38,
    FX_BURST_SCALE_X = 0x10, FX_BURST_SCALE_Y = 0x12,
    FX_BURST_FIXED_SCALE_X = 0x14, FX_BURST_FIXED_SCALE_Y = 0x18
};
/* Embedded callback nodes owned by the battle entrance sequence. */
enum BattleEntranceCallbackLayout {
    BATTLE_ENTRANCE_UPDATE_CALLBACK = 0,
    BATTLE_ENTRANCE_CAMERA_CALLBACK = 0x14,
    BATTLE_ENTRANCE_SUB_CAMERA_CALLBACK = 0x28,
    BATTLE_ENTRANCE_RENDER_CALLBACK = 0x3c,
    BATTLE_ENTRANCE_SUB_RENDER_CALLBACK = 0x50,
    BATTLE_ENTRANCE_EFFECT_CALLBACK = 0x64,
    BATTLE_ENTRANCE_SUB_EFFECT_CALLBACK = 0x78,
    BATTLE_ENTRANCE_FINISHED = 0x90
};
/* Geometry-engine command ports used for a translated/scaled textured quad. */
#define GX_REG_MTX_PUSH 0x04000444
#define GX_REG_MTX_POP 0x04000448
#define GX_REG_MTX_SCALE 0x0400046c
#define GX_REG_MTX_TRANSLATE 0x04000470
#define GX_REG_COLOR 0x04000480
#define GX_REG_TEXCOORD 0x04000488
#define GX_REG_VERTEX_XY 0x04000490
#define GX_REG_BEGIN 0x04000500
#define GX_REG_END 0x04000504
enum TexturedQuadConstant {
    GX_PRIMITIVE_QUADS = 1, GX_FIXED_ONE = 0x1000,
    QUAD_VERTEX_RIGHT_BOTTOM = 0x3c0003c0,
    QUAD_VERTEX_RIGHT_TOP = 0x040003c0,
    QUAD_VERTEX_LEFT_TOP = 0x04000040,
    QUAD_VERTEX_LEFT_BOTTOM = 0x3c000040
};
/* A rendered list row references an entry and selects normal/disabled frame pairs. */
enum UiListRowLayout {
    UI_LIST_ROW_CHILDREN = 0x30, UI_LIST_ROW_ENTRY_ID = 0x3a,
    UI_LIST_DETAIL_TEXT_CHILD = 2, UI_LIST_DETAIL_ID_CHILD = 1,
    UI_LIST_DETAIL_WIDGET_TEXT_ID = 0x4c, UI_LIST_DETAIL_TEXT_STYLE = 0x16,
    UI_LIST_ROW_SELECTED = 0x3c, UI_LIST_ROW_OWNER = 0x48,
    UI_LIST_OWNER_STYLE = 0x30, UI_LIST_STYLE_SELECTED_FRAMES = 0x1a,
    UI_LIST_STYLE_NORMAL_FRAMES = 0x1e,
    UI_LIST_ENTRY_TEXT_ID = 2, UI_LIST_ENTRY_RESOURCE_INDEX = 4,
    UI_LIST_ENTRY_FLAGS = 6, UI_LIST_ENTRY_DISABLED = 1,
    UI_LIST_ROW_LABEL_ID = 0x4c
};
/* Geometry command buffering state; word zero of each buffer is its used count. */
enum GeometryCommandBufferLayout {
    GX_COMMAND_BUFFER = 0, GX_COMMAND_DMA_BUSY = 4,
    GX_COMMAND_USE_FIFO_DMA = 8, GX_COMMAND_DMA_MIN_BYTES = 0x100,
    GX_COMMAND_LAST_DMA_CHANNEL = 3,
    GX_COMMAND_DMA_ASYNC = 8, GX_COMMAND_BUFFER_WORDS = 0xc0,
    GX_COMMAND_FIFO = 0x04000400
};
/* Texture SRT animation dictionaries contain five flag/value track pairs. */
enum TextureSrtAnimationLayout {
    TEXTURE_SRT_DICT = 8,
    TEXTURE_SRT_SCALE_S_TRACK = 0, TEXTURE_SRT_SCALE_T_TRACK = 2,
    TEXTURE_SRT_ROTATION_TRACK = 4, TEXTURE_SRT_TRANSLATE_S_TRACK = 6,
    TEXTURE_SRT_TRANSLATE_T_TRACK = 8,
    TEXTURE_SRT_SCALE_IDENTITY = 1, TEXTURE_SRT_ROTATION_IDENTITY = 2,
    TEXTURE_SRT_TRANSLATION_IDENTITY = 4,
    TEXTURE_SRT_PACKED_IDENTITY_ROTATION = 0x10000000,
    TEXTURE_SRT_UNIT_SCALE = 0x1000
};
/* Shared PXI FIFO readiness word in the OS system work area. */
typedef struct PxiSystemWork {
    unsigned char reserved[0x388];
    unsigned int callbackReady;
} PxiSystemWork;
/* Each processor publishes one bit per registered PXI FIFO tag. */
typedef struct PxiCallbackReadyWork {
    unsigned char reserved[0x388];
    unsigned int callbackReady[2];
} PxiCallbackReadyWork;
enum PxiFifoInitConstant {
    PXI_FIFO_TAG_COUNT = 32, PXI_FIFO_INIT_CONTROL = 0xc408,
    PXI_FIFO_TAG_OS = 12, PXI_FIFO_TAG_CTRDG = 13, PXI_ARM7_PROCESSOR = 1,
    CTRDG_FIFO_COMMAND_MASK = 0x3f, CTRDG_FIFO_INIT_ACK = 1,
    PXI_FIFO_RECV_IRQ = 0x40000, PXI_SYNC_INPUT_MASK = 0xf,
    PXI_SYNC_OUTPUT_SHIFT = 8, PXI_SYNC_POLL_TIMEOUT = 1000
};
/* Power-management initialization and its ARM7 FIFO service. */
enum PowerManagementInitLayout {
    PM_INITIALIZED = 0, PM_FRAME_SNAPSHOT_1 = 4, PM_FRAME_SNAPSHOT_2 = 8,
    PM_COMMAND_BUSY = 0x2c, PM_COMPLETION_CALLBACK = 0x30,
    PM_COMPLETION_ARGUMENT = 0x34, PM_REGISTER_RESULT = 0x38,
    PM_PXI_TAG = 8, PM_ARM7_PROCESSOR = 1, PM_READY_POLL_DELAY = 100,
    PM_SHARED_FRAME_COUNTER = 0x02fffc3c
};
/* Text-widget hit rectangle and the three outcomes of touch tracking. */
enum TextWidgetHitLayout {
    TEXT_WIDGET_DRAWABLE = 0x30, TEXT_WIDGET_HIT_X = 0x3a,
    TEXT_WIDGET_HIT_Y = 0x3c, TEXT_DRAWABLE_WIDTH = 0x18,
    TEXT_DRAWABLE_HEIGHT = 0x1c,
    TEXT_WIDGET_PRINTER = 0x40, TEXT_WIDGET_PRINT_STATE = 0x44,
    TEXT_DRAWABLE_PREPARE_METHOD = 4, TEXT_DRAWABLE_CLEAR_METHOD = 8,
    UI_TOUCH_HIT = 0, UI_TOUCH_NO_EVENT = 1, UI_TOUCH_MISS = 2
};
/* Parsed MPEG audio frame header, stored as twelve 32-bit fields. */
enum MpegAudioHeaderLayout {
    MPEG_HEADER_VERSION_ID = 0, MPEG_HEADER_LAYER = 4,
    MPEG_HEADER_CRC_PRESENT = 8, MPEG_HEADER_BITRATE_INDEX = 12,
    MPEG_HEADER_SAMPLE_RATE_INDEX = 16, MPEG_HEADER_PADDING = 20,
    MPEG_HEADER_PRIVATE = 24, MPEG_HEADER_CHANNEL_MODE = 28,
    MPEG_HEADER_MODE_EXTENSION = 32, MPEG_HEADER_COPYRIGHT = 36,
    MPEG_HEADER_ORIGINAL = 40, MPEG_HEADER_EMPHASIS = 44,
    MPEG_CHANNEL_MONO = 3
};
/* Model material block and palette-name binding records in NitroSystem resources. */
enum ModelPaletteBindingLayout {
    MODEL_MATERIAL_BLOCK_OFFSET = 8,
    MATERIAL_PALETTE_DICT_OFFSET = 2,
    TEXTURE_PALETTE_DICT_OFFSET = 0x34,
    MATERIAL_PALETTE_BINDING_FLAGS = 3,
    MATERIAL_PALETTE_BOUND = 1,
    MATERIAL_BINDING_INDEX_OFFSET = 0, MATERIAL_BINDING_INDEX_COUNT = 2,
    TEXTURE_RESOURCE_PALETTE_KEY = 0x2c,
    TEXTURE_RESOURCE_PALETTE_SIZE = 0x30, TEXTURE_RESOURCE_PALETTE_FLAGS = 0x32,
    TEXTURE_RESOURCE_PALETTE_DATA = 0x38,
    PALETTE_INFO_OFFSET_HALFWORD = 0, PALETTE_INFO_FLAGS_HALFWORD = 1,
    PALETTE_INFO_FOUR_COLOR = 1, MATERIAL_PALETTE_BASE = 0x1c
};
/* List-panel displacement is 20.12 fixed point. */
enum UiSlideListPanelLayout {
    UI_SLIDE_LIST_WIDGETS = 0x4c,
    UI_SLIDE_LIST_TEXT_RESOURCE = 0x88,
    UI_SLIDE_LIST_DISPLACEMENT = 0x94,
    UI_SLIDE_LIST_START_DISPLACEMENT = 0x5a000,
    UI_WIDGET_FLAG_BIT0 = 1
};
/* DMA fill32: fixed source, 32-bit units, optional IRQ and immediate enable. */
/* Incrementing 32-bit DMA copy control words, with optional enable and IRQ bits. */
#define DMA_COPY32_CONTROL 0x04000000
#define DMA_COPY32_IRQ_CONTROL 0x44000000
#define DMA_COPY32_ENABLED_CONTROL 0x84000000
#define DMA_COPY32_ENABLED_IRQ_CONTROL 0xc4000000
#define DMA_SETUP_KEEP_CHANNEL0 4
#define DMA_FILL32_CONTROL 0x05000000
#define DMA_FILL32_IRQ_CONTROL 0x45000000
#define DMA_FILL32_ENABLED_CONTROL 0x85000000
#define DMA_FILL32_ENABLED_IRQ_CONTROL 0xc5000000
enum DmaFillSetupFlag {
    DMA_SETUP_FILL32 = 0x10,
    DMA_SETUP_FILL32_KEEP_CHANNEL0 = 0x14
};
/* NitroSDK arena heaps use doubly linked free/allocated cells and 32-byte allocation alignment. */
/* NitroSDK arena identifiers shared by the ARM9 arena boundary queries. */
enum OSArenaId {
    OS_ARENA_MAIN = 0, OS_ARENA_MAINEX = 2, OS_ARENA_ITCM = 3,
    OS_ARENA_DTCM = 4, OS_ARENA_SHARED = 5, OS_ARENA_WRAM_MAIN = 6
};

enum ArenaHeapLayout {
    ARENA_HEAP_CURRENT = 0, ARENA_HEAP_DESCRIPTORS = 0x10,
    ARENA_HEAP_DESCRIPTOR_SIZE = 0xc,
    ARENA_HEAP_FREE_LIST = 4, ARENA_HEAP_ALLOCATED_LIST = 8,
    ARENA_HEAP_CELL_PREVIOUS = 0, ARENA_HEAP_CELL_NEXT = 4,
    ARENA_HEAP_CELL_SIZE = 8, ARENA_HEAP_CELL_HEADER = 0x20,
    ARENA_HEAP_ALLOCATION_ROUNDUP = 0x3f,
    ARENA_HEAP_ALIGNMENT_MASK = 0x1f, ARENA_HEAP_MIN_SPLIT = 0x40
};
/* Battle text panels retain a message resource and a texture-backed text object. */
enum BattleTextPanelLayout {
    BATTLE_TEXT_RESOURCE = 0, BATTLE_TEXT_OBJECT = 4,
    BATTLE_TEXT_CLEAR_CALLBACK = 4,
    BATTLE_TEXT_X = 0x44, BATTLE_TEXT_Y = 0x48, BATTLE_TEXT_Z = 0x4c,
    BATTLE_TEXT_DEPTH_FX = 0x2d0000
};
/* GBA cartridge header marker used to select the module-ID location. */
enum CartridgeHeaderConstant { CTRDG_GBA_FIXED_VALUE = 0x96 };
/* Cartridge FIFO removal notification and its one-shot user callback state. */
enum CartridgeRemovalConstant {
    CARTRIDGE_FIFO_COMMAND_MASK = 0x3f,
    CARTRIDGE_FIFO_REMOVED = 0x11,
    CARTRIDGE_REMOVAL_HANDLED_WORD = 3,
    CARTRIDGE_REMOVAL_CALLBACK_WORD = 6
};
/* Seven-entry menu: enabled rows, animated horizontal positions and selection state. */
enum SevenEntryMenuLayout {
    SEVEN_MENU_STATE_POINTER = 0x1c0, SEVEN_MENU_STATE = 0x20,
    SEVEN_MENU_ENABLED = 0x21, SEVEN_MENU_X_POSITIONS = 0x28,
    SEVEN_MENU_SELECTION = 0x8f, SEVEN_MENU_VISIBLE_COUNT = 0x90,
    SEVEN_MENU_ENTRY_COUNT = 7, SEVEN_MENU_ROW_STEP = 25
};
/* ID-keyed field-node list and its ten-entry distinct-ID scratch table. */
/* Circular field regions use fixed-point X/Z centers and an integer radius. */
enum FieldRadiusRegionLayout {
    FIELD_RADIUS_REGION_LIST = 0xdc,
    FIELD_RADIUS_REGION_X = 0, FIELD_RADIUS_REGION_Z = 4,
    FIELD_RADIUS_REGION_RADIUS = 8, FIELD_RADIUS_REGION_NEXT = 0x10,
    FIELD_RADIUS_REGION_FX_SHIFT = 12
};
enum FieldNodeListLayout {
    FIELD_NODE_LIST_HEAD = 0x48, FIELD_NODE_NEXT = 0x24,
    FIELD_NODE_DISTINCT_CAPACITY = 10
};
/* Texture pattern bindings update the texture parameters and source-size ratios. */
enum TexturePatternBindingLayout {
    TEXTURE_PATTERN_DICTIONARY = 0x3c,
    TEXTURE_PATTERN_NORMAL_KEY = 8, TEXTURE_PATTERN_COMPRESSED_KEY = 0x18,
    TEXTURE_PATTERN_RESULT_PARAM = 0x10,
    TEXTURE_PATTERN_RESULT_RATIO_S = 0x30, TEXTURE_PATTERN_RESULT_RATIO_T = 0x34,
    TEXTURE_PATTERN_SIZE_MASK = 0x7ff, TEXTURE_PATTERN_HEIGHT_SHIFT = 11
};
/* Word indices in the scanline alarm queue state. */
enum VAlarmQueueWord { VALARM_LAST_SCANLINE_WORD = 1, VALARM_FRAME_WORD = 2 };
/* Texture SRT result: fixed-point scales, rotation, translation and texel dimensions. */
enum TextureSrtLayout {
    TEX_SRT_SCALE_S = 0x18, TEX_SRT_SCALE_T = 0x1c,
    TEX_SRT_SIN = 0x20, TEX_SRT_COS = 0x22,
    TEX_SRT_TRANSLATE_S = 0x24, TEX_SRT_TRANSLATE_T = 0x28,
    TEX_SRT_WIDTH = 0x2c, TEX_SRT_HEIGHT = 0x2e
};
/* Battle reward item records copied into the results screen before granting inventory items. */
enum BattleRewardItemLayout {
 BATTLE_REWARD_PENDING_ITEMS = 0x10c, BATTLE_REWARD_RESULT_COUNT = 0x714,
 BATTLE_REWARD_RESULT_SIZE = 16, BATTLE_REWARD_ITEM_ID = 8,
     BATTLE_REWARD_ITEM_COUNT = 10, BATTLE_REWARD_ITEM_FLAGS = 12,
    BATTLE_REWARD_ITEM_NEXT = 4,
    BATTLE_REWARD_LIST_ITEM_ID = 2, BATTLE_REWARD_LIST_CATEGORY = 4,
    BATTLE_REWARD_LIST_FLAGS = 6, BATTLE_REWARD_LIST_COUNT = 8,
    BATTLE_REWARD_LIST_HAS_COUNT = 4, BATTLE_REWARD_ITEM_LIST_CHILD = 2
};
/* Linear stream buffer: returning a read chunk restores availability and rewinds its offset. */
enum StreamChunkBufferLayout {
 STREAM_CHUNK_VALID = 4, STREAM_CHUNK_AVAILABLE = 0xc,
 STREAM_CHUNK_OFFSET = 0x10, STREAM_CHUNK_BASE = 0x14,
 STREAM_CHUNK_CAPACITY = 0x18, STREAM_CHUNK_ERROR_CALLBACK = 0x1c,
 STREAM_CHUNK_ERROR_CONTEXT = 0x20, STREAM_CHUNK_INVALID_MODE = -3
};
/* Equipment character-name label slides from x=256 to x=90 in ten ticks. */
enum EquipmentNameLabelLayout {
    EQUIPMENT_NAME_X = 0x50e4, EQUIPMENT_NAME_FLAGS = 0x50f8,
    EQUIPMENT_NAME_SLIDE_TICK = 0x50fa, EQUIPMENT_NAME_SLIDING = 8,
    EQUIPMENT_NAME_START_X = 256, EQUIPMENT_NAME_SLIDE_DELTA = -166,
    EQUIPMENT_NAME_SLIDE_FRAMES = 10, EQUIPMENT_NAME_Y_FX = 0x23000,
    EQUIPMENT_NAME_SLOT = 11, EQUIPMENT_NAME_DEPTH = 20,
    EQUIPMENT_NAME_MESSAGE_BANK = 4
};
/* Paired character sprites in the equipment menu and their slide-in state. */
enum EquipmentPortraitLayout {
 EQUIPMENT_PORTRAIT_LEFT = 0x5564, EQUIPMENT_PORTRAIT_RIGHT = 0x5568,
 EQUIPMENT_PORTRAIT_SLIDE_TICKS = 0x556c, EQUIPMENT_PORTRAIT_CHARACTER = 0x556d
};
/* Each of nine battle cells selects four shared corner-marker IDs. */
typedef struct BattleCellCornerTable {
    short values[36];
} BattleCellCornerTable;
enum BattleCornerMarkerConstant {
    BATTLE_CORNER_MARKER_HIDDEN = 2,
    BATTLE_CORNER_MARKER_HIDE = -1,
    BATTLE_CORNER_MARKER_FLAGS = 0x18,
    BATTLE_CORNER_MARKER_VALUE = 0x20
};
/* Battle movement action offsets; positions and velocity are three fixed-point words. */
enum BattleMoveActionLayout {
    BATTLE_MOVE_ACTION = 0x128,
    BATTLE_MOVE_SAVED_POSITION = 0x18,
    BATTLE_MOVE_DESTINATION = 0x24,
    BATTLE_MOVE_VELOCITY = 0x30,
    BATTLE_MOVE_HEADING = 0x92,
    BATTLE_MOVE_PHASE = 0x1c,
    BATTLE_MOVE_COMPLETION = 0x24,
    BATTLE_MOVE_TARGET_CELL = 0x74,
    BATTLE_MOVE_COMPLETE = 9999
};
/* Alpha-fade task fields, callback slot, modes and update results. */
enum UiAlphaFadeConstant {
    UI_FADE_TARGET = 0x30, UI_FADE_MODE = 0x34,
    UI_FADE_PHASE = 0x3a,
    UI_FADE_TICK = 0x36, UI_FADE_DURATION = 0x38,
    UI_FADE_SET_ALPHA = 0x20, UI_FADE_IN = 1, UI_FADE_OUT = 2,
    UI_FADE_RUNNING = 0, UI_FADE_NO_TARGET = 1, UI_FADE_COMPLETE = 2,
    UI_FADE_MAX_ALPHA = 31
};
/* Standard palette RAM addresses and per-palette transfer sizes. */
/* Textured menu strip and its attached label. */
/* View motion and projection fields in the active screen state. */
enum ScreenViewLayout {
    SCREEN_VIEW_SCREEN_X = 0x44, SCREEN_VIEW_SCREEN_Y = 0x48,
    SCREEN_VIEW_DEFAULT_POSITION = 0x50, SCREEN_VIEW_SCALE = 0x6c,
    SCREEN_VIEW_MODE = 0xe0, SCREEN_VIEW_POSITION = 0xfc,
    SCREEN_VIEW_TARGET = 0x160, SCREEN_VIEW_MOTION_POSITION = 0x16c,
    SCREEN_VIEW_ARRIVAL_CALLBACK = 0x178,
    SCREEN_VIEW_MOVING_MODE_3 = 3, SCREEN_VIEW_MOVING_MODE_4 = 4,
    SCREEN_VIEW_STEP = 3, SCREEN_VIEW_CENTER_X = 160, SCREEN_VIEW_CENTER_Y = 88
};
enum MenuStripDrawConstants {
    MENU_STRIP_TEXTURE = 0x94, MENU_STRIP_DEPTH = 0x6a,
    MENU_STRIP_LABEL_DEPTH = 0x6b, MENU_STRIP_LABEL_SLOT = 5,
    MENU_STRIP_LABEL_STYLE = 0x18, MENU_POLYGON_OPAQUE = 0x1f
};
enum PaletteUploadConstants {
    PALETTE_RAM_MAIN = 0x05000000, PALETTE_RAM_SUB = 0x05000400,
    PALETTE_RAM_MAIN_OBJ = 0x05000200, PALETTE_RAM_SUB_OBJ = 0x05000600,
    PALETTE_FORMAT_16 = 3, PALETTE_FORMAT_256 = 4,
    PALETTE_16_BYTES = 32, PALETTE_256_BYTES = 512, PALETTE_DMA_CHANNEL_MAX = 3
};

/* Ratio meter drawn from the current and maximum values of an attached record. */
enum RatioBarLayout {
    RATIO_BAR_RECORD = 0x118,
    RATIO_BAR_CURRENT = 4,
    RATIO_BAR_MAXIMUM = 8,
    RATIO_BAR_TEXTURE = 0x20,
    RATIO_BAR_FILL_WIDTH = 192
};

/* Command-panel entrance animation uses one shared 20.12 offset, decayed per widget. */
enum BattleCommandSlideConstants {
    BATTLE_COMMAND_SLIDE_OFFSET = 0x5c,
    BATTLE_COMMAND_SLIDE_RETAIN_PERCENT = 60,
    BATTLE_COMMAND_SLIDE_ACTIVE_THRESHOLD = 0x800,
    BATTLE_COMMAND_SLIDE_INITIAL_OFFSET = 85 << 12
};

/* Saved camera views used while the menu is displayed. */
/* DSProt code-signature checks return these tokens to their checksum callers. */
/* Encoded check addresses and checksum gates used by DSProt callback wrappers. */
enum DSProtCallbackCheck {
    DSPROT_CHECK_CAPACITY = 32,
    DSPROT_CHECK_ADDRESS_PAGE = 0x1000,
    DSPROT_CHECK_ADDRESS_TAIL = 0x320,
    DSPROT_CHECK_ADDRESS_BIAS = 0x1320,
    DSPROT_CHECKSUM_SEED = 0x30eb87,
    DSPROT_CHECK_DIVISOR_A = 241,
    DSPROT_CHECK_DIVISOR_B = 251
};

enum DSProtSignatureResult {
    DSPROT_SIGNATURE_MISMATCH = 0xb177,
    DSPROT_SIGNATURE_MATCH = 0xaa65
};

enum MenuCameraLayout {
    MENU_CAMERA_VIEW_SIZE = 0xcc,
    MENU_CAMERA_FIRST_BACKUP = 0x94,
    MENU_CAMERA_SECOND_BACKUP = 0x160
};

/* Word indices in the cached background affine transform and its four hardware slots. */
enum BackgroundAffineCacheLayout {
    BG_AFFINE_CENTER_X_WORD = 0xe,
    BG_AFFINE_CENTER_Y_WORD = 0xf,
    BG_AFFINE_ORIGIN_X_WORD = 0x10,
    BG_AFFINE_ORIGIN_Y_WORD = 0x11,
    BG_AFFINE_DIRTY_WORD = 0x13,
    BG_AFFINE_MAIN_BG2_SLOT = 4,
    BG_AFFINE_MAIN_BG3_SLOT = 3,
    BG_AFFINE_SUB_BG2_SLOT = 2,
    BG_AFFINE_SUB_BG3_SLOT = 1
};

/* Text-run storage and positioning in the field message display. */
enum FieldMessageTextLayout {
    FIELD_MESSAGE_RUN_STRIDE = 0x50,
    FIELD_MESSAGE_RUN_FONT = 0x48,
    FIELD_MESSAGE_RUN_TASK = 0x4c,
    FIELD_MESSAGE_RUN_TEXT = 0x80,
    FIELD_MESSAGE_RUN_STRING = 0x90,
    FIELD_MESSAGE_TEXT_OBJECTS = 0x2c8,
    FIELD_MESSAGE_RUN_COUNT = 0x300,
    FIELD_MESSAGE_TEXT_WIDTH = 240,
    FIELD_MESSAGE_TEXT_HEIGHT = 16,
    FIELD_MESSAGE_TEXT_LEFT = 24,
    FIELD_MESSAGE_TEXT_TOP = 82,
    FIELD_MESSAGE_LINE_HEIGHT = 14,
    FIELD_MESSAGE_TEXT_DEPTH = 0x26c
};

/* Rendering startup owns two allocation contexts, three views, and two fixed pools. */
enum RenderStartupConstants {
    RENDER_ALLOCATION_CONTEXT_SIZE = 28,
    RENDER_VIEW_SIZE = 152,
    RENDER_VIEW_CALLBACKS_SIZE = 72,
    RENDER_DEFAULT_PRIORITY = 31,
    RENDER_POOL_CAPACITY = 64
};

/* Battle status entries retain three effect arguments and a signed duration byte. */
enum BattleStatusEntryLayout {
    BATTLE_STATUS_ENTRY_SIZE = 0x18,
    BATTLE_STATUS_ENTRY_KIND = 2,
    BATTLE_STATUS_ENTRY_ARG0 = 4,
    BATTLE_STATUS_ENTRY_ARG1 = 6,
    BATTLE_STATUS_ENTRY_ARG2 = 8,
    BATTLE_STATUS_ENTRY_DURATION = 10,
    BATTLE_STATUS_ENTRY_FLAGS = 14,
    BATTLE_STATUS_ENTRY_INDEFINITE = 1,
    BATTLE_STATUS_LIST_LINKS = 4,
    BATTLE_STATUS_LIST_BYTES = 0x10,
    BATTLE_STATUS_ENTRY_LINK_OFFSET = 0x10,
BATTLE_STATUS_ENTRY_NEXT = 0x14,
    BATTLE_STATUS_INDEFINITE_DURATION = -1
};

/* Byte offsets in the NitroSystem global 3D command and transform state. */
/* Result-scene completion and saved battle outcome fields. */
/* A world fog group owns an intrusive list of fog entries. */
enum WorldFogGroupLayout {
    WORLD_FOG_GROUP_ENTRIES = 8, WORLD_FOG_GROUP_BYTES = 0x18
};

/* Allocation-record capacity and model draw-task priority used during engine startup. */
enum EngineStartupConstants {
    ENGINE_STARTUP_ALLOCATION_RECORD_COUNT = 0x40,
    ENGINE_STARTUP_MODEL_DRAW_PRIORITY = 0x3ee
};

enum ResourceGroupLoadConstants {
    RESOURCE_GROUP_CHILD_COUNT = 4,
    RESOURCE_GROUP_NO_CHILD = 0xffff,
    RESOURCE_GROUP_LOAD_BASE = 2,
    RESOURCE_GROUP_LOAD_CHILDREN = 4,
    RESOURCE_LOAD_SELF = 1, RESOURCE_ENTRY_GROUP_ID = 4,
    RESOURCE_LOAD_OK = 0, RESOURCE_LOAD_ENTRY_MISSING = 2,
    RESOURCE_LOAD_SELF_FAILED = 6,
    SOUND_LOAD_SEQUENCE_ARCHIVE = 8,
    SOUND_LOAD_ALL_FLAGS = 0xff,
    SOUND_LOAD_CACHE_ARCHIVE = 1,
    SOUND_LOAD_SEQUENCE_ARCHIVE_MISSING = 3,
    SOUND_LOAD_SEQUENCE_ARCHIVE_FAILED = 7
};

enum BattleResultsFlowLayout {
    BATTLE_RESULTS_FINISHED = 0x3c,
    BATTLE_RESULTS_OUTCOME = 0x135,
    BATTLE_RESULTS_PENDING_ACTORS = 0x10c
};

/* Intrusive list headers store object pointers; links live at linkOffset in each object. */
enum IntrusiveListLayout {
    INTRUSIVE_LIST_HEAD = 0, INTRUSIVE_LIST_TAIL = 4,
    INTRUSIVE_LIST_COUNT = 8, INTRUSIVE_LIST_LINK_OFFSET = 0xa,
    INTRUSIVE_LINK_PREVIOUS = 0, INTRUSIVE_LINK_NEXT = 4
};

/* SSAR sequence entries use -1 as the absent sequence-data offset. */
enum SoundSequenceArchiveLayout {
    SOUND_SEQUENCE_ARCHIVE_COUNT = 0x1c,
    SOUND_SEQUENCE_ARCHIVE_ENTRIES = 0x20,
    SOUND_SEQUENCE_ARCHIVE_ENTRY_SIZE = 0xc,
    SOUND_SEQUENCE_ARCHIVE_ENTRY_ABSENT = -1
};

/* Packed geometry commands precede the global matrix-cache flags. */
enum NNSG3dGlobalLayout {
    G3D_GLB_COMMAND_WORD = 0,
    G3D_GLB_PARAMETER_WORD = 1,
    G3D_GLB_PARAMETER_WORDS = 0x3e,
    G3D_GLB_FLAGS_WORD = 0x3f,
    G3D_GLB_BASE_TRANSLATION_X = 0xe0,
    G3D_GLB_BASE_TRANSLATION_Y = 0xe4,
    G3D_GLB_BASE_TRANSLATION_Z = 0xe8,
    G3D_GLB_BASE_SCALE_X = 0xec,
    G3D_GLB_BASE_SCALE_Y = 0xf0,
    G3D_GLB_BASE_SCALE_Z = 0xf4,
    G3D_GLB_FLAGS = 0xfc,
    G3D_GLB_INVERSE_VIEW_VALID = 0x8,
 G3D_GLB_INVERSE_BASE_CAMERA_VALID = 0x80,
    G3D_FX_ONE = 0x1000
};

/* Clear-image uploads keep the saved bank mask in word 0 and an LCDC base in word 4.
 * The base precedes the depth bank by 0x20000 bytes; a single A bank uses 0x067e0000. */
enum ClearImageUploadLayout {
    CLEAR_IMAGE_SAVED_BANKS = 0, CLEAR_IMAGE_UPLOAD_BASE = 4,
    CLEAR_IMAGE_BANK_A_BASE = 0x067e0000,
    CLEAR_IMAGE_BANK_B_BASE = 0x06800000,
    CLEAR_IMAGE_BANK_C_BASE = 0x06820000,
    CLEAR_IMAGE_BANK_D_BASE = 0x06840000
};
/* Split VRAM upload state, indexed in words. */
/* VRAM bank selection masks and indices in the SDK's four-halfword bank state. */
enum VramBankMask {
    VRAM_BANK_A = 1, VRAM_BANK_B = 2, VRAM_BANK_C = 4, VRAM_BANK_D = 8,
    VRAM_BANK_E = 0x10, VRAM_BANK_F = 0x20, VRAM_BANK_G = 0x40,
    VRAM_BANK_H = 0x80, VRAM_BANK_I = 0x100,
    VRAM_STATE_LCDC = 0, VRAM_STATE_MAIN_OBJ = 2,
    VRAM_STATE_ARM7 = 3,
    VRAM_ARM7_SLOT_0 = 0x82, VRAM_ARM7_SLOT_1 = 0x8a
};
/* Nitro 3D material texture binding fields and packed texture formats. */
enum MaterialTextureBindingLayout {
    TEXTURE_RESOURCE_NORMAL_KEY = 8, TEXTURE_RESOURCE_NORMAL_SIZE = 0xc,
    TEXTURE_RESOURCE_NORMAL_FLAGS = 0x10, TEXTURE_RESOURCE_NORMAL_DATA = 0x14,
    TEXTURE_RESOURCE_COMPRESSED_KEY = 0x18, TEXTURE_RESOURCE_COMPRESSED_SIZE = 0x1c,
    TEXTURE_RESOURCE_COMPRESSED_FLAGS = 0x20, TEXTURE_RESOURCE_COMPRESSED_DATA = 0x24,
    TEXTURE_RESOURCE_COMPRESSED_INDEX_DATA = 0x28, TEXTURE_RESOURCE_LOADED = 1,
    MATERIAL_TEXTURE_PARAM = 0x14,
    MATERIAL_ORIGINAL_WIDTH = 0x20, MATERIAL_ORIGINAL_HEIGHT = 0x22,
    MATERIAL_TEXTURE_SCALE_S = 0x24, MATERIAL_TEXTURE_SCALE_T = 0x28,
    TEXTURE_FORMAT_MASK = 0x1c000000, TEXTURE_FORMAT_COMPRESSED_4X4 = 0x14000000,
    TEXTURE_FIXED_ONE = 0x1000,
    MATERIAL_TEXTURE_BINDING_FLAGS = 3, MATERIAL_TEXTURE_BOUND = 1,
    MATERIAL_DICTIONARY_OFFSET = 4,
    MATERIAL_TEXTURE_DICT_OFFSET = 0,
    MATERIAL_UNBOUND_TEXTURE_PARAM_MASK = 0xc00f0000
};
/* Loaded credit CSV rows contain a numeric value, 32-byte text, and a trailing value. */
enum CreditsEntryLayout {
    CREDITS_ENTRY_BYTES = 40, CREDITS_ENTRY_TEXT = 4,
    CREDITS_ENTRY_TRAILING_VALUE = 0x24,
    CREDITS_ENTRY_COUNT = 0x74, CREDITS_ENTRY_TABLE = 0x78
};
/* Main BG extended-palette uploads temporarily expose banks E/F/G through LCDC. */
/* Main OBJ palette uploads save the bank mask and its LCDC address as words. */
enum ObjExtPaletteUploadLayout {
    OBJ_EXT_UPLOAD_LCDC_BASE = 1, OBJ_EXT_UPLOAD_SAVED_BANKS = 2,
    OBJ_EXT_UPLOAD_BANK_F = 0x20, OBJ_EXT_UPLOAD_BANK_G = 0x40
};
enum BgExtPaletteUploadLayout {
    SUB_BG_EXT_UPLOAD_SAVED_BANKS = 0,
    BG_EXT_UPLOAD_LOGICAL_OFFSET = 3, BG_EXT_UPLOAD_LCDC_BASE = 4,
    BG_EXT_UPLOAD_SAVED_BANKS = 5,
    VRAM_LCDC_BANK_E_BASE = 0x06880000,
    VRAM_LCDC_BANK_F_BASE = 0x06890000,
    VRAM_LCDC_BANK_G_BASE = 0x06894000,
    VRAM_LCDC_BASE = 0x06800000, VRAM_LCDC_BANK_H_OFFSET = 0x98000,
    VRAM_LCDC_BANK_I_BASE = 0x068a0000,
    BG_EXT_PALETTE_BANK_G_OFFSET = 0x4000
};
/* Sound attenuation is in tenths of a decibel; the result packs gain and divider. */
enum SoundChannelVolumeConstants {
    SOUND_VOLUME_MIN_DECIBELS = -723, SOUND_VOLUME_TABLE_BIAS = 723,
    SOUND_VOLUME_DIVIDE_16_THRESHOLD = -240,
    SOUND_VOLUME_DIVIDE_4_THRESHOLD = -120,
    SOUND_VOLUME_DIVIDE_2_THRESHOLD = -60,
    SOUND_VOLUME_DIVIDER_SHIFT = 8
};
enum VramUploadLayout {
    VRAM_UPLOAD_FIRST_BASE = 1,
    VRAM_UPLOAD_TEXTURE_PALETTE_BASE = 2,
    VRAM_UPLOAD_SAVED_TEXTURE_PALETTE_BANKS = 3,
    VRAM_UPLOAD_SAVED_TEXTURE_BANKS = 5,
    VRAM_UPLOAD_SECOND_BASE = 6,
    VRAM_UPLOAD_SPLIT_OFFSET = 7,
    VRAM_UPLOAD_DMA_THRESHOLD = 0x30,
    VRAM_UPLOAD_DMA16_THRESHOLD = 0x1c,
    VRAM_UPLOAD_DMA_DISABLED = -1
};

/* Joint scalar track words: encoding flags, then byte offset into the animation. */
enum JointScalarTrackLayout {
    JOINT_TRACK_FLAGS_WORD = 0,
    JOINT_TRACK_DATA_OFFSET_WORD = 1
};

/* Battle object transitions compare the incoming objects with the previously tracked list. */
enum BattleObjectTransitionConstants {
    BATTLE_TRACKED_OBJECTS = 0x160, BATTLE_OBJECT_ID = 0x90,
    BATTLE_OBJECT_PAUSE_SOURCE = 0x118, BATTLE_TRANSITION_KIND = 7,
    BATTLE_TRANSITION_STATE = 0x16, BATTLE_TRANSITION_KEEP_OBJECTS = 8,
    BATTLE_TRANSITION_EMPTY_STATE = 4, BATTLE_COMBO_SET_PAUSED = 6,
    BATTLE_COMBO_FINISH = 7, BATTLE_COMBO_RESET = 0
};

/* World-map route records own waypoint lists; endpoint waypoints carry one extra CSV value. */
enum WorldRouteLayout {
    WORLD_ROUTE_ID = 0,     WORLD_ROUTE_POINTS = 4,
    WORLD_ROUTE_BYTES = 0x24,
    WORLD_ROUTE_POINT_LINK = 0xc, WORLD_ROUTE_FIELD_18 = 0x18,
    WORLD_ROUTE_POINT_ID = 0, WORLD_ROUTE_POINT_ENDPOINT_VALUE = 4,
    WORLD_ROUTE_POINT_X = 6, WORLD_ROUTE_POINT_Y = 8,
    WORLD_ROUTE_TABLE_WORLD = 0, WORLD_ROUTE_TABLE_TM = 1
};

/* Four triangular faces use three fixed-point vertices and a preceding cross-product normal. */
enum EffectFaceGeometryConstants {
    EFFECT_FACE_FIRST_VERTEX = 0x58c74,
    EFFECT_FACE_HALF_EXTENT = 2048, EFFECT_FACE_HEIGHT = 1024
};

/* Weapon and armor CSV records share this layout; unknown columns retain offset names. */
enum WeaponCsvRecordLayout {
    WEAPON_CSV_RECORD_SIZE = 0x2c,
    WEAPON_CSV_ID = 0, WEAPON_CSV_FIELD_04 = 4,
    WEAPON_CSV_FLAGS = 8, WEAPON_CSV_FIELD_0C = 12,
    WEAPON_CSV_FIELD_12 = 0x12, WEAPON_CSV_FIELD_14 = 0x14,
    WEAPON_CSV_FIELD_16 = 0x16, WEAPON_CSV_FIELD_18 = 0x18,
    WEAPON_CSV_FIELD_1A = 0x1a, WEAPON_CSV_FIELD_1C = 0x1c,
    WEAPON_CSV_FIELD_1E = 0x1e, WEAPON_CSV_FIELD_20 = 0x20
};

/* ARM7 sound timer command and the eight software alarm slots. */
enum SoundTimerCommandConstants {
    SOUND_COMMAND_STOP_TIMER = 0x0d,
    SOUND_ALARM_SLOT_COUNT = 8
};

/* Active sound instances retain a volume ramp, command completion and channel state. */
enum ActiveSoundInstanceLayout {
    ACTIVE_SOUND_VOLUME_RAMP = 0x1c, ACTIVE_SOUND_STATE = 0x2c,
    ACTIVE_SOUND_OWNER_LIST = 4, ACTIVE_SOUND_RESOURCE = 8,
    ACTIVE_SOUND_RESOURCE_OWNER = 0xc, ACTIVE_SOUND_RESOURCE_FREE_LIST = 0xc,
    ACTIVE_SOUND_COMMAND_DONE = 0x2d, ACTIVE_SOUND_UNK_2E = 0x2e,
    ACTIVE_SOUND_PENDING_COMMAND = 0x2f,
    ACTIVE_SOUND_VOLUME_MAX = 0x7f, ACTIVE_SOUND_VOLUME_MAX_FIXED = 0x7f00,
    ACTIVE_SOUND_COMMAND_TAG = 0x30, ACTIVE_SOUND_CHANNEL = 0x3c,
    ACTIVE_SOUND_LAST_VOLUME = 0x3e, ACTIVE_SOUND_VOLUME_40 = 0x40,
    ACTIVE_SOUND_VOLUME_41 = 0x41, ACTIVE_SOUND_FADING_OUT = 2,
    ACTIVE_SOUND_TAG_MODE = 0x34, ACTIVE_SOUND_OWNER_TAG = 0x38,
    ACTIVE_SOUND_INSTANCE_TAG = 0x3a, ACTIVE_SOUND_TAG_SINGLE = 1, ACTIVE_SOUND_TAG_PAIR = 2,
    ACTIVE_SOUND_PRIORITY = 0x3d,
ACTIVE_SOUND_SLOT_COUNT = 16, ACTIVE_SOUND_SLOT_BYTES = 0x44
};

/* Field-camera distance control flags and configured distance increments. */
enum FieldCameraDistanceLayout {
    FIELD_CAMERA_TARGET_X = 0xc, FIELD_CAMERA_TARGET_Z = 0x14,
    /* Word indices in the current and target fixed-point position vectors. */
    FIELD_CAMERA_CURRENT_X_WORD = 0, FIELD_CAMERA_CURRENT_Y_WORD = 1,
    FIELD_CAMERA_CURRENT_Z_WORD = 2, FIELD_CAMERA_TARGET_X_WORD = 3,
    FIELD_CAMERA_TARGET_Y_WORD = 4, FIELD_CAMERA_TARGET_Z_WORD = 5,
    FIELD_CAMERA_TARGET_TOLERANCE_FX = 0x5000, FIELD_CAMERA_FRACTION_BITS = 12,
    FIELD_CAMERA_TARGET_RADIUS = 0x8e,
    FIELD_CAMERA_HEADING = 0x48,
 FIELD_CAMERA_CONTROL_FLAGS = 0x7c,
    FIELD_CAMERA_DISTANCE_FLAGS = 0x88, FIELD_CAMERA_BASE_DISTANCE = 0x90,
    FIELD_CAMERA_FAR_INCREMENT = 0x92, FIELD_CAMERA_NEAR_INCREMENT = 0x94,
    FIELD_CAMERA_DISTANCE_STEP_FX = 0x20000,
    FIELD_CAMERA_MIN_DISTANCE = 0x200
};

/* A pivot key supplies one unit matrix element and two signed components. */
enum AnimationRotationKeyEncoding {
    ANIMATION_ROTATION_PIVOT_KEY = 0x8000,
    ANIMATION_ROTATION_KEY_INDEX_MASK = 0x7fff,
    ANIMATION_ROTATION_PIVOT_ELEMENT_MASK = 15,
    ANIMATION_ROTATION_PIVOT_NEGATIVE = 16,
    ANIMATION_ROTATION_NEGATE_SECOND = 32,
    ANIMATION_ROTATION_NEGATE_FIRST = 64
};

/* Child 7 slides in, pauses for one second, then accelerates offscreen. */
/* Composite panel positions preserve each child's offset from the panel origin. */
enum UiCompositePanelLayout {
    UI_PANEL_CHILDREN = 0x8c, UI_PANEL_DECORATION = 0x90,
    UI_PANEL_ORIGIN_X = 0x94, UI_PANEL_ORIGIN_Y = 0x96,
    UI_PANEL_ORIGIN_DEPTH = 0x98, UI_PANEL_BASE_DEPTH = 0x48,
    UI_PANEL_CHILD_DEPTH = 0x43, UI_PANEL_DECORATION_DEPTH = 0x38,
    UI_PANEL_BASE_X = 0x44, UI_PANEL_BASE_Y = 0x46,
    UI_PANEL_CHILD_X = 0x3a, UI_PANEL_CHILD_Y = 0x3c,
    UI_PANEL_DECORATION_X = 0x34, UI_PANEL_DECORATION_Y = 0x36
};
enum UiChildSlideLayout {
    UI_CHILD_SLIDE_LIST = 0x4c, UI_CHILD_SLIDE_PHASE = 0x8c,
    UI_CHILD_SLIDE_OFFSET = 0x90, UI_CHILD_SLIDE_CHILD = 7,
    UI_CHILD_SLIDE_INIT = 0, UI_CHILD_SLIDE_ENTER = 1,
    UI_CHILD_SLIDE_PAUSE = 2, UI_CHILD_SLIDE_EXIT = 3,
    UI_CHILD_SET_X = 0x10, UI_CHILD_SET_Y = 0x14
};

/* Scanline alarms store a callback, frame/scanline deadline and periodic/cancel flags. */
/* Tick alarm nodes form a deadline-sorted doubly linked queue. */
enum TickAlarmLayout {
    TICK_ALARM_CALLBACK = 0, TICK_ALARM_ARGUMENT = 4,
    TICK_ALARM_TIMER_CONTROL = 0x04000106, TICK_ALARM_IRQ_MASK = 0x10,
 TICK_COUNTER_TIMER_CONTROL = 0x04000102, TICK_COUNTER_TIMER_COUNT = 0x04000100,
 TICK_COUNTER_TIMER_ENABLE_IRQ_DIV64 = 0xc1,
    TICK_ALARM_IRQ_CHECK_OFFSET = 0x3ff8,
    TICK_ALARM_DEADLINE = 0x0c, TICK_ALARM_PREVIOUS = 0x14,
    TICK_ALARM_NEXT = 0x18, TICK_ALARM_PERIOD = 0x1c,
    TICK_ALARM_START = 0x24, TICK_ALARM_QUEUE_HEAD = 4, TICK_ALARM_QUEUE_TAIL = 8
};
enum VAlarmLayout {
    VALARM_HANDLER = 0, VALARM_ARGUMENT = 4, VALARM_FRAME = 0xc,
VALARM_SCANLINE = 0x10, VALARM_DELAY = 0x12, VALARM_VCOUNT_REGISTER = 0x04000006,
    VALARM_PERIODIC = 0x1c, VALARM_CANCELLED = 0x24,
    VALARM_PREVIOUS = 0x14, VALARM_NEXT = 0x18,
    VALARM_QUEUE_FRAME = 8, VALARM_QUEUE_HEAD = 0xc, VALARM_QUEUE_TAIL = 0x10,
    VALARM_DISPLAY_STATUS_REGISTER = 0x04000004, VALARM_VCOUNT_IRQ_ENABLE = 0x20,
    VALARM_IRQ_MASK = 4, VALARM_PENDING = 0, VALARM_READY = 1, VALARM_LATE = 2,
    /* Scanlines per Nintendo DS display frame, including vertical blanking. */
    VALARM_SCANLINES_PER_FRAME = 263
};

/* Battle-grid icon nodes hold world X/Z and a one-based icon selector. */
enum BattleGridIconLayout {
    BATTLE_GRID_ICON_CELL_COUNT = 9,
    BATTLE_GRID_ICON_X = 4, BATTLE_GRID_ICON_Z = 12,
    BATTLE_GRID_ICON_KIND = 0x38,
    BATTLE_GRID_ICONS_HIDDEN = 0x15c,
    BATTLE_GRID_ICON_HEIGHT = 0x24000
};

/* Eight text slots share update and draw registrations in the numeric overlay. */
enum NumericOverlayLayout {
    NUMERIC_OVERLAY_SIZE = 0x304, NUMERIC_OVERLAY_SLOT_COUNT = 8,
    NUMERIC_OVERLAY_SLOT_STRIDE = 0x50,
    NUMERIC_OVERLAY_TEXT_BUFFER = 0x48,
    NUMERIC_OVERLAY_WIDGETS = 0x2c8,
    NUMERIC_OVERLAY_SCREEN = 0x302,
    NUMERIC_OVERLAY_RESOURCES = 0x28, NUMERIC_OVERLAY_DRAW_NODE = 0x14,
    NUMERIC_OVERLAY_TEXT_RELEASE = 0xc
};

/* Expandable-heap block headers use FR/UD signatures and packed allocation attributes. */
/* Word offsets used by the two SVM service threads. */
enum SvmServiceThreadWords {
    SVM_SERVICE_RUNNING = 2,
    SVM_THREAD_MODE = 8,
    SVM_THREADED_MODE = 2,
    SVM_NONTHREADED_MODE_MAX = 1,
    SVM_INITIALIZATION_RESET_BYTES = 20,
    SVM_SECONDARY_RUNNING = 4,
    SVM_SECONDARY_STOPPED = 5,
    SVM_SECONDARY_LOOP_COUNT = 0x26c / 4,
    SVM_SERVICE_WAKE_THREAD = 0x264 / 4,
    SVM_SERVICE_LOOP_COUNT = 0x268 / 4
};

enum ExpHeapBlockConstants {
    EXP_HEAP_COMMON_HEADER_SIZE = 0x24,
    EXP_HEAP_FREE_LIST_TAIL = 4,
    EXP_HEAP_ALLOCATION_MODE = 0x12,
    EXP_HEAP_BEST_FIT = 1,
    EXP_HEAP_BLOCK_HEADER_SIZE = 0x10,
    EXP_HEAP_MIN_FREE_REGION = 0x14,
    EXP_HEAP_FREE_SIGNATURE = 0x4652,
    EXP_HEAP_USED_SIGNATURE = 0x5544,
    EXP_HEAP_ALLOC_FROM_TAIL = 0x8000,
    EXP_HEAP_ALIGNMENT_GAP_MASK = 0x7f00,
    EXP_HEAP_GROUP_ID_MASK = 0xff
};

/* Nitro model node rotation encoding and joint-result matrix offset. */
enum ModelNodeRotationEncoding {
    MODEL_NODE_TRANSLATION_ZERO = 1, MODEL_NODE_ROTATION_IDENTITY = 2,
    MODEL_NODE_ROTATION_PIVOT = 8, MODEL_NODE_PIVOT_INDEX_MASK = 0xf0,
    MODEL_NODE_PIVOT_NEGATIVE = 0x100,
    MODEL_NODE_PIVOT_B_NEGATIVE = 0x200,
    MODEL_NODE_PIVOT_A_NEGATIVE = 0x400,
    MODEL_JOINT_ROTATION_MATRIX = 0x28
};

/* Five field object groups each own a list and a removal callback. */
enum FieldObjectGroupLayout {
    FIELD_OBJECT_GROUPS_SIZE = 24,
    FIELD_OBJECT_SELECTION_FLAGS = 0x34,
    FIELD_OBJECT_SELECTION_0_MASK = 0x20,
    FIELD_OBJECT_SELECTION_1_MASK = 0x10,
    FIELD_OBJECT_SELECTION_2_MASK = 0x40,
    FIELD_OBJECT_GROUP_0 = 4, FIELD_OBJECT_GROUP_1 = 8,
    FIELD_OBJECT_GROUP_2 = 12, FIELD_OBJECT_GROUP_3 = 16,
    FIELD_OBJECT_GROUP_4 = 20,
    FIELD_OBJECT_GROUP_LIST = 4, FIELD_OBJECT_GROUP_REMOVE_CALLBACK = 16,
    FIELD_OBJECT_GROUP_1_AUX_LIST = 24,
    FIELD_OBJECT_GROUP_0_LINK = 56, FIELD_OBJECT_GROUP_1_LINK = 64,
    FIELD_OBJECT_GROUP_2_LINK = 72, FIELD_OBJECT_GROUP_3_LINK = 80,
    FIELD_OBJECT_GROUP_4_LINK = 48
};

/* Transform component offsets in the scene object; angles are unsigned turns. */
enum SceneTransformOffsets {
    SCENE_TRANSLATION_X = 0x6c, SCENE_TRANSLATION_Y = 0x70,
    SCENE_TRANSLATION_Z = 0x74, SCENE_SCALE_X = 0x78,
    SCENE_SCALE_Y = 0x7c, SCENE_SCALE_Z = 0x80,
    SCENE_ROTATION_AXIS = 0x84, SCENE_AXIS_ANGLE = 0x90,
    SCENE_ROTATION_Y = 0x94, SCENE_ROTATION_X = 0x98,
    SCENE_ROTATION_Z = 0x9c, SCENE_LOCAL_MATRIX = 0xa0,
    SCENE_ROTATION_MATRIX = 0xd0, SCENE_TRANSFORM_DIRTY = 0xf4,
    SCENE_ROTATION_DIRTY = 0xf8
};

typedef signed char s8;
typedef unsigned char u8;

/* Low bit in the expanded-heap block's user tag marks a managed resource. */
typedef struct HeapResourceTag {
    u8 managedResource : 1;
} HeapResourceTag;
typedef signed short s16;
typedef unsigned short u16;
typedef signed int s32;
typedef unsigned int u32;
typedef signed long long s64;
typedef unsigned long long u64;
typedef float f32;
typedef double f64;
typedef int BOOL;

/* Battle text objects and their fixed-point display positions. */
enum BattleTextLayout {
    BATTLE_TEXT_ENTRY_STRIDE = 0x50,
    BATTLE_TEXT_FONT_TABLE = 0x48,
    BATTLE_TEXT_OBJECT_TABLE = 0x70,
    BATTLE_TEXT_RESET_CALLBACK = 4,
    BATTLE_TEXT_POSITION_X = 0x44,
    BATTLE_TEXT_POSITION_Y = 0x48,
    BATTLE_TEXT_POSITION_Z = 0x4c,
    BATTLE_TEXT_POSITION_SHIFT = 12
};

/* ARM branch encodings recognized by the overlay instruction cipher. */
enum InstructionCipherConstants {
    CIPHER_BRANCH_NONE = 0, CIPHER_BRANCH_BLX = 1,
    CIPHER_BRANCH_BL = 2, CIPHER_BRANCH_B = 3,
    CIPHER_ARM_OPCODE_SHIFT = 24, CIPHER_ARM_OPCODE_MASK = 0xff,
    CIPHER_ARM_BRANCH_MASK = 0x0e, CIPHER_ARM_BRANCH_OPCODE = 0x0a,
    CIPHER_ARM_CONDITION_MASK = 0xf0, CIPHER_ARM_UNCONDITIONAL = 0xf0,
    CIPHER_ARM_LINK_OPCODE_BIT = 1,
    CIPHER_BRANCH_LINK_BIT = 0x01000000,
    CIPHER_BRANCH_DISPLACEMENT_BIAS = 0x402,
    CIPHER_BYTE_TABLE_SIZE = 256
};

/* SJRBF ring buffer tracks separately reserved read and write chunks. */
enum SjrbfLayout {
    SJRBF_VALID = 4, SJRBF_READ_AVAILABLE = 0xc,
    SJRBF_WRITE_AVAILABLE = 0x10, SJRBF_WRITE_OFFSET = 0x14,
    SJRBF_READ_OFFSET = 0x18, SJRBF_BUFFER = 0x1c,
    SJRBF_CAPACITY = 0x20, SJRBF_EXTRA_BYTES = 0x24,
    SJRBF_WRITE_RESERVED = 0x28, SJRBF_READ_RESERVED = 0x30,
    /* Bytes returned through PutChunk since the last reset. */
    SJRBF_WRITE_RETURNED = 0x2c, SJRBF_READ_RETURNED = 0x34,
    SJRBF_ERROR_CALLBACK = 0x38, SJRBF_ERROR_CONTEXT = 0x3c,
    SJRBF_WRITE = 0, SJRBF_READ = 1, SJRBF_INVALID_MODE = -3,
    SJRBF_POOL_COUNT = 24, SJRBF_HANDLE_BYTES = 0x48,
    SJRBF_VTABLE_WORD = 0, SJRBF_VALID_WORD = 1, SJRBF_INTERFACE_ID_WORD = 2,
    SJRBF_BUFFER_WORD = 7, SJRBF_CAPACITY_WORD = 8, SJRBF_EXTRA_BYTES_WORD = 9,
    SJRBF_ERROR_CALLBACK_WORD = 14, SJRBF_ERROR_CONTEXT_WORD = 15,
    SJRBF_UNK_40_WORD = 16, SJRBF_UNK_44_WORD = 17
};

/* Encoded text has four extended glyph banks and one level of substituted text. */
enum EncodedTextConstants {
    TEXT_CODE_END = 0xff00, TEXT_BYTE_END = 0xff,
    TEXT_BYTE_CONTROL = 0xfd, TEXT_BANK1_PREFIX = 0xfe,
    TEXT_BANK2_PREFIX = 0xfc, TEXT_BANK3_PREFIX = 0xfb, TEXT_BANK4_PREFIX = 0xfa,
    TEXT_INSERT_SAVE_NAME = 0xfd10, TEXT_INSERT_NAME_0 = 0xfd11,
    TEXT_INSERT_NAME_1 = 0xfd12, TEXT_INSERT_NAME_2 = 0xfd13,
    TEXT_SAVE_NAME_OFFSET = 0x12, TEXT_NAME_0_OFFSET = 2,
    TEXT_NAME_1_OFFSET = 0x22, TEXT_NAME_2_OFFSET = 0x42
};

/* Map marker nodes contain two sprites and fixed-point map coordinates. */
enum MapMarkerLayout {
    MAP_MARKER_LIST = 0x10c, MAP_MARKER_NEXT = 0x70,
    MAP_VIEW_FLAGS = 0x3c, MAP_VIEW_X = 0x44, MAP_VIEW_Y = 0x48,
    MAP_VIEW_SCALE = 0x6c, MAP_VIEW_HIDE_MARKERS = 2,
    MAP_MARKER_SPRITE_FLAGS = 0x18, MAP_MARKER_SPRITE_X = 0x1c,
    MAP_MARKER_SPRITE_Y = 0x20, MAP_MARKER_SPRITE_RESOURCE = 7001,
    MAP_MARKER_UNIT_SCALE = 4096,
    FIELD_INDICATOR_ACTIVE = 1, FIELD_INDICATOR_Y_OFFSET = 48,
    FIELD_INDICATOR_MODE_0_END = 9, FIELD_INDICATOR_MODE_1_END = 10,
    FIELD_INDICATOR_MODE_2_END = 12, FIELD_INDICATOR_MODE_3_END = 15
};

/* CRI Nitro file handles retain an embedded FSFile or an externally supplied handle. */
enum NitroCiFileLayout {
    NITRO_CI_HANDLE_COUNT = 10, NITRO_CI_HANDLE_SIZE = 0x84,
    NITRO_CI_HANDLE_ACTIVE = 1,
    NITRO_CI_PATH_CAPACITY = 0x200, NITRO_CI_FILE = 4,
    NITRO_CI_FILE_HANDLE = 0x4c, NITRO_CI_ERROR = 0x50,
    NITRO_CI_POSITION = 0x54, NITRO_CI_SECTOR_SIZE = 0x58,
    NITRO_CI_FILE_SIZE = 0x5c, NITRO_CI_SECTOR_COUNT = 0x60,
    NITRO_CI_UNK_64 = 0x64, NITRO_CI_SECTOR_POSITION = 0x64,
    NITRO_CI_SEEK_START = 0, NITRO_CI_SEEK_CURRENT = 1, NITRO_CI_SEEK_END = 2, NITRO_CI_UNK_68 = 0x68, NITRO_CI_UNK_6C = 0x6c,
    NITRO_CI_HANDLE_INDEX = 0x7c, NITRO_CI_BASE_OFFSET = 0x80,
    NITRO_CI_SECTOR_BYTES = 0x800, NITRO_CI_SECTOR_ALIGNMENT = 32,
 NITRO_CI_READ_STATE = 1, NITRO_CI_REQUEST_STATE = 0x50,
 NITRO_CI_READ_BUFFER = 0x54, NITRO_CI_REQUEST_SECTORS = 0x6c,
 NITRO_CI_REQUEST_BYTES = 0x74, NITRO_CI_MAX_REQUEST_SECTORS = 0x100000,
 NITRO_CI_REQUEST_QUEUED = 1, NITRO_CI_REQUEST_ACTIVE = 2,
 NITRO_CI_READ_COMPLETE = 1, NITRO_CI_READ_PENDING = 2
};

/* ACSV automatic attenuation tracks four players and reverses fades as activity changes. */
/* ACSVHL automatic attenuation controller; the embedded fader owns 0x44 bytes. */
typedef struct AcsvAutoFadeController {
    void *players;
    void *fader;
    u8 faderWork[0x44];
    s32 enabled;
    u8 state;
    u8 padding_51[3];
    s32 downTime;
    s32 upTime;
    s32 depth;
} AcsvAutoFadeController;

enum AcsvAutoFadeConstants {
ACSV_AUTO_FADE_WORK_SIZE = 0x60,
    ACSV_AUTO_FADE_PLAYER_COUNT = 4, ACSV_AUTO_FADE_STATE_OFFSET = 0x50,
    ACSV_AUTO_FADE_TWEEN_WORD = 1, ACSV_AUTO_FADE_DOWN_TIME_WORD = 0x15,
    ACSV_AUTO_FADE_UP_TIME_WORD = 0x16, ACSV_AUTO_FADE_DEPTH_WORD = 0x17,
    ACSV_AUTO_FADE_IDLE = 0, ACSV_AUTO_FADE_DOWN = 1,
    ACSV_AUTO_FADE_HELD = 2, ACSV_AUTO_FADE_UP = 3
};

/* IPC FIFO control bits and receive status codes used by PXI dispatch. */
enum PxiFifoConstant {
    PXI_FIFO_SEND_FULL = 2, PXI_FIFO_RECV_EMPTY = 0x100,
    PXI_FIFO_ERROR = 0x4000, PXI_FIFO_ERROR_ACK = 0xc000,
    PXI_FIFO_RECV_ERROR = -3, PXI_FIFO_NO_DATA = -4,
    PXI_FIFO_ERROR_RESPONSE = 0x20,
    PXI_FIFO_SEND_ERROR = -1, PXI_FIFO_SEND_BUSY = -2
};
/* ARM9 sound command batches are sent to ARM7 through FIFO tag 7. */
enum SoundCommandQueueConstants {
    SOUND_COMMAND_PENDING_HEAD = 2, SOUND_COMMAND_PENDING_TAIL = 3,
    SOUND_COMMAND_SEND_INDEX = 6, SOUND_COMMAND_IN_FLIGHT = 7,
    SOUND_COMMAND_NEXT_TAG = 8, SOUND_COMMAND_QUEUE_LIMIT = 8,
    SOUND_COMMAND_BLOCK = 1, SOUND_COMMAND_IMMEDIATE = 2,
    SOUND_COMMAND_FIFO_TAG = 7, SOUND_COMMAND_POOL_BYTES = 0x1800
};

/* Streaming audio uses planar channel buffers split into callback blocks. */
enum SoundCaptureFadeOffsets {
    SOUND_CAPTURE_ACTIVE = 0,
    SOUND_CAPTURE_RESET_ON_STOP = 4,
    SOUND_CAPTURE_TIMER_CHANNEL_MASK = 0x24,
    SOUND_CAPTURE_VOLUME_FADER = 0x3c,
    SOUND_CAPTURE_STOP_AFTER_FADE = 0x4c,
    SOUND_CAPTURE_LAST_VOLUME = 0x50,
    SOUND_CAPTURE_VOLUME_FRACTION_BITS = 8
};
/* Active sound capture owns channel, capture-unit, and optional alarm reservations. */
typedef struct SoundCaptureState {
    s32 active;
    u32 resetOnStop;
    u32 unk_08;
    void *leftBuffer;
    void *rightBuffer;
    u32 bufferBytes;
    u32 unk_18;
    s32 unk_1c;
    u32 lockedChannelMask;
    void *timerChannelMask;
    s32 captureUnitMask;
    s32 alarmIndex;
} SoundCaptureState;

/* Stream state used when requesting the next planar PCM buffer block. */
typedef struct SoundStreamBufferState {
    u8 unk_00[0x28];
    u32 format;
    u32 flags;
    u32 channelBytes;
    s32 blockCount;
    void (*fillBuffer)(s32, s32, u32 *, u32, u32, u32);
    u32 callbackArgument;
    s32 blockIndex;
    s32 volume;
    u8 unk_48[8];
    s32 channelCount;
    u8 channels[16];
} SoundStreamBufferState;
enum SoundStreamLayout {
    /* Stop and restart callbacks embedded in the PCM stream's two task nodes. */
    SOUND_PCM_STREAM_STOP_CALLBACK = 8, SOUND_PCM_STREAM_STOP_CONTEXT = 0xc,
    SOUND_PCM_STREAM_RESTART_CALLBACK = 0x18, SOUND_PCM_STREAM_RESTART_CONTEXT = 0x1c,
    SOUND_PCM_STREAM_SETUP = 1, SOUND_PCM_STREAM_PLAYING = 2,
    SOUND_STREAM_FORMAT = 0x28, SOUND_STREAM_FLAGS = 0x2c,
    SOUND_STREAM_CHANNEL_BYTES = 0x30, SOUND_STREAM_BLOCK_COUNT = 0x34,
    SOUND_STREAM_CALLBACK = 0x38, SOUND_STREAM_CALLBACK_ARG = 0x3c,
    SOUND_STREAM_BLOCK_INDEX = 0x40, SOUND_STREAM_VOLUME = 0x44,
    SOUND_STREAM_ALARM = 0x48, SOUND_STREAM_CHANNEL_MASK = 0x4c,
    SOUND_STREAM_CHANNEL_COUNT = 0x50, SOUND_STREAM_CHANNELS = 0x54,
    SOUND_STREAM_PCM16 = 1, SOUND_STREAM_BUFFER_ALIGNMENT_SHIFT = 5
};

/* Effect manager owns texture resources, live particle effects, and scheduled spawns. */
enum EffectManagerLayout {
    FX_MANAGER_DRAW_TASK = 0x14, FX_MANAGER_EXTRA_DRAW_TASK = 0x28,
    FX_MANAGER_RESOURCES = 0x3c, FX_MANAGER_EFFECTS = 0x48,
    FX_MANAGER_SCHEDULED = 0x54,
    FX_EFFECT_ATTACHMENT_KIND = 0x20, FX_EFFECT_ATTACHMENT = 0x4c,
    FX_EFFECT_PARTICLES = 0x54,
    FX_EFFECT_BYTES = 0x68, FX_EFFECT_ID = 0x18,
    FX_EFFECT_SPAWN_GROUP = 0x1a, FX_EFFECT_PARAMETER = 0x22,
    FX_EFFECT_PARTICLE_LINK = 0x34,
    FX_EFFECT_DRAW_ENABLED = 0x44, FX_EFFECT_REQUEST_ID = 0x50,
    FX_EFFECT_NEXT = 0x64,
    FX_MANAGER_SPAWN_GROUP = 0x50,
    FX_EFFECT_ACTOR_ID = 0x24, FX_EFFECT_FLAGS = 0x40,
    FX_EFFECT_FACING = 2, FX_EFFECT_CLEAR_FACING = 0xfd,
    FX_ACTOR_UNIT = 0x118, FX_ACTOR_RENDER_RESOURCE = 0x108,
    FX_RENDER_PART_FLAGS = 0x70,
    FX_SCHEDULED_ATTACHMENT_KIND = 0x14, FX_SCHEDULED_ATTACHMENT = 4
};

/* SDAT headers identify the optional symbols, sound metadata, and file allocation table. */
/* Partially loaded wave archives keep zeroed live offsets followed by saved file offsets. */
enum SoundWaveArchiveLoadLayout {
    SOUND_WAVE_ARCHIVE_HEADER_SIZE = 0x3c,
    SOUND_WAVE_ARCHIVE_COUNT = 0x38,
    SOUND_WAVE_ARCHIVE_COUNT_WORD = 14,
    SOUND_WAVE_ARCHIVE_OFFSET_SIZE = 4,
    SOUND_WAVE_ARCHIVE_ALLOCATION_OVERHEAD = 0x5c
};
enum SoundArchiveLayout {
    SOUND_ARCHIVE_HEADER_SIZE = 0x30, SOUND_ARCHIVE_FILE = 0x34,
    SOUND_ARCHIVE_FILE_OPEN = 0x30, SOUND_ARCHIVE_FILE_ID = 0x7c,
    SOUND_ARCHIVE_FILE_ID_INDEX = 0x80, SOUND_ARCHIVE_UNK_84 = 0x84,
    SOUND_ARCHIVE_UNK_88 = 0x88, SOUND_ARCHIVE_UNK_8C = 0x8c,
    SOUND_ARCHIVE_SYMBOL_OFFSET = 0x10, SOUND_ARCHIVE_SYMBOL_SIZE = 0x14,
    SOUND_ARCHIVE_INFO_OFFSET = 0x18, SOUND_ARCHIVE_INFO_SIZE = 0x1c,
    SOUND_ARCHIVE_FAT_OFFSET = 0x20, SOUND_ARCHIVE_FAT_SIZE = 0x24,
    SOUND_ARCHIVE_FAT = 0x90, SOUND_ARCHIVE_SYMBOLS = 0x94,
    SOUND_ARCHIVE_INFO = 0x98, SOUND_ARCHIVE_READ_CHUNK_SIZE = 0x9c,
/* INFO offsets are relative to the start of the INFO block. */
SOUND_ARCHIVE_INFO_SEQUENCE_TABLE = 8,
SOUND_ARCHIVE_INFO_SEQUENCE_ARCHIVE_TABLE = 0xc,
SOUND_ARCHIVE_INFO_BANK_TABLE = 0x10,
SOUND_ARCHIVE_INFO_WAVE_ARCHIVE_TABLE = 0x14,
SOUND_ARCHIVE_INFO_PLAYER_TABLE = 0x18,
    SOUND_ARCHIVE_FAT_COUNT = 8, SOUND_ARCHIVE_FAT_ENTRIES = 12,
    SOUND_ARCHIVE_FAT_ENTRY_SIZE = 16, SOUND_ARCHIVE_FAT_FILE_OFFSET = 0,
    SOUND_ARCHIVE_FAT_FILE_SIZE = 4, SOUND_ARCHIVE_FAT_FILE_ADDRESS = 8
};

/* Palette resources retain their VRAM allocation key and byte address. */
/* Palette proxy locations are indexed by texture, main OBJ, and sub OBJ targets. */
enum PaletteProxyLocation {
    PALETTE_PROXY_LOCATION_FIRST_WORD = 2,
    PALETTE_PROXY_TARGET_COUNT = 3,
    PALETTE_PROXY_LOCATION_INVALID = -1
};
enum PaletteResourceWord {
    PALETTE_RESOURCE_CACHE_FLAG_OFFSET = 0x20,
PALETTE_RESOURCE_VRAM_KEY = 5, PALETTE_RESOURCE_VRAM_ADDRESS = 6,
    PALETTE_RESOURCE_LOADED_ADDRESS = 7,
    PALETTE_DATA_FORMAT = 0, PALETTE_DATA_EXTENDED = 1,
    PALETTE_DATA_SIZE = 2, PALETTE_DATA_PIXELS = 3
};

/* Indexed palette uploads map packed source blocks to destination palette indices. */
enum PaletteUploadConstant {
    PALETTE_FORMAT_16_COLORS = 3, PALETTE_16_COLOR_BYTES = 0x20,
    PALETTE_256_COLOR_BYTES = 0x200,
    PALETTE_TARGET_TEXTURE = 0, PALETTE_TARGET_MAIN_OBJ = 1,
    PALETTE_TARGET_SUB_OBJ = 2
};
enum FileCacheEntryLayout {
    FILE_CACHE_DATA = 8, FILE_CACHE_SIZE_FLAGS = 0xc,
    FILE_CACHE_AGE = 0x10, FILE_CACHE_REFERENCES = 0x14,
    FILE_CACHE_NAME_HASH = 0x16, FILE_CACHE_NAME = 0x18,
    FILE_CACHE_ALLOCATION_BASE = 0x1c,
    FILE_CACHE_RETAINED_REFERENCE_BASE = 10000
};
#define FILE_CACHE_OWNERSHIP_FLAG 0x01000000
#define FILE_CACHE_FLAG_MASK 0xff000000
#define FILE_CACHE_SIZE_MASK 0x00ffffff

/* Party list entries blink their three HUD sprites on a twenty-frame cycle. */
enum PartyHudBlinkLayout {
    PARTY_HUD_BLINK_FLAGS = 0x41, PARTY_HUD_BLINK_TIMER = 0x42,
    PARTY_HUD_BLINK_PERIOD = 20, PARTY_HUD_BLINK_HALF_PERIOD = 10,
    PARTY_HUD_BLINK_ALTERNATE = 4, PARTY_HUD_BLINK_NORMAL = 2
};

/* Three textured strips share a horizontal panel opening animation. */
enum StripPanelAnimationField {
    STRIP_PANEL_SCALE_PERCENT = 0, STRIP_PANEL_REVEAL_X = 1,
    STRIP_PANEL_FRAME = 2, STRIP_PANEL_DURATION = 8,
    STRIP_PANEL_OPEN = 0, STRIP_PANEL_CLOSE = 1,
    STRIP_PANEL_BRIGHTNESS = 3, STRIP_PANEL_HEIGHT = 4,
    STRIP_PANEL_TRANSLATE_Y = 5,
    STRIP_PANEL_TRANSLATE_X = 6, STRIP_PANEL_TEMPLATE_STRIDE = 9,
    STRIP_PANEL_PIECE_COUNT = 3
};

/* Actor animation dispatch selects a backend by actor kind. */
enum ActorAnimationLayout {
    ACTOR_ANIMATION_KIND = 0x8e,
    ACTOR_ANIMATION_STATE = 0x104,
    ACTOR_ANIMATION_CONTROLLER = 0x108,
    ACTOR_ANIMATION_UNIT_ENABLED = 0x70
};

/* Party HUD replacement marker hides the underlying numeric sprites. */
/* Party HUD owns a display group and creates its value widgets once. */
enum PartyHudWidgetLayout {
    PARTY_HUD_SPRITE_GROUP = 8,
    PARTY_HUD_WIDGET_FLAGS = 0x16,
    PARTY_HUD_WIDGETS_CREATED = 1,
    PARTY_HUD_GROUP_KEY = 0,
    PARTY_HUD_GROUP_X = 0xc, PARTY_HUD_GROUP_Y = 0xe,
    PARTY_HUD_VALUE_SPRITE_BASE = 0x2b,
    PARTY_HUD_VALUE_TAG_BASE = 0x77,
    PARTY_HUD_VALUE_COUNT = 4
};

enum PartyHudReplacementLayout {
    PARTY_HUD_REPLACEMENT_SPRITE = 0x60,
    PARTY_HUD_REPLACEMENT_TAG = 0x7e,
    PARTY_HUD_REPLACEMENT_ACTOR_FLAG = 0x1000
};

/* Projectile actions spawn once at an animation marker and retain a sound counter. */
enum ProjectileActionLayout {
    PROJECTILE_ACTION_STATE = 0x128, PROJECTILE_ACTION_SPAWNED = 0x1c,
    PROJECTILE_ACTION_MARKER = 0x30, PROJECTILE_ACTION_EFFECT_ID = 0x34,
    PROJECTILE_ACTION_SOUND_COUNTER = 0xa6
};

/* Save-slot confirmation state and per-slot availability records. */
enum SaveConfirmLayout {
    SAVE_CONFIRM_STATE = 0,
    SAVE_CONFIRM_SLOT_AVAILABLE = 0x710,
    SAVE_CONFIRM_RECORD_STRIDE = 16,
    SAVE_CONFIRM_GAME_SLOT = 0x7f,
    SAVE_CONFIRM_OBJECT_ACTIVE = 0x40,
    SAVE_CONFIRM_WIDGET_VISIBLE = 2,
    SAVE_CONFIRM_STATE_PROMPT = 1,
    SAVE_CONFIRM_STATE_LOADING = 5,
    SAVE_CONFIRM_SELECTION = 0x70a,
    SAVE_CONFIRM_ACTION = 0x70b,
    SAVE_CONFIRM_SECOND_TEXT_TASK = 0xb4,
    SAVE_CONFIRM_THIRD_TEXT_TASK = 0x104,
    SAVE_CONFIRM_STATE_MESSAGE = 7
};

/* Timed camera shake stores signed offsets, amplitudes, delay and duration. */
enum TimedCameraShakeLayout {
    TIMED_SHAKE_OFFSET_X = 0xc, TIMED_SHAKE_OFFSET_Y = 0xe,
    TIMED_SHAKE_AMPLITUDE_X = 0x10, TIMED_SHAKE_AMPLITUDE_Y = 0x12,
    TIMED_SHAKE_FRAME = 0x14, TIMED_SHAKE_DURATION = 0x18
};

/* Random battle targets are cached separately for the two actor lists. */
enum BattleRandomTargetLayout {
    BATTLE_RANDOM_TARGET_LIST_B8 = 1, BATTLE_RANDOM_TARGET_LIST_AC = 2,
    BATTLE_RANDOM_TARGET_CACHE_B8 = 0x38, BATTLE_RANDOM_TARGET_CACHE_AC = 0x3c,
    BATTLE_RANDOM_TARGET_ACTOR_DATA = 0x118
};

/* PCM resampling expands input bytes by eight divided by this rate numerator. */
enum PcmResampleLayout {
    PCM_RING_WRITE_POSITION = 0x1a,
    PCM_RING_QUEUED_BYTES = 0x1c, PCM_RING_FREE_BYTES = 0x1e,
    PCM_REG_IME = 0x04000208,
    PCM_RESAMPLE_RATE = 0x28, PCM_RESAMPLE_RATE_DENOMINATOR = 8,
    PCM_RESAMPLE_CHUNK_BYTES = 0xc00,
    PCM_STATE_FLAGS = 0, PCM_STATE_MEASURE_LEVEL = 4,
    PCM_STATE_MEAN_ABSOLUTE_LEVEL = 0x24
};

/* Eight source-actor to temporary-actor rules drive this preload pass. */
typedef struct ActorPreloadRuleTable { s32 data[16]; } ActorPreloadRuleTable;
enum ActorPreloadRuleLayout {
    ACTOR_PRELOAD_RULE_COUNT = 8, ACTOR_PRELOAD_RULE_ANY = -1,
    ACTOR_PRELOAD_SOURCE_HEAD = 0x70, ACTOR_PRELOAD_RESULT_COUNT = 0x11f,
    ACTOR_PRELOAD_RULE_SOURCE_NEXT = 0x13c
};

/* The event-task expression evaluator keeps its comparison result at byte 0x5c. */
enum { EVENT_EXPRESSION_ACCUMULATOR_WORD = 0x17 };

/* Script expression tokens map punctuation to arithmetic, bitwise and comparison operations. */
enum ScriptOperator {
    SCRIPT_OPERATOR_NONE = 0, SCRIPT_OPERATOR_ADD = 1,
    SCRIPT_OPERATOR_SUBTRACT = 2, SCRIPT_OPERATOR_MULTIPLY = 3,
    SCRIPT_OPERATOR_DIVIDE = 4, SCRIPT_OPERATOR_REMAINDER = 5,
    SCRIPT_OPERATOR_ASSIGN = 6, SCRIPT_OPERATOR_AND = 7,
    SCRIPT_OPERATOR_OR = 8, SCRIPT_OPERATOR_XOR = 9,
    SCRIPT_OPERATOR_COMPLEMENT = 10, SCRIPT_OPERATOR_EQUAL = 11,
    SCRIPT_OPERATOR_NOT_EQUAL = 12, SCRIPT_OPERATOR_GREATER = 13,
    SCRIPT_OPERATOR_GREATER_EQUAL = 14, SCRIPT_OPERATOR_LESS = 15,
    SCRIPT_OPERATOR_LESS_EQUAL = 16
};

/* Material polygon attributes carry the six-bit geometry polygon ID. */
enum MaterialPolygonIdLayout {
    MATERIAL_POLYGON_ATTRIBUTES = 0xc,
    MATERIAL_POLYGON_ID_MASK = 0x3f000000, MATERIAL_POLYGON_ID_SHIFT = 24
};
/* Animation objects map model materials to resource tracks with a validity bit. */
enum MaterialAnimationBindingLayout {
    MATERIAL_ANIM_RESOURCE = 8, MATERIAL_ANIM_EVALUATOR = 0xc,
    MATERIAL_ANIM_OBJECT_SIZE_BIAS = 0x1c, ANIMATION_MODEL_NODE_COUNT = 0x17,
    /* Name-ID archive state: scratch allocation and loaded archive handle. */
    NAME_ID_STATE_SCRATCH = 0x44, NAME_ID_STATE_ARCHIVE = 0x58,
    NAME_ID_SCRATCH_BYTES = 0x1c,
    ANIMATION_CATEGORY_MATERIAL = 'M', ANIMATION_CATEGORY_JOINT = 'J',
    ANIMATION_CATEGORY_VISIBILITY = 'V',
    MATERIAL_ANIM_MATERIAL_COUNT = 0x19, MATERIAL_ANIM_MAP = 0x1a,
    MATERIAL_ANIM_MAP_VALID = 0x100,
    MODEL_MATERIAL_OFFSET = 8, MODEL_MATERIAL_COUNT = 0x18,
    MODEL_MATERIAL_DICT = 4, TEXTURE_PATTERN_ANIM_DICT = 0xc
};

/* Shared UI texture upload state stores source buffers, VRAM keys and draw parameters. */
enum UiTextureUploadLayout {
    UI_UPLOAD_TEXELS = 0, UI_UPLOAD_TEXEL_BYTES = 4,
    UI_UPLOAD_PALETTE = 8, UI_UPLOAD_PALETTE_BYTES = 0xc,
    UI_UPLOAD_TEXTURE_KEY = 0x10, UI_UPLOAD_PALETTE_KEY = 0x14,
    UI_UPLOAD_TEXTURE_PARAM = 0x18, UI_UPLOAD_PALETTE_PARAM = 0x1c,
    UI_UPLOAD_PALETTE_SELECTION = 0x20,
    UI_UPLOAD_TEXTURE_FORMAT = 0x68400000,
    UI_UPLOAD_KEY_ADDRESS_MASK = 0x1fffffff
};

/* Nitro resource dictionaries use 16-byte names and four-byte Patricia nodes. */
/* Texture-pattern animation resources embed their track dictionary at byte twelve. */
enum TexturePatternDictionaryLayout {
    /* Texture-pattern resources store fixed 16-byte texture and palette names. */
TEXTURE_PATTERN_TEXTURE_COUNT = 6, TEXTURE_PATTERN_PALETTE_COUNT = 7,
TEXTURE_PATTERN_TEXTURE_NAMES_OFFSET = 8, TEXTURE_PATTERN_PALETTE_NAMES_OFFSET = 0xa,
TEXTURE_PATTERN_NAME_SIZE_SHIFT = 4,
TEXTURE_PATTERN_TRACK_DICTIONARY = 0xc,
    TEXTURE_PATTERN_TRACK_COUNT = 0xd,
    TEXTURE_PATTERN_TRACK_ENTRY_OFFSET = 0x12
};
enum ResourceDictionaryLayout {
    RESOURCE_DICT_COUNT = 1, RESOURCE_DICT_ENTRY_OFFSET = 6,
    RESOURCE_DICT_ENTRY_HEADER_BYTES = 4, MODEL_NODE_DICT_OFFSET = 0x40,
    MODEL_NODE_MATRIX_INDEX_MASK = 0xf800, MODEL_NODE_MATRIX_INDEX_SHIFT = 11,
    MODEL_NODE_NO_MATRIX = 0x1f, MODEL_RENDER_MODEL_POINTER = 4,
    RESOURCE_DICT_NODES = 8, RESOURCE_DICT_LINEAR_LIMIT = 16,
    RESOURCE_DICT_NAME_BYTES = 16, RESOURCE_DICT_NODE_BYTES = 4
};

/* Fading linked markers use signed offsets, depth and five-bit opacity. */
enum UiMarkerLayout {
    UI_MARKER_X = 0, UI_MARKER_Y = 2, UI_MARKER_VARIANT = 4,
    UI_MARKER_DEPTH = 6, UI_MARKER_ALPHA = 8,
    UI_MARKER_WIDTH = 30, UI_MARKER_HEIGHT = 15, UI_MARKER_TEXTURE = 11
};

/* Battle number glyphs use five texture bands, selected in six-value steps. */
enum BattleNumberGlyphConstants {
    BATTLE_NUMBER_GLYPH_WIDTH = 15, BATTLE_NUMBER_GLYPH_HEIGHT = 16,
    BATTLE_NUMBER_GROWTH_STEP = 3, BATTLE_NUMBER_DEPTH_BASE = 703,
    BATTLE_NUMBER_TEXTURE_0 = 112, BATTLE_NUMBER_TEXTURE_1 = 113,
    BATTLE_NUMBER_TEXTURE_2 = 114, BATTLE_NUMBER_TEXTURE_3 = 115,
    BATTLE_NUMBER_TEXTURE_4 = 116
};

/* Menu dotted paths contain linked points with signed screen coordinates. */
enum UiDottedPathLayout {
    UI_PATH_FIRST_POINT = 4, UI_PATH_END_POINT = 8,
    UI_PATH_NEXT = 0x14, UI_PATH_ALTERNATE_TEXTURE = 0x18,
    UI_PATH_POINT_X = 6, UI_PATH_POINT_Y = 8, UI_PATH_POINT_NEXT = 0x10,
    UI_PATH_FIXED_ONE = 0x1000, UI_PATH_DOT_SPACING = 0x8000,
    UI_PATH_X_OFFSET = 32, UI_PATH_Y_OFFSET = 8
};

/* Party preview setup shares the battle actor creation scratch area. */
enum PartyPreviewLayout {
    PARTY_PREVIEW_SLOT = 0, PARTY_PREVIEW_ACTOR = 4, PARTY_PREVIEW_MODE = 12,
    PARTY_PREVIEW_BASE_Y = 150, PARTY_PREVIEW_SCALE = 700,
    PARTY_PREVIEW_SPAN = 384, PARTY_PREVIEW_X_OFFSET = 64,
    PARTY_PREVIEW_ACTOR_SCALE = 0x64, PARTY_PREVIEW_ACTOR_FLAGS = 0xa1,
    PARTY_PREVIEW_ACTOR_ALPHA = 0x9a, PARTY_PREVIEW_LIST = 0xac
};

/* Battle action advancement selects a homeward move or the next queued action. */
enum BattleActionAdvanceLayout {
    BATTLE_ADVANCE_COUNTDOWN = 0x50, BATTLE_ADVANCE_FLAGS = 0x1e,
    BATTLE_ADVANCE_APPLY_DOT = 0x100, BATTLE_ADVANCE_HOME_Y = 0x20000,
    BATTLE_ADVANCE_SPEED = 0x78, BATTLE_ADVANCE_RETURN_SPEED = 0xaf0,
    BATTLE_ADVANCE_RETURN_STATE = 0x389, BATTLE_ADVANCE_SPECIAL_STATE = 0x390,
    BATTLE_ADVANCE_MOVE_STATE = 0x393
};

/* Dotted menu links skip points within four pixels of either exclusion center. */
enum UiDottedLinkConstants {
    UI_LINK_EXCLUSION_RADIUS = 0x4000,
    UI_LINK_TEXTURE_NORMAL = 24, UI_LINK_TEXTURE_ALTERNATE = 25,
    UI_QUAD_EXTRA_HALFWORD = 10
};

/* Enemy setup CSV selection uses up to twenty percentage-weighted entries. */
enum EnemySetupSelectionConstants {
    ENEMY_SETUP_PATH_BYTES = 64, ENEMY_SETUP_WEIGHT_COUNT = 20,
    ENEMY_SETUP_MAX_INDEX = 19, ENEMY_SETUP_PERCENT_TOTAL = 100,
    ENEMY_SETUP_SEARCH_LIMIT = 512, ENEMY_SETUP_SEARCH_DONE = 513,
    ENEMY_SETUP_FALLBACK_ROLL = 10
};

/* Signed 16-bit PCM saturation limits used after crossfading samples. */
enum Pcm16Limits { PCM16_MAX = 0x7fff, PCM16_MIN = -0x8000 };

/* Four signed corner directions drive the pulsing quad's fixed-point dimensions. */
typedef struct FxPulseDirection { u8 x, y; } FxPulseDirection;
typedef struct FxPulseDirections { FxPulseDirection values[4]; } FxPulseDirections;
typedef struct FxPulseParticle {
    s32 x, y, z;
    u8 unk_0c[4];
    s16 scaleX, scaleY;
    s32 fxScaleX, fxScaleY;
    u8 unk_1c[0xa];
    u8 alpha;
    u8 unk_27[9];
    s32 active;
} FxPulseParticle;
typedef struct FxPulseEffect {
    s32 x, y;
    u8 unk_08[0x28];
    u16 timer, timer2, state;
    u8 unk_36[0x12];
    s32 finished;
} FxPulseEffect;
/* Source actor IDs map to temporary actor IDs; only the first 141 pairs are scanned. */
typedef struct ActorPreloadIdTable { s32 data[286]; } ActorPreloadIdTable;
enum ActorPreloadLayout {
    ACTOR_PRELOAD_MAPPING_COUNT = 0x8d, ACTOR_PRELOAD_PAIR_WORDS = 2,
    ACTOR_PRELOAD_MANAGER_BYTES = 0x10, ACTOR_PRELOAD_ITEM_BYTES = 0xc,
    ACTOR_PRELOAD_LIST = 4, ACTOR_PRELOAD_ITEM_NEXT = 8,
    ACTOR_PRELOAD_SOURCE_ID = 0x8e, ACTOR_PRELOAD_SOURCE_NEXT = 0x174,
    ACTOR_PRELOAD_SOURCE_LIST = 0xb8, ACTOR_PRELOAD_COUNT = 0x11d
};

/* Inclusive X/Z entry rectangles link field event or entry-script triggers. */
enum FieldEntryTriggerLayout {
    FIELD_ENTRY_MIN_X = 0, FIELD_ENTRY_MIN_Z = 4,
    FIELD_ENTRY_MAX_X = 8, FIELD_ENTRY_MAX_Z = 12,
    FIELD_ENTRY_EVENT_GROUP = 0x10, FIELD_ENTRY_SCRIPT_ID = 0x12,
    FIELD_ENTRY_NEXT = 0x18, FIELD_ENTRY_LIST = 0xac,
    FIELD_ENTRY_PLAYER_FLAGS = 0xac, FIELD_ENTRY_DISABLED = 0x400,
    FIELD_ENTRY_SCRIPT_STATE = 0x1c1
};

/* Persistent inventory entries begin with the owned quantity; remaining bytes are unknown. */
enum SavedInventoryLayout {
    SAVED_INVENTORY_ITEMS = 0x978, SAVED_INVENTORY_EQUIPMENT = 0xd00,
    SAVED_INVENTORY_ACCESSORIES = 0x11b0, SAVED_INVENTORY_SPECIAL_ITEMS = 0x1340,
    SAVED_INVENTORY_ITEM_STRIDE = 3, SAVED_INVENTORY_ACCESSORY_STRIDE = 4,
    SAVED_INVENTORY_ITEMS_LAST_ID = 271,
    SAVED_INVENTORY_EQUIPMENT_FIRST_ID = 301, SAVED_INVENTORY_EQUIPMENT_LAST_ID = 620,
    SAVED_INVENTORY_ACCESSORY_FIRST_ID = 701, SAVED_INVENTORY_ACCESSORY_LAST_ID = 798,
    SAVED_INVENTORY_SPECIAL_FIRST_ID = 801, SAVED_INVENTORY_SPECIAL_LAST_ID = 900
};
/* Inventory CSV records retain unidentified columns at their byte offsets. */
enum InventoryCsvLayout {
    INVENTORY_CSV_CATEGORY = 1,
    INVENTORY_CSV_RESET_HALFWORD = 56, INVENTORY_CSV_RESET_BYTE = 58,
    CSV_BUFFER_WORD = 0, CSV_CURSOR_WORD = 2
};

/* Battle actor pulse sequence fields in the battle context. */
enum BattleActorPulseLayout {
    BATTLE_PULSE_FLAGS = 0x112, BATTLE_PULSE_TIMER = 0x114,
    BATTLE_PULSE_ACTOR_ID = 0x116, BATTLE_PULSE_MOVE_TIMER = 0x118,
    BATTLE_PULSE_INITIALIZED = 1, BATTLE_PULSE_DECREASING = 2,
    BATTLE_PULSE_ACTOR_OFFSET_70 = 0x70,
    BATTLE_PULSE_ACTOR_FLAG = 0x80
};
enum FxPulseConstants {
    FX_PULSE_PARTS = 4, FX_PULSE_ALPHA = 24,
    FX_PULSE_DURATION = 0x40, FX_PULSE_Y_STEP = 0x18000,
    FX_PULSE_BASE_SIZE = 0x2d000
};

/* IEEE-754 binary64 high-word fields and the math library domain error code. */
enum DoubleWordConstants {
    DOUBLE_HIGH_MIN_NORMAL = 0x00100000,
    DOUBLE_HIGH_ABS_MASK = 0x7fffffff,
    DOUBLE_HIGH_INFINITY = 0x7ff00000,
    DOUBLE_HIGH_FRACTION_MASK = 0x000fffff,
    DOUBLE_EXPONENT_BIAS = 1023, DOUBLE_EXPONENT_SHIFT = 20,
    DOUBLE_HIGH_SIGN_FRACTION_MASK = 0x800fffff,
    DOUBLE_HIGH_HALF = 0x3fe00000,
    DOUBLE_FREXP_EXPONENT_BIAS = 1022, DOUBLE_SUBNORMAL_SCALE_SHIFT = 54,
    MATH_DOMAIN_ERROR = 33
};

/* Linked actor parts share bit 12 of the actor flags; its rendering meaning is unknown. */
enum ActorLinkedPartFlags {
    ACTOR_FLAGS_OFFSET = 0x80,
    ACTOR_LINKED_PART_KIND = 0x8e,
    ACTOR_FLAG_1000 = 0x1000
};

/* Texture bundle blocks have 256-byte headers and payloads padded to 64 bytes. */
enum TextureBundleLayout {
    TEXTURE_BUNDLE_HEADER_BYTES = 256, TEXTURE_BUNDLE_SIZE_OFFSET = 252,
    TEXTURE_BUNDLE_ALIGNMENT = 64, TEXTURE_BUNDLE_ALIGNMENT_MASK = 63,
    TEXTURE_BUNDLE_SPEC_BYTES = 20, TEXTURE_BUNDLE_RECORD_BYTES = 28,
    TEXTURE_BUNDLE_PALETTE_RECORD = 8,
    TEXTURE_BUNDLE_WIDTH_OFFSET = 16, TEXTURE_BUNDLE_HEIGHT_OFFSET = 20,
    TEXTURE_BUNDLE_FORMAT_OFFSET = 24,
    TEXTURE_BUNDLE_EXTERNAL_FIRST = 134, TEXTURE_BUNDLE_EXTERNAL_RANGE = 2
};

/* Shared menu owns three node lists, twelve text rows, and ten message resources. */
/* Shared menu prefix used while displaying party tricks. */
typedef struct PartyTrickMenuResourcePrefix {
    u8 pad[0x44];
    void *field_44; /* 0x2c-byte transient screen state. */
    void *field_48; /* trickname text resource handle. */
    void *field_4c; /* trickexplain text resource handle. */
    u8 pad2[8];
    void *field_58; /* name_id text resource handle. */
} PartyTrickMenuResourcePrefix;

enum MenuOwnedResources {
    MENU_OWNED_LIST_5F0 = 0x5f0, MENU_OWNED_LIST_5FC = 0x5fc,
    MENU_OWNED_LIST_608 = 0x608,
    MENU_OWNED_NODE_NEXT_30 = 0x30, MENU_OWNED_NODE_NEXT_0C = 0xc,
    MENU_OWNED_TEXT_COUNT = 12, MENU_OWNED_TEXT_STRIDE = 0x50,
    MENU_OWNED_TEXT_WIDGETS = 0x70, MENU_OWNED_TEXT_PRINTERS = 0x74,
    MENU_OWNED_MESSAGE_COUNT = 10, MENU_OWNED_MESSAGES = 0x48,
    MENU_OWNED_WIDGET_DESTROY = 0xc,
    MENU_OWNED_UPDATE_TASK = 0x14, MENU_OWNED_RENDER_TASK = 0x28
};

/* Word indices in character resources and their texture/image proxy. */
enum CharacterUploadLayout {
    CHARACTER_UPLOAD_TEXTURE = 0, CHARACTER_UPLOAD_MAIN_OBJ = 1,
    CHARACTER_UPLOAD_PATH_SIZE = 256,
    CHARACTER_RESOURCE_MAPPING = 2, CHARACTER_RESOURCE_BYTES = 4,
    CHARACTER_RESOURCE_DATA = 5,
    CHARACTER_PROXY_WIDTH = 3, CHARACTER_PROXY_HEIGHT = 4,
    CHARACTER_PROXY_FORMAT = 5, CHARACTER_PROXY_MAPPING = 7,
    CHARACTER_PROXY_TEXTURE_KEY = 9, CHARACTER_PROXY_TEXTURE_ADDRESS = 10,
    CHARACTER_PROXY_TEXTURE_PARAMS = 11
};

/* Scrollbar state in the shared menu context; bit 1 selects pressed graphics. */
enum MenuScrollbarLayout {
    MENU_SCROLL_ITEM_COUNT = 0x50d4, MENU_SCROLL_THUMB_HEIGHT = 0x50d8,
    MENU_SCROLL_THUMB_Y = 0x50da, MENU_SCROLL_UP_FLAGS = 0x5300,
    MENU_SCROLL_DOWN_FLAGS = 0x5334, MENU_SCROLL_THUMB_FLAGS = 0x5368,
    MENU_SCROLL_PRESSED = 2, MENU_SCROLL_THUMB_TEXTURE = 0x35,
    MENU_SCROLL_THUMB_PRESSED_TEXTURE = 0x36,
    MENU_SCROLL_ARROW_TEXTURE = 0x37, MENU_SCROLL_ARROW_PRESSED_TEXTURE = 0x38
};

/* Script literals use prefixes for fixed point, degrees, hex, and centered coordinates. */
enum ScriptLiteralConstants {
    SCRIPT_LITERAL_BUFFER_SIZE = 64, SCRIPT_LITERAL_SHIFT_COUNT = 63,
    SCRIPT_LITERAL_DEGREES_PER_TURN = 360,
    SCRIPT_VALUE_MAP_COORDINATE = 0, SCRIPT_VALUE_ANGLE_DEGREES = 1,
    SCRIPT_LITERAL_COORDINATE_MODE_OFFSET = 0x146,
    SCRIPT_LITERAL_SCREEN_COORDINATES = 2
};

/* Three nine-halfword rectangle templates form a full-height menu panel. */
typedef struct MenuPanelRectTable { s16 data[27]; } MenuPanelRectTable;
/* Seven animated field-menu panels store texture bounds and 20.12 screen positions. */
enum FieldMenuPanelLayout {
    FIELD_MENU_PANELS = 0x3b0, FIELD_MENU_PANEL_COUNT = 7,
    FIELD_MENU_PANEL_BYTES = 0xa4, FIELD_MENU_PANEL_TEXTURE = 8,
    FIELD_MENU_PANEL_U = 0x94, FIELD_MENU_PANEL_V = 0x96,
    FIELD_MENU_PANEL_U_END = 0x98, FIELD_MENU_PANEL_V_END = 0x9a,
    FIELD_MENU_PANEL_X = 0x9c, FIELD_MENU_PANEL_Y = 0xa0
};
enum MenuPanelDrawConstants {
    MENU_PANEL_FLIPPED = 0, MENU_PANEL_NORMAL = 1,
    MENU_PANEL_RECT_COUNT = 3, MENU_PANEL_RECT_WORDS = 9,
    MENU_PANEL_TEXTURE = 4,
    MENU_PANEL_POLYGON_REGISTER = 0x040004a4,
    MENU_PANEL_POLYGON_ATTRIBUTES = 0x1f00c0,
    MENU_PANEL_COLOR_REGISTER = 0x04000480,
    MENU_RECT_U = 1, MENU_RECT_V = 2,
    MENU_RECT_U_SIZE = 3, MENU_RECT_V_SIZE = 4,
    MENU_RECT_X = 5, MENU_RECT_Y = 6, MENU_RECT_Z = 7,
    MENU_RECT_WIDTH = 8, MENU_RECT_HEIGHT = 9
};

/* Touch calibration stores offsets and raw-coordinate increments per screen pixel. */
/* Prompt font atlas uses 13-pixel cells arranged in nine columns. */
/* Particle archive records have a 256-byte header and 64-byte-aligned payloads. */
/* Spatial grid cells collect object flags and links to overlapping objects. */
/* Timed screen sequence words and phases; a key press requests the short exit path. */
enum TimedScreenSequence {
    TIMED_SCREEN_PHASE = 0, TIMED_SCREEN_FRAME = 1,
    TIMED_SCREEN_SKIPPED = 2, TIMED_SCREEN_EXIT_FRAME = 3,
    TIMED_SCREEN_WAIT = 0, TIMED_SCREEN_REQUEST_EXIT = 50,
    TIMED_SCREEN_WAIT_EXIT = 51, TIMED_SCREEN_FADE = 100,
    TIMED_SCREEN_WAIT_FADE = 101, TIMED_SCREEN_HOLD = 102,
    TIMED_SCREEN_DONE = 104
};
/* Active actor/effect nodes accumulate pairwise depth ranks for display ordering. */
typedef struct BattleDepthRankNode {
    u8 unk00[4];
    struct BattleDepthRankNode *next;
    s32 depth;
    u8 rank;
    u8 unk0d[3];
    void *object;
} BattleDepthRankNode;

enum ObjectGridLayout {
    OBJECT_GRID_ROWS = 12, OBJECT_GRID_COLUMNS = 11,
    OBJECT_GRID_CELLS = 0x1b4, OBJECT_GRID_ROW_STRIDE = 0x160,
    OBJECT_GRID_CELL_SIZE = 0x20, OBJECT_GRID_CELL_FLAGS = 0x18,
    OBJECT_GRID_VISIBLE_CELLS = 0x1234,
    OBJECT_GRID_VIEW_X = 0xfc, OBJECT_GRID_VIEW_Y = 0x100,
    OBJECT_GRID_VIEW_HALF_WIDTH = 128, OBJECT_GRID_VIEW_HALF_HEIGHT = 96,
    OBJECT_GRID_TILE_PIXELS = 32, OBJECT_GRID_CLIP_LEFT = -50,
    OBJECT_GRID_CLIP_RIGHT = 306, OBJECT_GRID_CLIP_BOTTOM = 192,
    OBJECT_GRID_OBJECTS = 0x124, OBJECT_GRID_PENDING_CELLS = 0x13c8,
    OBJECT_GRID_OBJECT_NEXT = 0xa4,
    OBJECT_GRID_CELL_ROW = 0x1a, OBJECT_GRID_CELL_COLUMN = 0x1c,
    OBJECT_GRID_DEBUG_FLAGS = 0x13c4, OBJECT_GRID_DEBUG_DRAW_CELLS = 1
};
enum ParticleArchiveConstants {
    PARTICLE_ARCHIVE_HEADER_SIZE = 256, PARTICLE_ARCHIVE_SIZE_OFFSET = 252,
    PARTICLE_TEXTURE_SPEC_SIZE = 20, PARTICLE_TEXTURE_RECORD_SIZE = 28,
    PARTICLE_TEXTURE_NODE_SIZE = 16
};
enum PromptFontConstants {
    PROMPT_FONT_CELL_SIZE = 13, PROMPT_FONT_COLUMNS = 9,
    PROMPT_FONT_LOWERCASE_Y = 39, PROMPT_FONT_DIGITS_Y = 78,
    PROMPT_FONT_COLOR_REGISTER = 0x04000480,
    PROMPT_FONT_WHITE = 0x7fff, PROMPT_FONT_ACCENT = 0x4b7f
};
/* Battle trick combo CSV rows occupy twelve payload bytes plus intrusive links. */
/* Scene model instances reference loaded resources and retain their spawn position. */
enum SceneModelInstanceLayout {
    SCENE_MODEL_RESOURCE_LIST = 0x64, SCENE_MODEL_INSTANCE_LIST = 0x70,
    /* CSV scratch words follow the manager pointer in global storage. */
    SCENE_MODEL_CSV_MODEL_PATH_WORD = 1, SCENE_MODEL_CSV_TEXTURE_PATH_WORD = 2,
    SCENE_MODEL_CSV_ANIMATION_A_WORD = 3, SCENE_MODEL_CSV_ANIMATION_B_WORD = 4,
    SCENE_MODEL_CSV_SCALE_WORD = 7,
    SCENE_MODEL_RESOURCE_PATH_BYTES = 50, SCENE_MODEL_NODE_RESOURCE_ID = 0x10,
    SCENE_MODEL_RESOURCE_ID = 0x1b8, SCENE_MODEL_RESOURCE_NEXT = 0x4c,
    SCENE_MODEL_INSTANCE_BYTES = 0x58, SCENE_MODEL_INSTANCE_POSITION = 4,
    SCENE_MODEL_INSTANCE_ID = 0x2c,
    SCENE_MODEL_RESOURCE_FIELD_FC = 0xfc, SCENE_MODEL_RESOURCE_FIELD_100 = 0x100,
    SCENE_MODEL_INSTANCE_FIELD_18 = 0x18, SCENE_MODEL_INSTANCE_FIELD_1C = 0x1c,
    SCENE_MODEL_INSTANCE_RESOURCE_MIN_EXCLUSIVE = 10000,
    SCENE_MODEL_LAST_RESOURCE_INSTANCE_MAX_EXCLUSIVE = 11009,
    SCENE_MODEL_INSTANCE_RESOURCE_MAX_EXCLUSIVE = 10999
};
enum BattleTrickComboConstants {
    BATTLE_TRICK_COMBO_PATH_BYTES = 64, BATTLE_TRICK_COMBO_ENTRY_BYTES = 20,
    BATTLE_TRICK_COMBO_FIELD_00 = 0, BATTLE_TRICK_COMBO_FIELD_02 = 2,
    BATTLE_TRICK_COMBO_FIELD_04 = 4, BATTLE_TRICK_COMBO_FIELD_06 = 6,
    BATTLE_TRICK_COMBO_FIELD_08 = 8, BATTLE_TRICK_COMBO_FIELD_0A = 10
};
enum TouchCalibrationConstants {
    TP_CALIBRATE_X_ORIGIN = 0, TP_CALIBRATE_Y_ORIGIN = 1,
    TP_CALIBRATE_X_DOT_SIZE = 2, TP_CALIBRATE_Y_DOT_SIZE = 3,
    TP_RAW_COORD_LIMIT = 0x1000, TP_SCREEN_WIDTH = 256, TP_SCREEN_HEIGHT = 192,
    TP_DIV_CONTROL = 0x04000280, TP_DIV_NUMERATOR = 0x04000290,
    TP_DIV_DENOMINATOR = 0x04000298, TP_DIV_QUOTIENT = 0x040002a0,
    TP_DIV_BUSY = 0x8000
};

/* ACSV work-size parameters; unidentified words retain their byte offsets. */
typedef struct AcsvWorkSizeConfig {
    s32 unk_00;
    s32 channelCount;
    s32 unk_08;
    s32 unk_0c;
    s32 unk_10;
    s32 unk_14;
    s32 doubleWorkArea;
    s32 separateDecoderWork;
    s32 unk_20;
    s32 unk_24;
} AcsvWorkSizeConfig;
enum AcsvWorkSizeConstants {
    ACSV_PLAYER_WORK_SIZE = 0xe4, ACSV_SECTOR_SIZE = 2048,
    ACSV_CHANNEL_WORK_SIZE = 0x1460, ACSV_ALIGNMENT_ALLOWANCE = 0x100
};

/* New-game initialization clears eight party records and the field-state words. */
enum NewGameSaveConstants {
    NEW_GAME_PARTY_COUNT = 8, NEW_GAME_SKILL_COUNT = 30,
    NEW_GAME_MANA_SKILL_COUNT = 15, NEW_GAME_CLEARED_FIELD_WORDS = 46,
    NEW_GAME_SKILLS_OFFSET = 0x4e, NEW_GAME_MANA_SKILLS_OFFSET = 0x6c,
    NEW_GAME_FIELD_WORDS_OFFSET = 0x14f4
};

/* Battle command selection stores a copy of the chosen twenty-byte list entry. */
typedef struct BattleCommandSelectionEntry { u32 words[5]; } BattleCommandSelectionEntry;
enum BattleCommandSelectionOffset {
    BATTLE_COMMAND_STATE = 0x40, BATTLE_COMMAND_WIDGETS = 0x4c,
    BATTLE_COMMAND_VISIBLE_ROW = 0x99, BATTLE_COMMAND_SCROLL_ROW = 0x9a,
    BATTLE_COMMAND_SELECTED_INDEX = 0x9c, BATTLE_COMMAND_SELECTED_ENTRY = 0xa0
};

/* Text panels combine a texture, message resource, print task, and text cursor. */
enum BattleTextPanelConstants {
    BATTLE_TEXT_PANEL_COUNT = 3, BATTLE_TEXT_TEXTURE_DESTROY_CALLBACK = 0xc
};
typedef struct BattleTextPanelTexture {
    u8 unk_00[0x44];
    s32 x, y, depth;
} BattleTextPanelTexture;
typedef struct BattleTextPanels {
    BattleTextPanelTexture *textures[3];
    void *messages[3];
    u8 printTasks[3][0x34];
    u8 textCursors[3][0x18];
    s32 messageIds[3];
    u8 unk_108[0xc];
} BattleTextPanels;

/* LCD power transitions use the shared VBlank counter to enforce settling time. */
enum LcdPowerConstants {
    LCD_POWER_OFF = 0, LCD_POWER_ON = 1,
    LCD_POWER_REGISTER = 0x04000304, SYSTEM_VBLANK_COUNTER = 0x02fffc3c,
    LCD_POWER_LAST_OFF_FRAME = 1, LCD_POWER_TRANSITION_FRAME = 2,
    LCD_POWER_ON_COMMAND_VALUE = 5, LCD_POWER_RETRY_DELAY = 0x51d23
};

/* VRAM bank masks use bits A-I; allocation slots retain masks by graphics role. */
/* Sound command lists awaiting ARM7 completion are recycled through a nine-slot ring. */
enum SoundCommandQueueSlot {
    SOUND_COMMAND_FREE_HEAD = 0, SOUND_COMMAND_COMPLETED_COUNT = 1,
    SOUND_COMMAND_FREE_TAIL = 4, SOUND_COMMAND_RECLAIM_INDEX = 5,
    SOUND_COMMAND_PENDING_COUNT = 7,
    SOUND_COMMAND_RING_LAST = 8, SOUND_COMMAND_WAIT = 1
};
enum VramAllocationSlot {
    VRAM_ALLOCATION_LCDC = 0,
    VRAM_ALLOCATION_MAIN_BG = 1,
    VRAM_ALLOCATION_MAIN_OBJ = 2,
    VRAM_ALLOCATION_TEXTURE = 4,
    VRAM_ALLOCATION_TEXTURE_PALETTE = 5,
    VRAM_ALLOCATION_MAIN_BG_EXT_PALETTE = 7
};
enum VramControl {
    VRAM_CONTROL_A = 0x04000240, VRAM_CONTROL_B = 0x04000241,
    VRAM_CONTROL_C = 0x04000242, VRAM_CONTROL_D = 0x04000243,
    VRAM_CONTROL_E = 0x04000244, VRAM_CONTROL_F = 0x04000245,
    VRAM_CONTROL_G = 0x04000246, VRAM_CONTROL_H = 0x04000248,
    VRAM_CONTROL_I = 0x04000249,
    VRAM_ENABLED_LCDC = 0x80,
    VRAM_TEXTURE_SLOT_0 = 0x83, VRAM_TEXTURE_SLOT_1 = 0x8b,
    VRAM_TEXTURE_SLOT_2 = 0x93, VRAM_TEXTURE_SLOT_3 = 0x9b,
    GX_DISPLAY_3D_CONTROL = 0x04000060,
    GX_TEXTURE_DISABLE_MASK = 0xcffe, GX_TEXTURE_OFFSET_MASK = 0x3000,
    GX_TEXTURE_ENABLE = 1,
    VRAM_MAIN_BG_OFFSET_0 = 0x81, VRAM_MAIN_BG_OFFSET_1 = 0x89,
    VRAM_MAIN_BG_OFFSET_2 = 0x91, VRAM_MAIN_BG_OFFSET_3 = 0x99
};

/* Unpacked character graphics and the proxy recording their VRAM locations.
 * Texture dimensions use log2(size / 8); OBJ dimensions retain the resource values. */
typedef struct CharacterGraphicsResource {
    u16 width, height;
    u32 format, type, unkC, size;
    void *data;
} CharacterGraphicsResource;
typedef struct CharacterImageProxy {
    u32 vramOffsets[3];
    u32 height, width, format, zero, one, type;
} CharacterImageProxy;

/* Character graphics may reside in texture VRAM or either engine's OBJ VRAM. */
enum CharacterGraphicsTarget {
    CHARACTER_GRAPHICS_TEXTURE = 0,
    CHARACTER_GRAPHICS_MAIN_OBJ = 1,
    CHARACTER_GRAPHICS_SUB_OBJ = 2
};

/* Auxiliary battle statuses retain unidentified per-status halfword values. */
enum BattleAuxStatusLayout {
    BATTLE_AUX_ACTOR_DATA = 0x118, BATTLE_AUX_STATUS_LIST = 0x60,
    BATTLE_AUX_STATUS_FLAGS = 0x90,
    BATTLE_AUX_STATUS_AB_VALUE_0 = 0x94, BATTLE_AUX_STATUS_AB_VALUE_1 = 0x96,
    BATTLE_AUX_STATUS_AC_VALUE_0 = 0x98, BATTLE_AUX_STATUS_AC_VALUE_1 = 0x9a,
    BATTLE_AUX_STATUS_AF_VALUE = 0x9c
};

/* ACSSND slot-fader completion polling. */
enum AcsSoundPollLayout {
    ACS_SOUND_SLOTS = 0x18, ACS_SOUND_SLOT_BYTES = 12,
    ACS_SOUND_SLOT_COUNT = 0xa8, ACS_SOUND_POLL_ACTIVE = 0xac,
    ACS_SOUND_EVENT_CALLBACK = 0xe0, ACS_SOUND_FINISHED_EVENT = 6,
    ACS_SOUND_PLAYER_FINISHED = 3,
    ACS_SOUND_APPLY_VOLUME_TO_ALL_SLOTS = 0xd0
};

/* Field HUD numbers preserve placement and digit style when their value changes. */
/* Equipment menu's separately allocated working state. */
enum EquipmentMenuWorkLayout {
    EQUIPMENT_MENU_WORK = 0x44,
    EQUIPMENT_MENU_WORK_SIZE = 0x38,
    EQUIPMENT_MENU_WORK_UNK_02 = 2
};

enum FieldHudNumberLayout {
    FIELD_HUD_NUMBER_ID = 0, FIELD_HUD_NUMBER_X = 8, FIELD_HUD_NUMBER_Y = 0xa,
    FIELD_HUD_NUMBER_DEPTH = 0xc, FIELD_HUD_NUMBER_SPACING = 0xe,
    FIELD_HUD_NUMBER_BASE_GLYPH = 0x10, FIELD_HUD_NUMBER_RIGHT_ALIGNED = 0x12,
    FIELD_HUD_NUMBER_DIGITS = 0x14, FIELD_HUD_NUMBER_NEXT = 0x24,
    FIELD_HUD_DIGIT_SPRITE = 4, FIELD_HUD_DIGIT_NEXT = 0xc
};

/* Deferred battle effects retain their source, target data and hit parameters. */
enum BattleDeferredEffectLayout {
    BATTLE_DEFERRED_EFFECT_SIZE = 0x20,
    BATTLE_DEFERRED_EFFECT_LIST_BYTES = 0x0c,
    BATTLE_DEFERRED_EFFECT_LINK_OFFSET = 0x14,
    BATTLE_DEFERRED_EFFECT_ACTOR = 0,
    BATTLE_DEFERRED_EFFECT_SOURCE = 4,
    BATTLE_DEFERRED_EFFECT_TARGET = 8,
    BATTLE_DEFERRED_EFFECT_ACTION = 0xc,
    BATTLE_DEFERRED_EFFECT_TARGET_NODE = 0x10,
    BATTLE_DEFERRED_EFFECT_MODE = 0x1c,
    BATTLE_DEFERRED_EFFECT_SPECIAL_HIT = 0x1d
};

/* Battle trick container embeds an intrusive list whose links are in each trick record. */
enum BattleTrickContainerLayout {
    BATTLE_TRICK_CONTAINER_BYTES = 0x10,
    BATTLE_TRICK_CONTAINER_LIST = 4,
    BATTLE_TRICK_NODE_LINK_OFFSET = 0x30
};

/* Menu state 12 waits three update ticks before entering the requested state. */
enum MenuDelayedTransitionLayout {
    MENU_DELAYED_TRANSITION_STATE = 12,
    MENU_DELAYED_NEXT_STATE = 0x1a6,
    MENU_DELAYED_FRAME_COUNT = 0x1a8
};

/* Sprite groups own a list of screen-space quads, each with pixel bounds. */
enum UiSpriteGroupQuadLayout {
    UI_SPRITE_GROUP_BYTES = 0x2c,
    UI_GROUP_QUAD_LINK_OFFSET = 0x4c,
    UI_SPRITE_GROUP_QUADS = 0x20,
    UI_SPRITE_GROUP_REGISTRY = 0x90,
    UI_GROUP_QUAD_X = 8, UI_GROUP_QUAD_Y = 0xc,
    UI_GROUP_QUAD_WIDTH = 0x40, UI_GROUP_QUAD_HEIGHT = 0x42,
    UI_GROUP_QUAD_NEXT = 0x50,
    UI_GROUP_QUAD_SPRITE = 0, UI_GROUP_QUAD_ID = 0x48,
    UI_SPRITE_ATTRIBUTES = 0, UI_SPRITE_ATTRIBUTE_2 = 4,
    UI_SPRITE_OBJECT_MODE = 8, UI_SPRITE_PALETTE = 0x14,
    UI_SPRITE_OBJECT_MODE_SHIFT = 10, UI_SPRITE_OBJECT_MODE_MASK = 0xc00,
    UI_SPRITE_PALETTE_SHIFT = 12, UI_SPRITE_PALETTE_MASK = 0xf000,
    UI_GROUP_SCREEN_WIDTH = 256, UI_GROUP_SCREEN_HEIGHT = 192
};

/* Action overlays attach tagged sprites to the UI entry's sprite group. */
enum ActionOverlayLayout {
    ACTION_OVERLAY_GROUP = 8, ACTION_OVERLAY_FLAGS = 0x16,
    ACTION_OVERLAY_SLOT = 0x18, ACTION_OVERLAY_CREATED = 1,
    ACTION_OVERLAY_SPECIAL = 4, ACTION_OVERLAY_VALUE = 32,
    UI_SPRITE_GROUP_X = 12, UI_SPRITE_GROUP_Y = 14,
    ACTION_OVERLAY_VALUE_TAG = 7, ACTION_OVERLAY_DIGIT_TAG = 0x77,
    ACTION_OVERLAY_DIGIT_COUNT = 4
};

/* Backup-message scene owns four text lines, each with a texture and text task. */
enum BackupMessageLayout {
    BACKUP_MESSAGE_STATE_SIZE = 0x188,
    BACKUP_MESSAGE_LINE_COUNT = 4,
    BACKUP_MESSAGE_LINE_STRIDE = 0x50,
    BACKUP_MESSAGE_TEXT_WIDTH = 240,
    BACKUP_MESSAGE_TEXT_HEIGHT = 16,
    BACKUP_MESSAGE_SHOW = 1,
    BACKUP_MESSAGE_LINE_TEXTURE = 0x44,
    BACKUP_MESSAGE_TEXT_Z = 0x67,
 BACKUP_MESSAGE_TEXT_BANK = 0x40,
 BACKUP_MESSAGE_LINE_TASK = 0x48,
 BACKUP_MESSAGE_LINE_READER = 0x7c,
 BACKUP_MESSAGE_DEPTH_BIAS = 101,
 TEXT_RENDERER_X = 0x44, TEXT_RENDERER_Y = 0x48, TEXT_RENDERER_Z = 0x4c,
 TEXT_ALIGN_CENTER = 1, TEXT_ALIGN_RIGHT = 2
};

/* Renderer core records retain the selected surface and cached VRAM bases. */
/* Word indices in the lid-monitor callback registration block. */
enum LidMonitorLayout {
    LID_SHARED_KEY_STATE = 0x02ffffa8, LID_CLOSED_MASK = 0x8000,
    LID_CLOSED_SHIFT = 15, LID_SLEEP_WAKE_TRIGGERS = 0xc,
    LID_MONITOR_STATE = 0, LID_MONITOR_LCD_DISABLED = 2, LID_MONITOR_CALLBACK_0 = 3,
    LID_MONITOR_CALLBACK_0_ARGUMENT = 4, LID_MONITOR_CALLBACK_1 = 7,
    LID_MONITOR_CALLBACK_1_ARGUMENT = 8, LID_MONITOR_UPDATE = 11,
    LID_MONITOR_PRIORITY = 12, LID_MONITOR_UPDATE_PRIORITY = 9999
};
/* Cell renderer initialization defaults and packed flip flags. */
enum CellRendererCoreConstants {
    CELL_RENDERER_CORE_SIZE = 0x70,
    CELL_RENDERER_SURFACE = 0, CELL_RENDERER_TARGET = 4,
    CELL_RENDERER_FLIP_FLAGS = 0x24, CELL_RENDERER_AFFINE_MODE = 0x28,
    CELL_RENDERER_TARGET_UNSET = 2,
    CELL_RENDERER_FLIP_X = 1, CELL_RENDERER_FLIP_Y = 2
};
enum RendererCoreLayout {
    RENDERER_SURFACE_ACTIVE = 0x10,
    RENDERER_SURFACE_BEFORE_CELL = 0x18, RENDERER_SURFACE_AFTER_CELL = 0x1c,
    RENDERER_CORE_DRAW_ENABLED = 0x30,
    RENDERER_CORE_IMAGE_PROXY = 8, RENDERER_CORE_PALETTE_PROXY = 12,
    RENDERER_CORE_OBJ_BASE = 16, RENDERER_CORE_TEXTURE_BASE = 20,
    RENDERER_CORE_PALETTE_BASE = 24, RENDERER_SURFACE_TARGET = 20,
    RENDERER_IMAGE_OBJ_MAPPING = 0x20,
    RENDERER_OBJ_MAPPING_MASK = 0x700000, RENDERER_OBJ_MAPPING_SHIFT = 20
};
/* Renderer state stacks retain 2D affine transforms in six 32-bit words. */
typedef struct RendererAffineState { u32 words[6]; } RendererAffineState;
enum RendererStateStackConstants {
    RENDERER_STATE_STACK_CAPACITY = 32,
    RENDERER_AFFINE_STATE_SIZE = 24
};

/* Byte-span descriptor used by the stream interface; ptr stores an ARM address. */
typedef struct StreamByteSpan {
    s32 ptr, len;
} StreamByteSpan;
/* Word indices for span operations that preserve potentially aliased descriptors. */
enum StreamByteSpanWord { STREAM_SPAN_ADDRESS = 0, STREAM_SPAN_LENGTH = 1 };

/* Scratch vectors used when projecting a point onto a finite 2D segment. */
typedef struct SegmentProjectionWork {
    s32 projected[2];
    s32 scaled[2];
    s32 relative[2];
    s32 direction[2];
    s32 cross;
} SegmentProjectionWork;

/* Party display markers carry their intrusive list links after the coordinates. */
typedef struct PartyDisplayMarker {
    s16 x, y;
    void *previous, *next;
} PartyDisplayMarker;

enum PartyDisplayLayout {
    PARTY_DISPLAY_STATE_SIZE = 0x38,
    PARTY_DISPLAY_MARKERS = 0x2c,
    PARTY_DISPLAY_LINK_OFFSET = 4,
    PARTY_DISPLAY_SLOT_COUNT = 3,
    PARTY_DISPLAY_LAYOUT_WIDTH = 384,
    PARTY_DISPLAY_X_MARGIN = 64,
    PARTY_DISPLAY_MARKER_Y = 130
};

/* Nitro compressed resources store an 8-bit format and a 24-bit decoded size. */
typedef struct NitroCompressionHeader { u32 type : 8; u32 size : 24; } NitroCompressionHeader;
enum ResourcePathConstants { RESOURCE_PATH_CAPACITY = 32 };
/* Integer range updates use an exclusive upper bound. */
/* Sound player lists are sorted from lowest playback priority to highest. */
enum SoundPlayerAllocationLayout {
    SOUND_PLAYER_STATE_BYTES = 0x24,
    SOUND_PLAYER_PLAYBACK_COUNT = 8,
    SOUND_PLAYER_PLAYBACK_LIMIT = 0x18,
    SOUND_PLAYBACK_PRIORITY = 0x3d
};
enum RangeBoundaryMode {
    RANGE_BOUNDARY_CLAMP = 0,
    RANGE_BOUNDARY_WRAP_TO_END = 1,
    RANGE_BOUNDARY_WRAP_REMAINDER = 2
};

/* Partial RNA playback state used while preparing planar PCM output. */
typedef struct RnaPlaybackState {
    u8 unk_00[2];
    s8 channelCount;
    s8 sourceCount;
    s8 unk_04;
    u8 unk_05[0x13];
    s16 volume;
    u8 unk_1a[6];
    u8 *channels[4];
    u8 unk_30[4];
    u8 soundStream[1];
} RnaPlaybackState;
/* Geometry FIFO DMA state is eight words shared with the interrupt handler. */
typedef struct GxFifoDmaState {
    u32 busy, channel, source, remainingBytes;
    u32 callback, callbackArg, savedFifoIrqMode, savedIrqHandler;
} GxFifoDmaState;
enum GxFifoDmaChunk {
    GX_DMA_CHUNK_BYTES = 0x1d8,
    GX_DMA_CHUNK_CONTROL = 0x84400000,
    GX_DMA_FINAL_CHUNK_CONTROL = 0xc4400000
};
enum GxFifoDmaLayout {
    GX_DMA_BUSY = 0, GX_DMA_CHANNEL = 1, GX_DMA_SOURCE = 2,
    GX_DMA_REMAINING = 3, GX_DMA_CALLBACK = 4, GX_DMA_CALLBACK_ARG = 5,
    GX_DMA_SAVED_FIFO_IRQ_MODE = 6, GX_DMA_SAVED_IRQ_HANDLER = 7,
    GX_DMA_STATUS_ADDR = 0x04000600, GX_DMA_FIFO_IRQ = 0x200000,
    GX_DMA_FIFO_STATUS_MASK = 0x07000000, GX_DMA_FIFO_STATUS_SHIFT = 24,
    GX_DMA_FIFO_LESS_THAN_HALF = 2,
    GX_DMA_FIFO_IRQ_MODE_MASK = 0xc0000000,
    GX_DMA_FIFO_IRQ_MODE_SHIFT = 30, GX_DMA_FIFO_IRQ_LESS_THAN_HALF = 0x40000000
};
/* Eight fixed-size RNA playback voices share one ring buffer per channel. */
/* Shared ARM7 sound status: sixteen players with sixteen variables each. */
/* Character graphics resource field set after registration in the resource cache. */
enum CharacterGraphicsCacheLayout { CHARACTER_GRAPHICS_UNK_30 = 0x30 };

enum SoundSharedWorkLayout {
    SOUND_SHARED_CHANNEL_STATUS_WORD = 1, SOUND_SHARED_STATUS_WORD_BYTES = 4,
    SOUND_SHARED_PLAYER_COUNT = 16, SOUND_SHARED_VARIABLE_COUNT = 16,
    SOUND_SHARED_PLAYER_STRIDE = 0x24, SOUND_SHARED_PLAYER_VARIABLES = 0x20,
    SOUND_SHARED_PLAYER_STATUS = 0x40, SOUND_SHARED_GLOBAL_VARIABLES = 0x260,
    SOUND_SHARED_WORK_BYTES = 0x280, SOUND_SHARED_VARIABLE_UNSET = -1
};

enum RnaVoiceLayout {
    RNA_VOICE_COUNT = 8, RNA_VOICE_SIZE = 0x34,
    RNA_VOICE_ALLOCATED = 0, RNA_VOICE_BUFFER = 4,
    RNA_VOICE_BUFFER_POSITION = 0x14, RNA_VOICE_BUFFER_SIZE = 0x18,
    RNA_VOICE_INITIAL_TIMER = 0x10
};

/* RNA voice rate conversion optionally maps eighth-rate steps to 32728 Hz output. */
enum RnaVoiceRateLayout {
    RNA_VOICE_QUEUED_BYTES = 0x1c, RNA_VOICE_FREE_BYTES = 0x1e,
RNA_VOICE_TIMER = 8, RNA_VOICE_RATE_CONVERSION = 0x26,
    RNA_VOICE_RATE_STEP = 0x28, RNA_VOICE_FULL_RATE_STEP = 8,
    RNA_VOICE_RATE_UNIT = 4091,
    RNA_TIMER_CLOCK_FLOAT_BITS = 0x48ffb0e0,
    RNA_HALF_FLOAT_BITS = 0x3f000000
};
enum RnaPlaybackConstants {
    RNA_PLAYBACK_RATE_STEP = 7, RNA_PLAYBACK_SAMPLE_RATE = 0xc,
    RNA_SPECIAL_SAMPLE_RATE = 21818, RNA_SPECIAL_RATE_STEP = 9,
    RNA_PLAYBACK_ENABLED = 1,
    RNA_PLAYBACK_FLAGS = 1, RNA_PLAYBACK_STATE = 6,
    RNA_PLAYBACK_STARTED_STATE = 2,
    RNA_PLAYBACK_BUFFER_BYTES = 0x2c, RNA_PLAYBACK_BUFFER_READ_SAMPLE = 0x2e,
    RNA_PLAYBACK_BUFFER_WRITE_SAMPLE = 0x30, RNA_PLAYBACK_UNK_A8 = 0xa8,
    RNA_PLAYBACK_PAUSED = 2, RNA_PLAYBACK_PENDING = 4,
    RNA_PLAYBACK_PAUSE_BLOCKED = 8,
    RNA_CHANNEL_ACTIVE = 8,
    RNA_CHANNEL_RESET_MASK = 0xfffd,
    RNA_RING_BUFFER_BYTES = 0x1800
};

/* RNA streams use up to two source queues and four pooled playback handles. */
enum RnaStreamLayout {
    RNA_HANDLE_COUNT = 4, RNA_HANDLE_SIZE = 0xac,
    RNA_MAX_CHANNELS = 2, RNA_INVALID_CHANNEL = 255,
    RNA_DEFAULT_SAMPLE_RATE = 32728,
    RNA_SOURCE_COUNT = 3, RNA_CHANNEL_COUNT = 2,
 RNA_MONO_STEREO_MODE = 4,
    RNA_SOURCES = 0x10, RNA_VOLUME = 0x18,
    RNA_CHANNELS = 0x20, RNA_SOUND_STREAM = 0x34,
    RNA_FILTER_LENGTH = 0x98, RNA_FILTER_BUFFER = 0x9c,
    RNA_FILTER_CAPACITY = 0xa4, RNA_FILTER_READ_POSITION = 0xa8,
    RNA_POOL_CHANNEL_CAPACITY = 8,
    RNA_POOL_CHANNEL_COUNT = 0x2bc, RNA_POOL_CHANNEL_IDS = 0x2c0,
    RNA_POOL_CHANNEL_USED = 0x2c8, RNA_CHANNEL_ID = 2,
    RNA_CHANNEL_OWNER = 0x30
};

/* The low bit records whether any save slot has a valid record header. */
typedef struct SaveSlotAvailabilityFlag { u8 value:1; u8 rest:7; } SaveSlotAvailabilityFlag;
/* Save slots contain two 0x2400-byte copies; the checked record is 0x1698 bytes. */
enum SaveSlotLoadConstants {
    SAVE_SLOT_STRIDE = 0x4800, SAVE_SLOT_BACKUP_OFFSET = 0x2400,
    SAVE_SLOT_RECORD_SIZE = 0x1698, SAVE_SLOT_RECORD_MAGIC = 0x6d63,
    SAVE_LOAD_BEGIN = 0, SAVE_LOAD_CHECK_PRIMARY = 1, SAVE_LOAD_CHECK_BACKUP = 2,
    SAVE_LOAD_REPAIR_PRIMARY = 3, SAVE_LOAD_WAIT_REPAIR = 4, SAVE_LOAD_FINISH = 999,
    SAVE_LOAD_SAVED_CONTEXT_INDEX = 0,
    SAVE_LOAD_PHASE_INDEX = 1, SAVE_LOAD_REPAIR_INDEX = 2,
    SAVE_LOAD_RESULT_INDEX = 3, SAVE_LOAD_TASK_CALLBACK_INDEX = 4,
    SAVE_SELECTED_SLOT_OFFSET = 0x7f, SAVE_LOAD_FLAGS_OFFSET = 0x14c,
    SAVE_SLOT_COUNT = 3, SAVE_SCREEN_FADE_FRAMES = 30,
    SAVE_LOAD_UNAVAILABLE = 1, SAVE_LOAD_BACKUP_USED = 2,
    SAVE_LOAD_CORRUPT = 4, SAVE_LOAD_WARNING = 8,
    SAVE_RESULT_OK = 0, SAVE_RESULT_UNAVAILABLE = 3,
    SAVE_RESULT_WRITE_ERROR = 4, SAVE_RESULT_IO_ERROR = 5, SAVE_RESULT_INVALID = 6,
    SAVE_WRITE_FAILED = 0x10, SAVE_RECORD_PAYLOAD_SIZE = 0x1688,
    SAVE_RECORD_CHECKSUM_WORD = 2, SAVE_RECORD_TIMESTAMP_WORD = 9,
    SAVE_RECORD_PAYLOAD_WORD = 4, SAVE_ANY_SLOT_AVAILABLE_OFFSET = 0x68
};

/* Credits state begins with four scheduler nodes (callback then priority). */
enum CreditsSceneLayout {
    CREDITS_STATE_BYTES = 0x1ac, CREDITS_TASK_PRIORITY = 1000,
    CREDITS_RETURN_SCENE = 0x50, CREDITS_PHASE = 0x54,
    CREDITS_PHASE_FINISHED = 3, CREDITS_SCENE_NO_RESET = 0x1d,
    CREDITS_MUSIC_TRACK = 0x14, CREDITS_MUSIC_STOP_TIME = 1000,
    CREDITS_BOTH_SCREENS = 3, CREDITS_FADE_BLACK = 0x13,
    CREDITS_FADE_FRAMES = 0x10,
    CREDITS_UPDATE_CALLBACK = 0, CREDITS_UPDATE_PRIORITY = 4,
    CREDITS_MAIN_DRAW_TASK = 0x14, CREDITS_MAIN_DRAW_PRIORITY = 0x18,
    CREDITS_SUB_DRAW_TASK = 0x28, CREDITS_SUB_DRAW_PRIORITY = 0x2c,
    CREDITS_TRANSFER_TASK = 0x3c, CREDITS_TRANSFER_PRIORITY = 0x40
};
/* Credits texture handles: font, four image strips, and three selection/info resources. */
enum CreditsTextureLayout {
    CREDITS_TEXTURE_FONT = 0x58,
    CREDITS_TEXTURE_UPPER_0 = 92, CREDITS_TEXTURE_UPPER_1 = 96,
    CREDITS_TEXTURE_LOWER_0 = 100, CREDITS_TEXTURE_LOWER_1 = 104,
    CREDITS_TEXTURE_SELECTION_1 = 172, CREDITS_TEXTURE_SELECTION_2 = 0xb0,
    CREDITS_TEXTURE_CAMP_INFO = 180,
    CREDITS_TEXTURE_PATH_CAPACITY = 64
};

/* Field UI state begins with eight scheduler nodes, each callback followed by its priority. */
enum FieldUiInitializationLayout {
    FIELD_UI_STATE_SIZE = 0x4a1c,
    UI_SPRITE_SELECTION_TASK_PRIORITY = 0x3f3,
 UI_SPRITE_UPDATE_TASK_PRIORITY = 0x3e9,
 FIELD_UI_MAIN_TASK_PRIORITY = 0x3f3,
    FIELD_UI_INPUT_TASK_PRIORITY = 0x3ec,
    FIELD_UI_RENDER_TASK_PRIORITY = 0x3f8,
    FIELD_UI_OVERLAY_TASK_PRIORITY = 0x3e8,
    FIELD_UI_LIST_A8 = 0xa8, FIELD_UI_ENTRIES = 0xb4,
    FIELD_UI_LIST_1D4 = 0x1d4, FIELD_UI_LIST_134 = 0x134, FIELD_UI_LIST_140 = 0x140,
    FIELD_UI_WIDGET = 0x1c0, FIELD_UI_SAVED_D6 = 0x1ba
};

/* Requested hit phases: normal, accumulation, then application of the accumulated total. */
enum BattleRequestedHitMode {
    BATTLE_HIT_MODE_NORMAL = 2,
    BATTLE_HIT_MODE_ACCUMULATE = 3,
    BATTLE_HIT_MODE_APPLY_TOTAL = 4
};
enum BattleHitResolutionLayout {
    BATTLE_HIT_CONTEXT = 0x128,
    BATTLE_HIT_SKILL = 8, BATTLE_HIT_SKILL_ARGUMENT = 12,
    BATTLE_HIT_RESOLVED = 0x1c, BATTLE_HIT_MANUAL = 0x30,
    BATTLE_HIT_PENDING_SOUND = 0x90,
    BATTLE_HIT_EFFECT_X = 0x98, BATTLE_HIT_EFFECT_Y = 0x9c,
    BATTLE_HIT_EFFECT_Z = 0xa0,
    BATTLE_HIT_TARGET_NEXT = 24,
    BATTLE_HIT_TARGET_FIRST = 16,
    BATTLE_HIT_COMBO_ADD = 1, BATTLE_HIT_COMBO_COUNT = 8
};

/* Battle actor footprint occupies one cell, two columns, two rows, or a 2x2 block. */
/* Restore displaced combatants, wait for movement, then resolve landing traps. */
/* Presence of surviving party/enemy actors selects the post-action flow. */
/* Cell animation controller: 20.12 elapsed time and playback rate, plus sequence and cell bank. */
/* OAM manager cursor offsets and the software bank's attribute buffer. */
/* Maximum scanned characters when separating a device prefix from a path. */
enum DevicePathLimits { DEVICE_PATH_SCAN_LIMIT = 0x129 };
/* Known prefix of the filesystem device's callback table. */
typedef struct CvFsDeviceOps {
    u32 unk_0x00;
    u32 unk_0x04;
    s32 (*getFileSize)(s8 *path);
} CvFsDeviceOps;
enum OamManagerLayout {
    OAM_MANAGER_BANK = 0, OAM_MANAGER_OWNER_ID = 0x10,
    OAM_MANAGER_FLAGS = 0x14, OAM_AFFINE_CAPACITY = 32,
    OAM_MANAGER_FIRST = 4, OAM_MANAGER_LAST = 6, OAM_MANAGER_CURRENT = 8,
    OAM_MANAGER_BANK_BYTES = 0x540, OAM_MANAGER_ATTRIBUTES = 0x100,
    OAM_MANAGER_AFFINE_OWNERS = 0x500,
    OAM_MANAGER_ENTRY_BYTES = 8, OAM_AFFINE_INDEX_UNCHANGED = 0xfffe,
    OAM_MANAGER_HIDDEN_FILL = 0xc0, OAM_MANAGER_UNALLOCATED = 0xffff,
    OAM_MANAGER_ATTRIBUTE_BYTES = 0x400, OAM_MANAGER_OWNER_BYTES = 0x100,
    OAM_MANAGER_AFFINE_OWNER_BYTES = 0x40
};
typedef struct OamAttributeBits {
    u32 y : 8;
    u32 rsMode : 2;
    u32 pad : 15;
    u32 rsParam : 5;
    u32 pad2 : 2;
} OamAttributeBits;
/* Sprite state-map entries use a kind byte and a 16-bit sequence index. */
enum SpriteAnimationStateMapLayout {
    SPRITE_STATE_CONTROLLER = 8, SPRITE_STATE_MAP = 12,
    SPRITE_STATE_ENTRY_BYTES = 4, SPRITE_STATE_SEQUENCE_OFFSET = 2,
    SPRITE_STATE_UNAVAILABLE = 0, SPRITE_STATE_KIND_1 = 1,
    SPRITE_STATE_KIND_3 = 3
};
/* SRT controls store signed pixel translations as halfwords. */
enum CellSrtControlLayout {
    CELL_SRT_CONTROL_TYPE = 1,
    CELL_SRT_TRANSLATION_X = 0xc, CELL_SRT_TRANSLATION_Y = 0xe,
    CELL_SRT_COMPONENT_FLAGS = 0x12,
    CELL_SRT_HAS_TRANSLATION = 8
};
enum CellAnimationLayout {
    CELL_ANIM_CURRENT_FRAME = 4,
    CELL_ANIM_REVERSE = 8, CELL_ANIM_PLAYING = 12,
    CELL_ANIM_ELAPSED = 16, CELL_ANIM_RATE = 20, CELL_ANIM_PLAY_MODE = 24,
    CELL_ANIM_SEQUENCE = 28, CELL_ANIM_CURRENT_CELL = 48,
    CELL_ANIM_BANK = 52, CELL_ANIM_TRANSFER_HANDLE = 56,
    CELL_ANIM_TRANSFORM = 60, CELL_ANIM_TICK = 96,
    CELL_SEQUENCE_LOOP = 2, CELL_SEQUENCE_LOOP_REVERSE = 4,
    CELL_SEQUENCE_FRAME_BYTES = 8,
    CELL_ANIM_CALLBACK_TYPE = 32, CELL_ANIM_CALLBACK_ARGUMENT = 36,
    CELL_ANIM_CALLBACK_FUNCTION = 40, CELL_ANIM_CALLBACK_FRAME = 44,
    CELL_ANIM_CALLBACK_SPECIFIC_FRAME = 2, CELL_ANIM_CALLBACK_EVERY_FRAME = 3,
    CELL_FRAME_DURATION = 4, CELL_SEQUENCE_FRAMES = 12,
    CELL_SEQUENCE_LOOP_START = 2
};
enum BattleSurvivorMode {
    BATTLE_SURVIVORS_PARTY_ONLY = 0, BATTLE_SURVIVORS_NO_PARTY = 1,
    BATTLE_SURVIVORS_BOTH = 2
};
enum BattleRestoreLayout {
    BATTLE_RESTORE_PHASE = 0x3c, BATTLE_RESTORE_TRAP_PHASE = 0x9c,
    BATTLE_RESTORE_DELAY = 0x9d, BATTLE_RESTORE_MOVEMENT = 0x13ee,
    BATTLE_RESTORE_DELAY_FRAMES = 16
};
enum BattleFootprintLayout {
    BATTLE_FOOTPRINT_SINGLE = 0, BATTLE_FOOTPRINT_WIDE = 1,
    BATTLE_FOOTPRINT_TALL = 2, BATTLE_FOOTPRINT_SQUARE = 3,
    BATTLE_FOOTPRINT_ACTOR_STATE = 0x128,
    BATTLE_FOOTPRINT_STATE = 0x54,
    BATTLE_FOOTPRINT_SHAPE = 1,
    BATTLE_FOOTPRINT_CELL = 0, BATTLE_FOOTPRINT_UNK2 = 2, BATTLE_FOOTPRINT_UNK3 = 3,
    BATTLE_FOOTPRINT_BYTES = 0x28, BATTLE_FOOTPRINT_LIST = 0x50,
    BATTLE_FOOTPRINT_CENTER_X = 0x18,
    BATTLE_FOOTPRINT_CENTER_Y = 0x1c,
    BATTLE_FOOTPRINT_CENTER_Z = 0x20
};

/* IEEE-754 double high-word layout and scaling bounds. */
#define DBL_HIGH_EXPONENT_MASK 0x7ff00000
#define DBL_HIGH_MAGNITUDE_MASK 0x7fffffff
#define DBL_HIGH_SIGN_FRACTION_MASK 0x800fffff
/* Runtime classification codes for IEEE-754 floating-point values. */
enum RuntimeFloatClass {
    RUNTIME_FP_NAN = 1, RUNTIME_FP_INFINITY = 2, RUNTIME_FP_ZERO = 3,
    RUNTIME_FP_NORMAL = 4, RUNTIME_FP_SUBNORMAL = 5
};

enum DoubleScaleConstants {
    DBL_EXPONENT_SHIFT = 20, DBL_EXPONENT_SPECIAL = 0x7ff,
    DBL_EXPONENT_MAX_FINITE = 0x7fe, DBL_SUBNORMAL_SCALE = 54,
    DBL_SCALE_EXTREME = 50000, DBL_CLASS_INFINITY = 2
};
/* Absolute high word of an IEEE-754 double smaller than 2^-27. */
#define DBL_KERNEL_SIN_TINY_HIGH_WORD 0x3e400000
/* Magnitude high-word cutoff for trigonometric arguments within pi/4. */
#define DBL_TRIG_PI_OVER_4_HIGH_WORD 0x3fe921fb

/* Battle grid row modifiers are stored as four triples loaded from _Grid.csv. */
enum BattleGridScalingLayout {
    BATTLE_GRID_SCALE_ACTOR_PLACEMENT = 0x128,
    BATTLE_GRID_SCALE_CELL_INDEX_PTR = 0x54,
    BATTLE_GRID_SCALE_CELL_TABLE = 8,
    BATTLE_GRID_SCALE_PARAMETERS = 0x13c,
    BATTLE_GRID_SCALE_CELL_ROW = 1,
    BATTLE_GRID_SCALE_DECIMAL_UNIT = 10
};

/* Animated 64x18 prompt: cycle frames while idle, then slide left over four ticks. */
enum SlidingPromptLayout {
    SLIDING_PROMPT_FRAME = 4, SLIDING_PROMPT_FRAME_TIMER = 5,
    SLIDING_PROMPT_X = 6, SLIDING_PROMPT_SETTLED_X = 8,
    SLIDING_PROMPT_FLAGS = 10, SLIDING_PROMPT_SLIDE_TICK = 12,
    SLIDING_PROMPT_MOVING = 8, SLIDING_PROMPT_SLIDE_LEFT = 16
};

/* Text resource categories cached by the field message display. */
enum FieldMessageTextResource {
    FIELD_MESSAGE_TEXT_ITEM = 0, FIELD_MESSAGE_TEXT_WEAPON = 1,
    FIELD_MESSAGE_TEXT_ARMOR = 2, FIELD_MESSAGE_TEXT_ACCESSORY = 3,
    FIELD_MESSAGE_TEXT_COMMON = 4, FIELD_MESSAGE_TEXT_ITEM_ALT = 5,
    FIELD_MESSAGE_TEXT_NAME_ID = 6, FIELD_MESSAGE_TEXT_SELECT_TITLE = 7,
    FIELD_MESSAGE_TEXT_EVENT_TITLE = 8, FIELD_MESSAGE_TEXT_VALUABLES = 9,
    FIELD_MESSAGE_TEXT_RESOURCE_SLOTS = 0x28
};

/* Memory-backed stream tracks logical blocks separately from byte transfer counts. */
enum MemoryBlockStreamLayout {
    MEMORY_STREAM_STATUS = 1, MEMORY_STREAM_BLOCK_SIZE = 4,
    MEMORY_STREAM_BLOCK_COUNT = 0xc, MEMORY_STREAM_POSITION = 0x10,
    MEMORY_STREAM_BYTES_READ = 0x14, MEMORY_STREAM_REQUEST_BLOCKS = 0x18,
    MEMORY_STREAM_DESCRIPTOR = 0x1c, MEMORY_STREAM_BYTE_OFFSET = 0x30,
    MEMORY_STREAM_BYTE_COUNT = 0x34,
    MEMORY_STREAM_READY = 1, MEMORY_STREAM_BUSY = 2
};

/* Callback nodes and owned buffers in the two-screen menu controller. */
enum MenuScreenControllerLayout {
    MENU_SCREEN_CONTROLLER_SIZE = 0x50,
    MENU_SCREEN_DRAW_MAIN = 0x14, MENU_SCREEN_DRAW_SUB = 0x28,
    MENU_SCREEN_FRAME = 0x3c, MENU_SCREEN_STATE = 0x40,
    MENU_SCREEN_MAIN_WORK = 0x44, MENU_SCREEN_FLAGS = 0x48,
    MENU_SCREEN_SUB_WORK = 0x4c,
    MENU_SCREEN_UPDATE_PRIORITY = 1011, MENU_SCREEN_DRAW_PRIORITY = 1000
};

/* Composite battle UI group 30 uses layout 15; flags 2/4 add primary/secondary parts. */
enum BattleUiGroup30Setup {
    BATTLE_UI_GROUP_30 = 0x1e,
    BATTLE_UI_LAYOUT_15 = 0xf,
    BATTLE_UI_PART_PRIMARY = 2,
    BATTLE_UI_PART_SECONDARY = 4
};

/* Grid-backed UI sprites: pixel position, local offset, 20.12 scale and source rectangle. */
typedef struct TexturedQuadParameters { s16 v[10]; } TexturedQuadParameters;
/* Background bundles retain unpacked screen, character, and palette resources. */
enum BackgroundResourceWord {
    BACKGROUND_RESOURCE_SCREEN = 3, BACKGROUND_RESOURCE_CHARACTER = 4,
    BACKGROUND_RESOURCE_PALETTE = 5, BACKGROUND_RESOURCE_CHARACTER_INFO = 6,
    BACKGROUND_RESOURCE_PALETTE_INFO = 7
};
enum BackgroundLoadFlags {
    BACKGROUND_LOAD_CHARACTER = 1, BACKGROUND_LOAD_PALETTE = 2,
    BACKGROUND_LOAD_SCREEN = 4
};
enum TexturedQuadWord {
    TEXTURED_QUAD_SOURCE_X = 1, TEXTURED_QUAD_SOURCE_Y = 2,
    TEXTURED_QUAD_WIDTH = 3, TEXTURED_QUAD_HEIGHT = 4,
    TEXTURED_QUAD_X = 5, TEXTURED_QUAD_Y = 6,
    TEXTURED_QUAD_SCALED_WIDTH = 8, TEXTURED_QUAD_SCALED_HEIGHT = 9
};
enum UiGridSpriteLayout {
    UI_GRID_CREATE = 0, UI_GRID_UPDATE = 1, UI_GRID_CREATE_OVERLAY = 2,
    UI_GRID_ROWS = 7, UI_GRID_COLUMNS = 8,
    UI_GRID_ORIGIN_X = 0x44, UI_GRID_ORIGIN_Y = 0x48,
    UI_GRID_ZOOM = 0x6c,
    UI_GRID_BACKGROUND_LIST = 0x13d4, UI_GRID_OVERLAY_LIST = 0x13e0,
    UI_GRID_BACKGROUND_SCROLL = 0,
    UI_GRID_NODE_LIST = 0x10c, UI_GRID_GROUP_LIST = 0x118,
    UI_GRID_PATH_LIST = 0x124, UI_GRID_TILE_LIST = 0x130,
    UI_GRID_PRIMARY_RESOURCE = 0x18c, UI_GRID_SECONDARY_RESOURCE = 0x190,
    UI_GRID_TERTIARY_RESOURCE = 0x194, UI_GRID_AUX_NODE_LIST = 0x1a0,
    UI_GRID_OWNED_LIST = 0x13f4,
    UI_SPRITE_X = 0, UI_SPRITE_Y = 4, UI_SPRITE_Z = 8,
    UI_SPRITE_OFFSET_X = 0xc, UI_SPRITE_OFFSET_Y = 0x10, UI_SPRITE_OFFSET_Z = 0x14,
    UI_SPRITE_SCALE_X = 0x18, UI_SPRITE_SCALE_Y = 0x1c,
    UI_SPRITE_TEXTURE = 0x20, UI_SPRITE_ID = 0x22,
    UI_SPRITE_COLUMN = 0x24, UI_SPRITE_ROW = 0x26,
    UI_SPRITE_SOURCE_X = 0x28, UI_SPRITE_SOURCE_Y = 0x2a,
    UI_SPRITE_WIDTH = 0x2c, UI_SPRITE_HEIGHT = 0x2e,
    UI_SPRITE_FLAGS = 0x30, UI_SPRITE_NEXT = 0x38
};
/* Grid view coordinates use 20.12 fixed point; the target lies in the X/Z plane. */
typedef struct UiGridVector { s32 x, y, z; } UiGridVector;
/* Signed 20.12 coordinates used by projected and world-space effects. */
typedef struct EffectPositionFx32 { s32 x, y, z; } EffectPositionFx32;
enum UiGridViewLayout {
    UI_GRID_SCROLL_X = 0x50, UI_GRID_SCROLL_Y = 0x54,
    UI_GRID_INTEGER_ZOOM = 0x70,
    UI_GRID_TARGET_POSITION = 0xe4,
    UI_GRID_VIEW_X = 0xf0, UI_GRID_VIEW_Z = 0xf8,
    UI_GRID_FIXED_ONE = 4096, UI_GRID_FOLLOW_THRESHOLD = 0x3000
};
/* Seven records of source x/y/width/height, offset x/y/z, texture and ID. */
/* UI action flags prevent conflicting button and confirmation actions. */
enum UiActionFlagOperation {
    UI_ACTION_FLAGS_RESET = 0, UI_ACTION_FLAGS_SET = 1,
    UI_ACTION_FLAGS_CLEAR = 2, UI_ACTION_FLAGS_TEST = 3,
    UI_ACTION_FLAGS_OFFSET = 0x13ec
};
typedef struct UiGridOverlayLayout { s16 v[63]; } UiGridOverlayLayout;

/* Nitro character graphics block signature and common block header size. */
enum NitroCharacterBlockLayout {
    NITRO_CHARACTER_BLOCK_SIGNATURE = 0x43484152,
    NITRO_SCREEN_BLOCK_SIGNATURE = 0x4e534352,
    NITRO_PALETTE_BLOCK_SIGNATURE = 0x504c5454,
    NITRO_PALETTE_COMPRESSION_BLOCK_SIGNATURE = 0x50434d50,
    NITRO_CELL_BANK_BLOCK_SIGNATURE = 0x4345424b,
    NITRO_ANIMATION_BANK_BLOCK_SIGNATURE = 0x41424e4b,
    NITRO_RESOURCE_BLOCK_HEADER_BYTES = 8
};

/* Actor count accumulated from both battle scene actor lists. */
enum BattleActorCountLayout { BATTLE_ACTOR_COUNT = 0x7d };

/* Battle scene view state and the actor links traversed when changing views. */
enum BattleSceneViewLayout {
    BATTLE_VIEW_ACTIVE = 4,
    BATTLE_VIEW_DISTANCE = 8,
    BATTLE_VIEW_HEIGHT = 0xc,
    BATTLE_VIEW_MODE = 0x10,
    BATTLE_VIEW_TARGET = 0x14,
    BATTLE_SCENE_ACTORS_AC = 0xac,
    BATTLE_SCENE_ACTORS_B8 = 0xb8,
    BATTLE_ACTOR_NEXT_AC = 0x16c,
    BATTLE_ACTOR_NEXT_B8 = 0x174
};
/* Deferred field actor destruction: a four-frame fuse spreads explosions nearby. */
enum FieldPendingDestructionLayout {
    FIELD_DESTRUCTION_KIND = 0,
    FIELD_DESTRUCTION_ACTOR_ID = 4,
    FIELD_DESTRUCTION_DELAY = 8,
    FIELD_DESTRUCTION_NEXT = 0x10,
    FIELD_DESTRUCTION_LIST = 0x18,
    FIELD_EXPLOSION_RADIUS = 0x40000,
    FIELD_EXPLOSION_CHAIN_DELAY = 4
};
/* Two text rows displayed beneath the current item/menu selection. */
enum SelectionDetailLayout {
    SELECTION_DETAIL_ROW1_OBJECT = 0x57c,
    SELECTION_DETAIL_ROW1_TEXT = 0x580,
    SELECTION_DETAIL_ROW1_REQUEST = 0x5b4,
    SELECTION_DETAIL_ROW2_OBJECT = 0x5cc,
    SELECTION_DETAIL_ROW2_TEXT = 0x5d0,
    SELECTION_DETAIL_ROW2_REQUEST = 0x604,
    SELECTION_DETAIL_TEXT_X = 0xf000,
    SELECTION_DETAIL_TEXT_DEPTH = 0x6b000
};
/* Battle target cursor flags and coordinate sides. */
enum BattlePendingHitLayout {
    BATTLE_PENDING_HIT_FRAME = 0x1c,
    BATTLE_PENDING_HIT_TIMEOUT = 0x24,
    BATTLE_PENDING_HIT_TIMEOUT_VALUE = 300,
    BATTLE_PENDING_HIT_FRAME_LIMIT = 10
};
enum BattleTargetSelection {
    TARGET_GROUP_SELECTION = 1,
    TARGET_SPECIAL_SELECTION = 2,
    TARGET_GRID_SIDE = 0,
    TARGET_PARTY_SIDE = 1,
    TARGET_OTHER_SIDE = 2
};
/* Event numeric operands can address byte/word banks or encode map positions. */
enum ScriptNumericOperandLayout {
    SCRIPT_OPERAND_BYTES = 0x44,
    SCRIPT_OPERAND_NUMBERS = 0x64,
    SCRIPT_OPERAND_LONGS = 0xe4,
    SCRIPT_OPERAND_ACCUMULATOR = 0x124,
    SCRIPT_OPERAND_COORDINATE_KIND = 0x146,
    SCRIPT_OPERAND_RAW_COORDINATE_MODE = 2,
    SCRIPT_OPERAND_BUFFER_SIZE = 0x40
};
/* A grid cell stores actor links, including links for multi-cell footprints. */
/* Packed texture descriptor offsets and geometry-engine register values. */
enum GeometryTextureBinding {
    GEOMETRY_TEXTURE_ADDRESS = 4,
    GEOMETRY_PALETTE_ADDRESS = 0xc,
    GEOMETRY_TEXTURE_WIDTH_SHIFT = 0x10,
    GEOMETRY_TEXTURE_HEIGHT_SHIFT = 0x14,
    GEOMETRY_TEXTURE_FORMAT = 0x18,
    GEOMETRY_TEXTURE_FORMAT_PLTT4 = 2,
    GEOMETRY_TEXIMAGE_PARAM = 0x040004a8,
    GEOMETRY_TEXPLTT_BASE = 0x040004ac,
    GEOMETRY_COLOR = 0x04000480,
    GEOMETRY_TEXCOORD_TRANSFORM = 0x40000000,
    GEOMETRY_COLOR0_TRANSPARENT = 0x20000000,
    GEOMETRY_COLOR_WHITE = 0x7fff
};
enum BattleCellOccupantLayout {
    BATTLE_GRID_CELL_TABLE = 8,
    BATTLE_GRID_LAST_CELL = 8,
    BATTLE_TARGET_ACTOR = 0,
    BATTLE_TARGET_NEXT = 0x18,
    BATTLE_CELL_OCCUPANT_LIST = 0x10,
    BATTLE_OCCUPANT_PART = 4,
    BATTLE_OCCUPANT_NEXT = 12,
    BATTLE_GRID_ALL_CELLS_MASK = 0x1ff,
    BATTLE_TARGET_FILTER_ANY = -1
};
/* Consecutive action batch and action-list node offsets. */
/* Field manager owns several intrusive lists; the A0 list owns nested lists. */
/* Each field manager list stores its nodes' embedded-link offset at initialization. */
/* Protection checks select one of two section names read from the active script. */
enum ProtectionScriptLayout {
    PROTECTION_SCRIPT_CONTEXT = 0x10,
    PROTECTION_SCRIPT_FILE = 0x14,
    PROTECTION_SCRIPT_SECTIONS = 0x18c,
    PROTECTION_SCRIPT_ALTERNATE_SECTION = 0x190,
    PROTECTION_SCRIPT_SECTION_COUNT = 2
};
enum FieldManagerInitLayout {
    FIELD_MANAGER_SIZE = 0xe8,
    FIELD_MANAGER_LIST_40 = 0x40, FIELD_MANAGER_LIST_4C = 0x4c,
    FIELD_MANAGER_LIST_58 = 0x58, FIELD_MANAGER_LIST_64 = 0x64,
    FIELD_MANAGER_LIST_70 = 0x70, FIELD_MANAGER_LIST_7C = 0x7c,
    FIELD_MANAGER_LIST_D0 = 0xd0
};
/* Embedded field tasks run actor updates and shadow rendering at separate priorities. */
enum FieldManagerTaskLayout {
    FIELD_MANAGER_TASK_PRIORITY = 4, FIELD_MANAGER_SHADOW_PRIORITY = 0x18,
    FIELD_ACTOR_UPDATE_PRIORITY = 0x3ed, FIELD_SHADOW_DRAW_PRIORITY = 0x3eb
};
enum FieldManagerCleanupLayout {
    FIELD_MANAGER_LIST_88 = 136, FIELD_MANAGER_LIST_94 = 148,
    FIELD_MANAGER_NESTED_LISTS = 0xa0, FIELD_MANAGER_LIST_AC = 172,
    FIELD_MANAGER_LIST_B8 = 184, FIELD_MANAGER_LIST_C4 = 196,
    FIELD_MANAGER_LIST_DC = 220, FIELD_MANAGER_SECOND_TASK = 0x14,
    FIELD_STATE_ACTORS = 0xe8, FIELD_STATE_KEEP_TASKS = 0x7a
};
/* Completion also waits for the AI state words and flow byte whose meanings remain unknown. */
/* Fixed pool used to rank battle actors and effects for drawing. */
/* DMA and timer IRQs dispatch through records that also retain callback state. */
enum IrqHandlerLookupLayout {
    IRQ_HANDLER_COUNT = 22, IRQ_CALLBACK_RECORD_BYTES = 12,
    IRQ_DMA_FIRST_INDEX = 8, IRQ_DMA_LAST_INDEX = 11,
    IRQ_TIMER_FIRST_INDEX = 3, IRQ_TIMER_LAST_INDEX = 6,
    IRQ_TIMER_CALLBACK_INDEX_BIAS = 1
};
enum ArchiveNameLookupLayout {
    ARCHIVE_NAME_LOOKUP_NEXT = 4,
    ARCHIVE_NAME_LOOKUP_REGISTERED = 2
};
enum BattleDepthPoolLayout {
    BATTLE_DEPTH_POOL_SIZE = 0x10, BATTLE_DEPTH_POOL_CAPACITY = 64,
    BATTLE_DEPTH_POOL_ACTIVE_COUNT = 0xc,
    BATTLE_DEPTH_NODE_SIZE = 0x18, BATTLE_DEPTH_NODE_DEPTH = 8,
    BATTLE_DEPTH_NODE_OBJECT = 0x10, BATTLE_DEPTH_NODE_RANK = 0xc
};
enum BattleBatchCompletionLayout {
    BATTLE_AI_UNK_14 = 0x14, BATTLE_AI_UNK_16 = 0x16,
    BATTLE_FLOW_UNK_7A = 0x7a
};
/* Loaded camp digit texture and palette, with their file lengths. */
typedef struct CampNumberResources {
    void *textureData;
    u32 textureSize;
    void *paletteData;
    u32 paletteSize;
} CampNumberResources;
enum CampNumberResourceLayout { CAMP_NUMBER_RESOURCE_ALLOCATION_SIZE = 0x24 };
/* Critical chance uses a signed unit bonus and stat, capped before an inclusive roll. */
enum BattleCriticalLayout {
    BATTLE_CRITICAL_UNIT_BONUS = 0x36, BATTLE_CRITICAL_STAT_DIVISOR = 30,
    BATTLE_CRITICAL_BASE_CHANCE = 5, BATTLE_CRITICAL_CHANCE_LIMIT = 75,
    BATTLE_CRITICAL_MAX_CHANCE = 74
};
enum BattleActionBatchLayout {
    BATTLE_BATCH_ACTIONS = 0x10, BATTLE_BATCH_SIDE = 0x38,
    BATTLE_BATCH_COUNT = 0x39, BATTLE_BATCH_CAPACITY = 10,
    BATTLE_QUEUE_ACTION = 8, BATTLE_QUEUE_FLAGS = 0xe,
    BATTLE_QUEUE_NEXT = 0x24, BATTLE_QUEUE_STOP_BATCH = 2,
    BATTLE_ACTION_FLAGS = 0x18, BATTLE_ACTION_BATCH_USES = 0x50,
    BATTLE_ACTION_IN_BATCH = 1, BATTLE_ACTION_FLAG_4 = 4,
    BATTLE_ACTION_KIND_3_FLAG = 0x10,
    BATTLE_UNIT_STAT_BA = 0xba, BATTLE_SCENE_COUNT_C0 = 0xc0
};
/* Cell preference order used when a party actor needs a replacement target. */
typedef struct BattleTargetOrder { u16 ids[9]; } BattleTargetOrder;
enum BattleTargetLookupLayout {
    BATTLE_ACTION_PREVIOUS_TARGET = 4,
    BATTLE_UNIT_TARGET_ELIGIBILITY = 0x70
};
enum BattleSceneViewMode {
    BATTLE_VIEW_DEFAULT = 0,
    BATTLE_VIEW_MODE_1 = 1,
    BATTLE_VIEW_MODE_2 = 2
};

/* Camera-controller byte offsets; a negative shake timer keeps shaking indefinitely. */
/* Item menu state shared by its list and confirmation screens. */
/* Loaded 2D character instance prefix and transform fields. */
enum Character2DInstanceLayout {
    CHARACTER2D_RESOURCE = 0,
    CHARACTER2D_ACTIVE = 4,
    CHARACTER2D_RESOURCE_ID = 8,
    CHARACTER2D_VARIANT = 0xc,
    CHARACTER2D_SCALE_X = 0x20,
    CHARACTER2D_SCALE_Y = 0x24,
    CHARACTER2D_COLOR = 0x3c,
    CHARACTER2D_INSTANCE_SIZE = 0x4c
};
enum ItemMenuLayout {
    ITEM_MENU_PENDING_ITEM = 0xa2,
    ITEM_MENU_ENTRY_ITEM = 2, ITEM_MENU_ENTRY_CATEGORY = 4,
    ITEM_MENU_ENTRY_FLAGS = 6, ITEM_MENU_ENTRY_DISABLED = 1,
    ITEM_MENU_STATE = 0x40,
    ITEM_MENU_MODE_READY = 0x44, ITEM_MENU_PANEL_CHILDREN = 0x48,
    ITEM_MENU_MESSAGE_TEXT_CHILD = 10,
    ITEM_MENU_SECOND_MESSAGE_TEXT_CHILD = 11,
    ITEM_MENU_CHILDREN = 0x4c,
    ITEM_MENU_SLIDE_OFFSET = 0x5c,
    ITEM_MENU_VISIBLE_ROW = 0x99,
    ITEM_MENU_FIRST_VISIBLE = 0x9a,
    ITEM_MENU_SAVED_SELECTION = 0x9e
};
/* Battle flash sequence alternates brightness before fading both screens to white. */
enum BattleFlashSequenceLayout {
    BATTLE_FLASH_FLAGS = 0x112, BATTLE_FLASH_FRAME = 0x114,
    BATTLE_FLASH_ACTOR_ID = 0x116, BATTLE_FLASH_INITIALIZED = 1,
    BATTLE_FLASH_DIMMING = 2, BATTLE_FLASH_FINAL_FRAME = 120,
    BATTLE_FLASH_MAX_BRIGHTNESS = 16
};
enum CameraShakeLayout {
    CAMERA_SHAKE_TIMER = 0x76,
    CAMERA_SHAKE_AMPLITUDE = 0x78,
    CAMERA_SHAKE_CONTINUOUS = -1
};

/* Unsigned texture-quad payload used by sliding menu buttons. */
/* Halfword form of a textured quad, preserving unsigned template storage. */
typedef struct UiTexturedQuadWords { u16 data[10]; } UiTexturedQuadWords;
typedef struct UiSignedTexturedQuadWords { s16 data[10]; } UiSignedTexturedQuadWords;
/* Two nine-halfword quad bodies omit the flags word. */
typedef struct UiPairedQuadTemplates { s16 data[18]; } UiPairedQuadTemplates;
/* Halfword animation fields in the shared menu work buffer. */
enum MenuPanelAnimationLayout {
    MENU_PANEL_SCALE_PERCENT = 0x118, MENU_PANEL_SLIDE = 0x11a,
    MENU_PANEL_FRAME = 0x11c, MENU_PANEL_BRIGHTNESS = 0x11e,
    MENU_PANEL_RIGHT_X = 0x120, MENU_PANEL_LEFT_X = 0x122,
    MENU_PANEL_EXTRA_X = 0x124
};
enum MenuPanelAnimationMode {
    MENU_PANEL_OPEN = 0, MENU_PANEL_CLOSE = 1, MENU_PANEL_SHOW = 2,
    MENU_PANEL_ANIMATION_FRAMES = 8
};
/* State transitions share a five-column entry grid and six halfword counters. */
enum MenuTransitionDrawFlags {
    MENU_TRANSITION_DRAW_PANEL = 1,
    MENU_TRANSITION_DRAW_CONTENT = 2
};
enum MenuTransitionLayout {
    MENU_TRANSITION_STATE = 0xde, MENU_TRANSITION_FLAGS = 0xe0,
    MENU_TRANSITION_COUNTER_0 = 0x126, MENU_TRANSITION_COUNTER_1 = 0x128,
    MENU_TRANSITION_COUNTER_2 = 0x12a, MENU_TRANSITION_COUNTER_3 = 0x12c,
    MENU_TRANSITION_COUNTER_4 = 0x12e, MENU_TRANSITION_COUNTER_5 = 0x130,
    MENU_GRID_ROW = 0x1c6, MENU_GRID_COLUMN = 0x1c8,
    MENU_GRID_COLUMNS = 5
};
/* Timeline entry tags decoded from the menu resource's string names. */
enum TimelineEntryTag {
    TIMELINE_TAG_UNKNOWN = 0,
    TIMELINE_TAG_TIME_MOVE = 1,
    TIMELINE_TAG_CHAPTER = 2,
    TIMELINE_TAG_EVENT = 3,
    TIMELINE_TAG_PARALLEL = 4,
    TIMELINE_TAG_QUEST = 5,
    TIMELINE_TAG_NO_TIME_MOVE = 6,
    TIMELINE_TAG_NO_CHAPTER = 7,
    TIMELINE_TAG_CLEAR_QUEST = 8,
    TIMELINE_TAG_CORNER_DR = 9,
    TIMELINE_TAG_CORNER_LU = 10,
    TIMELINE_TAG_CORNER_LD = 11,
    TIMELINE_TAG_CORNER_UR = 12,
    TIMELINE_TAG_CORNER_LR = 13
};
enum MenuSelectedEntryLayout {
    MENU_SELECTED_ENTRY = 0x1e8, MENU_ENTRY_STRIDE = 40,
    MENU_ENTRY_KIND = 0x23a, MENU_ENTRY_FLAGS = 0x24e,
    MENU_ENTRY_SHOW_BANNER = 0x40, MENU_ENTRY_SHOW_EXTRA = 0x80,
    UI_QUAD_BODY_WORDS = 9
};
/* Button prompt icons and labels occupy fixed-size texture atlas cells. */
enum UiPromptTextureLayout {
    UI_PROMPT_ICON_TEXTURE = 0x3b, UI_PROMPT_LABEL_TEXTURE = 0x39,
    UI_PROMPT_FRAME_TEXTURE = 0x33, UI_PROMPT_LABELS_PER_COLUMN = 5,
    UI_PROMPT_LABEL_HEIGHT = 11, UI_PROMPT_LABEL_COLUMN_WIDTH = 32,
    UI_PROMPT_ICON_COLUMN_WIDTH = 12
};
enum CameraFollowStateOffset {
    CAMERA_FOLLOW_ANCHOR_X = 0xa0,
    CAMERA_FOLLOW_ANCHOR_Y = 0xa4,
    CAMERA_FOLLOW_ANCHOR_Z = 0xa8,
    CAMERA_FOLLOW_LOCKED_YAW = 0xd4,
    CAMERA_FOLLOW_FREE_YAW = 0xd8
};
/* Nine-word quad input omits flags; optional dimensions override its texture size. */
enum UiQuadBodyWord {
    UI_QUAD_BODY_SOURCE_X, UI_QUAD_BODY_SOURCE_Y,
    UI_QUAD_BODY_WIDTH, UI_QUAD_BODY_HEIGHT,
    UI_QUAD_BODY_X, UI_QUAD_BODY_Y, UI_QUAD_BODY_Z,
    UI_QUAD_BODY_DRAW_WIDTH, UI_QUAD_BODY_DRAW_HEIGHT,
    UI_QUAD_USE_DRAW_SIZE = 1
};
enum UiTexturedQuadWord {
    UI_QUAD_FLAGS = 0, UI_QUAD_SOURCE_X = 1, UI_QUAD_SOURCE_Y = 2,
    UI_QUAD_WIDTH = 3, UI_QUAD_HEIGHT = 4,
    UI_QUAD_X = 5, UI_QUAD_Y = 6, UI_QUAD_Z = 7,
    UI_QUAD_TEXTURE_WIDTH = 8, UI_QUAD_TEXTURE_HEIGHT = 9
};
#define REG_G3_POLYGON_ATTR (*(volatile u32 *)0x040004a4)
/* Side buttons use paired normal/highlight textures plus an outer arrow. */
enum UiSideButtonLayout {
    UI_SIDE_LEFT_FLAGS = 0x22a, UI_SIDE_RIGHT_FLAGS = 0x236,
    UI_SIDE_TEXTURE_NORMAL = 30, UI_SIDE_TEXTURE_HIGHLIGHT = 31,
    UI_SIDE_TEXTURE_ARROW = 32,
    UI_ENTRY_SIDE_TEXTURE_NORMAL = 22, UI_ENTRY_SIDE_TEXTURE_HIGHLIGHT = 23,
    UI_ENTRY_SIDE_TEXTURE_ARROW = 24
};

typedef struct UiButtonQuad {
    u16 flags;
    u16 textureX, textureY;
    u16 textureWidth, textureHeight;
    u16 x, y, z;
    u16 width, height;
} UiButtonQuad;
enum UiSlidingButtonLayout {
    UI_BUTTON_DIRECTION = 0x200,
    UI_BUTTON_FRAME = 0x204,
    UI_BUTTON_FLAGS = 0x206,
    UI_BUTTON_STRIDE = 12,
    UI_BUTTON_SLIDE_FRAMES = 7
};
enum UiSlidingButtonFlags {
    UI_BUTTON_SLIDE_COMPLETE = 1,
    UI_BUTTON_HIGHLIGHTED = 2,
    UI_BUTTON_HIGHLIGHT_PULSE = 4
};

/* Stream resynchronization uses two borrowed data/length buffer descriptors. */
/* Audio decode pump counters are sample counts; stream buffers carry address/byte-length pairs. */
enum AudioDecodePumpLayout {
    AUDIO_PUMP_DECODER = 0, AUDIO_PUMP_SOURCE = 4, AUDIO_PUMP_STATE = 9,
    AUDIO_PUMP_STREAM = 0x14, AUDIO_PUMP_DECODED = 0x20,
    AUDIO_PUMP_SOURCE_BYTES = 0x24, AUDIO_PUMP_OUTPUT_SAMPLES = 0x28,
    AUDIO_PUMP_PRIOR_OUTPUT = 0x2c, AUDIO_PUMP_TOTAL_DECODED = 0x30,
    AUDIO_PUMP_LOOPING = 0x38, AUDIO_PUMP_NOTIFY_SAMPLE = 0x3c,
    AUDIO_PUMP_NOTIFY_PROGRESS = 0x40, AUDIO_PUMP_NOTIFY_CALLBACK = 0x4c,
    AUDIO_PUMP_NOTIFY_ARGUMENT = 0x50, AUDIO_PUMP_OUTPUT_CALLBACK = 0x54,
    AUDIO_PUMP_OUTPUT_ARGUMENT = 0x58, AUDIO_PUMP_PRIMING_SAMPLES = 480,
    AUDIO_PUMP_FINISHED = 3,
    AUDIO_PUMP_READING_HEADER = 1,
    AUDIO_PUMP_DECODING = 2, AUDIO_PUMP_MIN_HEADER_BYTES = 0x24,
 AUDIO_PUMP_SIZE = 0x5c, AUDIO_PUMP_SOURCE_WORK_SIZE = 0x34,
 AUDIO_PUMP_DECODER_WORK_SIZE = 0x1250, AUDIO_PUMP_VALID = 8,
 AUDIO_PUMP_STREAM_COUNT = 10, AUDIO_PUMP_INPUT_STREAM = 0x10
};
enum StreamResyncLayout {
    STREAM_RESYNC_DECODER = 4,
    STREAM_RESYNC_SOURCE = 0x14,
    STREAM_RESYNC_PLAYBACK_VALUE = 0x48,
    STREAM_RESYNC_ENABLED = 0x98,
    STREAM_RESYNC_CONSUMED = 0xa4
};

/* Sliding notification banner embedded in the UI manager at 0x53ba. */
typedef struct UiNotificationState {
    u8 pad[0x53ba];
    s16 kind, x, slideStartX;
    u8 pad_c0[0xf];
    u8 pendingKind;
    s16 flags, timer;
} UiNotificationState;
enum UiNotificationAction {
    UI_NOTICE_SHOW = 1, UI_NOTICE_DISMISS = 2, UI_NOTICE_HIDE = 3,
    UI_NOTICE_OFFSCREEN_X = 260
};
enum UiNotificationFlags {
    UI_NOTICE_VISIBLE = 1,
    UI_NOTICE_SLIDING = 8,
    UI_NOTICE_ENTERING = 0x10,
    UI_NOTICE_PENDING = 0x20,
    UI_NOTICE_PERSISTENT = 0x40
};

/* Scroll-list button bindings are stored as two packed halfword triples. */
typedef struct UiScrollButtonBinding {
    u16 id;
    s16 dir;
    u16 mask;
} UiScrollButtonBinding;
typedef struct UiScrollButtonTable { u16 v[6]; } UiScrollButtonTable;
enum UiScrollListLayout {
    UI_SCROLL_CHILDREN = 0x30,
    UI_SCROLL_X = 0x34, UI_SCROLL_Y = 0x36,
    UI_SCROLL_RIGHT_OFFSET = 0x52, UI_SCROLL_BOTTOM_OFFSET = 0x54,
    UI_SCROLL_CHILD_WIDTH = 0x3e, UI_SCROLL_CHILD_HEIGHT = 0x40,
    UI_SCROLL_THUMB_MIN_HEIGHT = 12, UI_SCROLL_THUMB_CHILD = 2,
    UI_SCROLL_TOP_CHILD = 1, UI_SCROLL_THUMB_CHILDREN = 0x30,
    UI_SCROLL_SELECTION = 0x3a,
    UI_SCROLL_PREVIOUS_SELECTION = 0x3c,
    UI_SCROLL_FIRST_VISIBLE = 0x3e,
    UI_SCROLL_VISIBLE_COUNT = 0x40,
    UI_SCROLL_ITEM_COUNT = 0x42,
    UI_SCROLL_SELECTION_CHANGED = 0x44,
    UI_SCROLL_MOVED = 0x45,
    UI_SCROLL_ACTION = 0x56,
    UI_SCROLL_DRAG_START_X = 0x58,
    UI_SCROLL_DRAG_START_Y = 0x5a,
    UI_SCROLL_TOUCH_START_X = 0x5c,
    UI_SCROLL_TOUCH_START_Y = 0x5e
};
enum UiScrollAction {
    UI_SCROLL_NONE = 0,
    UI_SCROLL_NEXT = 1,
    UI_SCROLL_PREVIOUS = 2
};

/* Archive command dispatch uses the FSFile request and archive procedure table. */
/* Item CSV records have a common prefix and category-specific payloads. */
/* Battle sprite resource selection and two-entry animation flag groups. */
enum BattleSpriteResourceKind {
    BATTLE_SPRITE_NORMAL = 0,
    BATTLE_SPRITE_BOSS = 1
};
typedef struct {
    u8 flags;
    u8 pad;
    u16 index;
} BattleSpriteFramePair;

enum ItemRecordLayout {
    ITEM_RECORD_ID = 4,
    ITEM_RECORD_CATEGORY = 6,
    ITEM_RECORD_PAYLOAD = 0x14,
    ITEM_DATABASE_ALL_ITEMS = 4,
    ITEM_CATEGORY_IDS_001_051 = 0,
    ITEM_CATEGORY_IDS_101_200 = 1,
    ITEM_CATEGORY_IDS_201_271 = 2,
    ITEM_CATEGORY_IDS_301_425 = 3,
    ITEM_CATEGORY_IDS_520_620 = 4,
    ITEM_CATEGORY_IDS_701_798 = 5,
    ITEM_CATEGORY_IDS_801_900 = 6,
    ITEM_CATEGORY_INVALID = 0xff
};
typedef struct {
    s32 x;
    s32 y;
    s32 z;
    u8 pad0c[4];
    s16 scaleX;
    s16 scaleY;
    s32 fxScaleX;
    s32 fxScaleY;
    u8 pad1c[0x10];
    u16 speed;
    u8 pad2e[2];
    s32 active;
} DriftingFxParticle;

typedef struct {
    s32 x;
    s32 y;
    u8 pad08[0x24];
    u32 frame;
    u16 timer;
    u16 timer2;
    u16 state;
    u8 pad36[0x12];
    s32 finished;
} DriftingFxState;

/* Battle flow retains its prior state when entering a new state. */
enum BattleFlowLayout {
    BATTLE_CONTROL_FLAGS_OFFSET = 0x7c,
BATTLE_FLOW_PREVIOUS_STATE = 0x6e,
    BATTLE_FLOW_TIMER = 4,
    BATTLE_FLOW_ACTOR_UNIT = 0x118,
    BATTLE_FLOW_TURN_NODE_NEXT = 0x1c
};
/* Returning battle effects retrace their velocity for the elapsed outbound frames. */
/* Word indices preserve the field actor's current, base, and trial position vectors. */
enum FieldGroundMotionWord {
    FIELD_GROUND_X = 0, FIELD_GROUND_Y = 1, FIELD_GROUND_Z = 2,
    FIELD_GROUND_BASE_X = 3, FIELD_GROUND_BASE_Z = 5,
    FIELD_GROUND_STEP_X = 12, FIELD_GROUND_STEP_Z = 14,
    FIELD_GROUND_HEIGHT = 20, FIELD_GROUND_CELL_HEIGHT = 31,
    FIELD_GROUND_SAVED_TRIAL_X = 53, FIELD_GROUND_SAVED_TRIAL_Z = 55,
    FIELD_GROUND_TRIAL_X = 56, FIELD_GROUND_TRIAL_Y = 57, FIELD_GROUND_TRIAL_Z = 58
};
enum FieldGroundMotionLimits {
    FIELD_GROUND_MAX_STEP_HEIGHT = 18, FIELD_GROUND_CORNER_STEP = 0x4000,
    FIELD_GROUND_LAST_CELL = 0x58be0
};
enum BattleReturnMotionLayout {
    BATTLE_RETURN_VELOCITY_X = 0x30, BATTLE_RETURN_VELOCITY_Y = 0x34,
    BATTLE_RETURN_VELOCITY_Z = 0x38, BATTLE_RETURN_EFFECT_DATA = 0x19c,
    BATTLE_RETURN_DELETE_PENDING = 0xa5,
    BATTLE_RETURN_PRIMARY_ID_BASE = 600, BATTLE_RETURN_TRAIL_ID_BASE = 1100,
    BATTLE_RETURN_TRAIL_COUNT = 7
};
/* Action setup selects a queued command or substitutes the battle's fallback action. */
enum BattleActionSetupLayout {
    BATTLE_SETUP_OVERRIDE_FLAGS = 0x76, BATTLE_SETUP_OVERRIDE = 0x78,
    BATTLE_SETUP_QUEUE_INDEX = 0x52, BATTLE_SETUP_QUEUE_NODE = 0xc,
    BATTLE_SETUP_UNIT = 0x118, BATTLE_SETUP_MOTION = 0x120,
    BATTLE_SETUP_FALLBACK_ACTION = 0x148, BATTLE_SETUP_UNIT_STATUS = 0x78,
    BATTLE_SETUP_ACTION_MOTION_ID = 0x18,
    BATTLE_SETUP_QUEUE_SPECIAL = 0x200
};
/* Unit buff records combine a percentage and a flat stat adjustment. */
enum BattleUnitBuffLayout {
    BATTLE_UNIT_BUFF_LIST = 0xc0,
    BATTLE_BUFF_PERCENT = 2, BATTLE_BUFF_FLAT = 4, BATTLE_BUFF_UNK_06 = 6,
    BATTLE_BUFF_NEXT = 0xc
};
enum BattleActionContextLayout {
    BATTLE_ACTOR_ACTION_CONTEXT = 0x128,
    /* Actor references cleared when a participant leaves an action. */
    BATTLE_ACTION_ACTOR_REFERENCE_0 = 0, BATTLE_ACTION_TARGET_ACTOR = 4,
    BATTLE_ACTION_PHASE = 0x1c,
    BATTLE_ACTION_SKILL = 8, BATTLE_ACTION_TARGET_DATA = 0xc,
    BATTLE_ACTION_ARGUMENT_0 = 0x30, BATTLE_ACTION_TRIGGER_ID = 0x34,
    BATTLE_ACTION_RECOVERY_TIMER = 0x14,
    BATTLE_ACTION_NEXT_STATE = 0x24,
    /* Action dispatcher states that do not block the end-of-action transition. */
    BATTLE_ACTION_INACTIVE = 0, BATTLE_ACTION_WAIT_FOR_OTHERS = 9998,
    BATTLE_ACTION_SOUND_ID = 0x90
};
/* Field menu text slots own a window, a task, and a text-reader context. */
enum FieldMenuTextLayout {
    FIELD_MENU_TEXT_BANKS = 0x9c,
    FIELD_MENU_TEXT_WINDOWS = 0xb4,
    FIELD_MENU_TEXT_TASKS = 0xb8,
    FIELD_MENU_TEXT_READERS = 0xec,
    FIELD_MENU_TEXT_STRIDE = 0x50,
    FIELD_MENU_TEXT_DEPTH = 0x2bc000,
    FIELD_MENU_TEXT_LEFT = 0,
    FIELD_MENU_TEXT_RIGHT = 1,
    FIELD_MENU_TEXT_CENTER = 2
};
/* Entry-detail text uses two centered headings and up to two wrapped description blocks. */
enum EntryDetailTextLayout {
    ENTRY_DETAIL_HEADING_OBJECT = 0x340, ENTRY_DETAIL_SUBHEADING_OBJECT = 0x3e0,
    ENTRY_DETAIL_EXTRA_TEXT = 0x394, ENTRY_DETAIL_PALETTE = 0x18,
    ENTRY_DETAIL_HEADING_SLOT = 9, ENTRY_DETAIL_SUBHEADING_SLOT = 11,
    ENTRY_DETAIL_BODY_SLOT = 8, ENTRY_DETAIL_EXTRA_SLOT = 10,
    ENTRY_DETAIL_CENTER_X = 64, ENTRY_DETAIL_BODY_X = 23,
    ENTRY_DETAIL_HEADING_Y = 11, ENTRY_DETAIL_SUBHEADING_Y = 33,
    ENTRY_DETAIL_BODY_Y = 60, ENTRY_DETAIL_EXTRA_BOTTOM = 116,
    ENTRY_DETAIL_LINE_HEIGHT = 14, ENTRY_DETAIL_HEADING_Z = 70,
    ENTRY_DETAIL_BODY_Z = 20, ENTRY_DETAIL_HEADING_FONT = 7,
    ENTRY_DETAIL_SUBHEADING_FONT = 8, ENTRY_DETAIL_BODY_FONT = 9,
    ENTRY_DETAIL_CENTER_ALIGN = 1, ENTRY_DETAIL_WRAP_ALIGN = 3
};
/* Stream-player control flags and volume controls; unconfirmed fields retain offset names. */
typedef struct SoundStreamPlayerState {
    u8 unk_000[0x118];
    s32 active:1; s32 playing:1; s32 startPending:1; s32 stopAfterFade:1;
    s32 unk_11c, unk_120;
    u8 unk_124[0x30];
    void **handle;
    s32 unk_158, volume, initialVolume, appliedDecibels;
    u8 unk_168[0x14];
} SoundStreamPlayerState;
/* Nibble-scanned audio stream markers and the scanner's result codes. */
/* Native filesystem read request fields; configuration indexes address u32 words. */
enum NativeFileReadLayout {
    NATIVE_FILE_HANDLE = 0x4c, NATIVE_FILE_READ_STATE = 0x50,
    NATIVE_FILE_READ_BUFFER = 0x54, NATIVE_FILE_BLOCK_BYTES = 0x58,
    NATIVE_FILE_READ_BYTES = 0x74, NATIVE_FILE_READ_STARTED = 2,
    NATIVE_FILE_READ_IDLE = 0, NATIVE_FILE_COMPLETED = 1,
    NATIVE_FILE_COMPLETION_FLAG = 1, NATIVE_FILE_BLOCK_POSITION = 0x64,
    NATIVE_FILE_COMPLETED_BYTES = 0x68, NATIVE_FILE_PENDING_BYTES = 0x6c,
    NATIVE_FILE_HANDLE_FLAGS = 0xc, NATIVE_FILE_HANDLE_BUSY = 1,
    NATIVE_FILE_SYNC_READ_WORD = 0x1cc, NATIVE_FILE_READ_DISABLED_WORD = 0x1cd
};
enum AudioBitstreamMarker {
    AUDIO_BITS_SYNC_MASK = 0xfff, AUDIO_BITS_SYNC_MARKER = 0xfff,
    AUDIO_BITS_END_MARKER = 0x8001000c,
    AUDIO_BITS_FOUND_SYNC = 1, AUDIO_BITS_FOUND_END = 2,
    AUDIO_BITS_EXHAUSTED = -1
};
/* Queued stream work records identify their owning player after the list links. */
enum SoundStreamWorkLayout { SOUND_STREAM_WORK_PLAYER = 8 };
enum SoundStreamUpdateConstants {
    SOUND_STREAM_PLAYER_COUNT = 4, SOUND_STREAM_VOLUME_FADE_OFFSET = 0xf0,
    SOUND_STREAM_STOP_CALLBACK = 0x178, SOUND_STREAM_WORKER_MUTEX = 0x10c8,
    SOUND_STREAM_RELEASE_CALLBACK = 0x170, SOUND_STREAM_WORKER_QUEUE = 0x10e0,
    SOUND_STREAM_CHANNEL_REFERENCES = 0x128
};
/* Stream player status uses signed one-bit fields in the original library ABI. */
typedef struct SoundStreamPlayerStatus {
    u8 unk_00[0x118];
    s32 allocated : 1;
    s32 playing : 1;
    s32 unk_bit2 : 1;
    s32 fadingOut : 1;
} SoundStreamPlayerStatus;
/* Expandable heap block sizes exclude the header; regions have an exclusive end. */
typedef struct ExpHeapFreeBlock {
    u16 signature;
    u16 attribute;
    u32 blockSize;
    struct ExpHeapFreeBlock *prev;
    struct ExpHeapFreeBlock *next;
} ExpHeapFreeBlock;
/* Both free and used block chains have a head and tail, with links in each header. */
typedef struct ExpHeapBlockList {
    ExpHeapFreeBlock *head;
    ExpHeapFreeBlock *tail;
} ExpHeapBlockList;
/* Emulator sound support query port and request code. */
enum EmulatorSoundQuery {
    EMULATOR_SOUND_QUERY_PORT = 0x04fff200,
    EMULATOR_SOUND_QUERY = 0x10
};
typedef struct ExpHeapRegion {
    u8 *start;
    u8 *end;
} ExpHeapRegion;
/* Expandable heap's free and allocated block lists follow its common header. */
enum ExpHeapListLayout {
    EXP_HEAP_FREE_LIST_OFFSET = 0x24,
    EXP_HEAP_USED_LIST_OFFSET = 0x2c
};
/* Texture rotation keys store signed sine then cosine in one packed word. */
typedef struct TextureRotationKey { s16 sine, cosine; } TextureRotationKey;
enum TextureAnimationTrackFlags {
    TEXTURE_TRACK_CONSTANT = 0x20000000,
    TEXTURE_TRACK_RATE_MASK = 0xc0000000,
    TEXTURE_TRACK_HALF_RATE = 0x40000000,
    TEXTURE_TRACK_S16_SAMPLES = 0x10000000
};
/* Material-color animation offsets and packed geometry-command fields. */
enum MaterialColorAnimationLayout {
    MATERIAL_ANM_FRAME = 0, MATERIAL_ANM_RESOURCE = 8,
    MATERIAL_RES_FRAME_COUNT = 4, MATERIAL_RES_DICTIONARY = 8,
    MATERIAL_RES_ENTRY_COUNT = 9, MATERIAL_RES_ENTRY_OFFSET = 14,
    MATERIAL_TRACK_DIFFUSE = 0, MATERIAL_TRACK_AMBIENT = 4,
    MATERIAL_TRACK_SPECULAR = 8, MATERIAL_TRACK_EMISSION = 12,
    MATERIAL_TRACK_ALPHA = 16,
    MATERIAL_RESULT_DIFFUSE_AMBIENT = 4,
    MATERIAL_RESULT_SPECULAR_EMISSION = 8,
    MATERIAL_RESULT_POLYGON_ATTR = 12,
    MATERIAL_COLOR_COMMAND_FLAG = 0x8000,
    MATERIAL_POLYGON_ALPHA_MASK = 0x1f0000
};
/* Compressed material-color tracks: constants or RGB555 samples at full, half, or quarter rate. */
enum MaterialColorTrackConstants {
    MATERIAL_COLOR_CONSTANT = 0x20000000,
    MATERIAL_COLOR_HALF_RATE = 0x40000000,
    MATERIAL_COLOR_RATE_MASK = 0xc0000000,
    MATERIAL_COLOR_LAST_FRAME_MASK = 0x1fff0000,
    RGB555_RED_BLUE_MASK = 0x7c1f,
    RGB555_GREEN_MASK = 0x03e0
};
/* Save selection displays three slots or a single enlarged selected slot. */
typedef struct SavePanelIdTable { u16 v[4]; } SavePanelIdTable;
/* Save-menu sprite templates contain fourteen halfwords per entry. */
typedef struct SaveMenuBaseSpriteTable { s16 entries[12][14]; } SaveMenuBaseSpriteTable;
typedef struct SaveMenuRowSpriteTable { s16 entries[11][14]; } SaveMenuRowSpriteTable;
enum SaveMenuSpriteTemplateWord {
    SAVE_SPRITE_SOURCE_X = 0, SAVE_SPRITE_SOURCE_Y = 1,
    SAVE_SPRITE_SOURCE_WIDTH = 2, SAVE_SPRITE_SOURCE_HEIGHT = 3,
    SAVE_SPRITE_WIDTH = 4, SAVE_SPRITE_HEIGHT = 5,
    SAVE_SPRITE_X = 6, SAVE_SPRITE_Y = 7, SAVE_SPRITE_TEXTURE_INDEX = 8,
    SAVE_SPRITE_DRAW_MODE = 9, SAVE_SPRITE_LIST = 10,
    SAVE_SPRITE_ID = 11, SAVE_SPRITE_OPTION = 12
};
enum SaveMenuSpriteCreation {
    SAVE_SPRITE_OBJECT_SIZE = 0x34, SAVE_SPRITE_BASE_COUNT = 12,
    SAVE_SPRITE_ROW_COUNT = 4, SAVE_SPRITE_ROW_PIECES = 11,
    SAVE_SPRITE_ROW_HEIGHT = 48, SAVE_SPRITE_ROW_ID_STRIDE = 100,
    SAVE_SPRITE_BASE_TEXTURE = 101, SAVE_SPRITE_ROW_TEXTURE = 111
};
/* Save-menu cleanup owns four lists, text windows, and resource handles. */
enum SaveMenuResourceLayout {
    SAVE_MENU_UPDATE_TASK = 4, SAVE_MENU_DRAW_TASK = 0x18,
    SAVE_MENU_LATE_DRAW_TASK = 0x2c,
    SAVE_MENU_RESOURCE_HANDLES = 0x40,
    SAVE_MENU_TEXT_WINDOWS = 0x60, SAVE_MENU_TEXT_ANIMATIONS = 0x64,
    SAVE_MENU_TEXT_STRIDE = 0x50,
    SAVE_MENU_SLOT_WINDOWS = 0x560, SAVE_MENU_SLOT_ANIMATIONS = 0x564,
    SAVE_MENU_SLOT_STRIDE = 0x64,
    SAVE_MENU_SLOT_REQUEST = 0x598,
    SAVE_MENU_SLOT_X = 0x5b0, SAVE_MENU_SLOT_Y = 0x5b2,
    SAVE_MENU_SLOT_Z = 0x5b4,
    SAVE_MENU_PANELS = 0x6f0, SAVE_MENU_PANEL_RESOURCE = 0x700,
    SAVE_MENU_SLOT_RESOURCE = 0x704,
    SAVE_MENU_LIST_0 = 0x740, SAVE_MENU_LIST_1 = 0x74c,
    SAVE_MENU_LIST_2 = 0x758, SAVE_MENU_LIST_3 = 0x764
};
enum SavePanelLayout {
    SAVE_PANEL_OCCUPIED = 0x5b8,
    SAVE_PANEL_STRIDE = 100,
    SAVE_PANEL_LABELS = 0x6f0,
    SAVE_PANEL_SELECTED_SLOT = 0x708,
    SAVE_PANEL_LARGE_VISIBLE = 0x6e4
};
/* Row-major affine matrix: three basis rows followed by the translation row, all Q20.12. */
/* Row-major 3 by 3 basis matrix with signed Q20.12 elements. */
typedef struct FxMatrix33 { s32 v[9]; } FxMatrix33;
typedef struct FxAffineMatrix43 { s32 v[12]; } FxAffineMatrix43;
enum FxMatrixConstants { FX_MATRIX_FRACTION_BITS = 12, FX_MATRIX_ROUND = 0x800 };
/* Result entry accumulates eight level-up stat gains beginning at byte 0x1a. */
typedef struct LevelUpStatGains { u8 unk_00[0x1a]; s16 gain[8]; } LevelUpStatGains;
enum CharacterGrowthLayout {
    CHARACTER_GROWTH_ID = 0x42,
    CHARACTER_GROWTH_LEVEL = 0x43,
    CHARACTER_GROWTH_SKILLS = 0x4e,
    CHARACTER_GROWTH_SPECIAL_SKILLS = 0x6c,
    CHARACTER_GROWTH_SKILL_CAPACITY = 30,
    CHARACTER_GROWTH_SPECIAL_CAPACITY = 15
};
/* Touch selection state keeps a repeat countdown at byte 0x47. */
/* Four HUD elements are initialized from eleven signed halfwords each. */
typedef struct HudElementInitTable { s16 field[44]; } HudElementInitTable;
enum HudElementInitConstants { HUD_INITIAL_ELEMENT_COUNT = 4, HUD_ELEMENT_INIT_STRIDE = 11 };
enum UiTouchRepeatConstants {
    UI_TOUCH_REPEAT_COUNTDOWN = 0x47,
    UI_TOUCH_REPEAT_DELAY = 12,
    UI_TOUCH_ACTIVE_FLAG = 0x10,
    UI_TOUCH_SELECTION_FLAG = 2
};
enum FSCommandDispatchConstants {
    FS_COMMAND_COUNT = 35,
    FS_RESULT_SUCCESS = 0, FS_RESULT_BUSY = 2,
    FS_RESULT_CANCELED = 3, FS_RESULT_ERROR = 6,
    FS_FILE_BUSY = 1, FS_FILE_CANCEL_REQUESTED = 2,
    FS_ARCHIVE_CANCEL_PENDING = 0x20, FS_FILE_RESULT_OFFSET = 20,
    FS_ARCHIVE_QUEUE_OFFSET = 8, FS_ARCHIVE_FLAGS_OFFSET = 20,
    FS_ARCHIVE_RUNNING = 0x10, FS_ARCHIVE_UNLOADING = 0x80,
    FS_RESULT_UNSUPPORTED = 4,
    FS_RESULT_ASYNC = 0x100,
    FS_FILE_SYNC = 4,
    FS_FILE_OPERATING = 0x40,
    FS_FILE_COMMAND_SHIFT = 8, FS_FILE_COMMAND_MASK = 0xff,
    FS_FILE_ARCHIVE_OFFSET = 8,
    FS_FILE_WORK_BYTES = 0x5c,
    FS_FILE_FLAGS_OFFSET = 0xc,
    FS_FILE_ARGUMENTS_OFFSET = 0x10,
    FS_ARCHIVE_PROCEDURES_OFFSET = 0x24,
    FS_ARCHIVE_LAST_COMMAND_OFFSET = 0x18,
    FS_ARCHIVE_LAST_RESULT_OFFSET = 0x1c,
    FS_FILE_WAIT_QUEUE_OFFSET = 0x18,
    FS_FILE_COMPLETION_CLEAR_FLAGS = 0xcf,
    FS_FILE_INITIAL_COMMAND = FS_COMMAND_COUNT << FS_FILE_COMMAND_SHIFT
};

/* Buffered file reader uses 2 KiB sectors and a vtable-backed destination queue. */
/* Event script tasks retain raw offsets where related object types remain unknown. */
/* Geometry command payloads use signed halfword coordinates and dimensions. */
typedef struct BattleUiTexturedQuad { s16 v[10]; } BattleUiTexturedQuad;
/* Geometry lookup tables cleared together during renderer initialization. */
enum G3LookupTableReset {
    G3_EDGE_COLOR_TABLE = 0x04000330,
    G3_EDGE_COLOR_BYTES = 0x10,
    G3_FOG_AND_TOON_TABLES = 0x04000360,
    G3_FOG_AND_TOON_BYTES = 0x60,
    G3_SHININESS_COMMAND = 0x040004d0,
    G3_SHININESS_WORD_COUNT = 0x20
};
/* Texture rectangle, screen translation, and optional scaled dimensions. */
typedef struct BattleUiSpriteQuad {
    s16 flags, textureX, textureY, textureWidth, textureHeight;
    s16 x, y, z, width, height;
} BattleUiSpriteQuad;
/* Category icons occupy a three-column atlas with a selected texture variant. */
enum MenuCategoryIconLayout {
    MENU_CATEGORY_ICON_COLUMNS = 3,
    MENU_CATEGORY_ICON_WIDTH = 18,
    MENU_CATEGORY_ICON_HEIGHT = 19,
    MENU_CATEGORY_ICON_TEXTURE = 0x2d,
    MENU_CATEGORY_ICON_SELECTED_TEXTURE = 0x2e
};
/* Field subscreen resources are grouped by twenty map IDs. */
enum FieldSubscreenResourceLayout {
    FIELD_SUBSCREEN_MAP_ID = 0x72, FIELD_SUBSCREEN_MAPS_PER_AREA = 20,
    FIELD_SUBSCREEN_RESOURCE_SIZE = 0x11c,
    FIELD_SUBSCREEN_RESOURCE_LINK = 0x114,
    FIELD_SUBSCREEN_CHARACTER_SLOT = 0x100,
    FIELD_SUBSCREEN_PALETTE_SLOT = 0x102,
    FIELD_SUBSCREEN_PARTY_SIZE = 3
};
enum PartyVitalsLayout {
    PARTY_CURRENT_HP = 0x10, PARTY_MAX_HP = 0x12,
    PARTY_CURRENT_MP = 0x14, PARTY_MAX_MP = 0x16,
    PARTY_BONUS_HP = 0x24, PARTY_BONUS_MP = 0x26
};
typedef struct BattleUiColorQuad { s16 v[7]; } BattleUiColorQuad;
/* Packed twelve-halfword templates expand into 44-byte result-screen entries. */
typedef struct BattleResultsRowTemplates { s16 data[300]; } BattleResultsRowTemplates;
/* Owned resources and task records in the battle-results controller. */
enum BattleResultsCleanupLayout {
    BATTLE_RESULTS_PARTY_ENTRIES = 0x6d4, BATTLE_RESULTS_REWARD_ENTRIES = 0x6ec,
    BATTLE_RESULTS_LIST_708 = 0x708, BATTLE_RESULTS_WIDGETS = 0x718,
    BATTLE_RESULTS_WIDGET_COUNT = 7,
    BATTLE_RESULTS_PANELS_A = 0x6a4, BATTLE_RESULTS_PANELS_B = 0x6bc,
    BATTLE_RESULTS_PANEL_COUNT = 5, BATTLE_RESULTS_MAIN_PANEL = 0x6a0,
    BATTLE_RESULTS_PANEL_794 = 0x794, BATTLE_RESULTS_PANEL_798 = 0x798,
    BATTLE_RESULTS_WIDGET_79C = 0x79c, BATTLE_RESULTS_WIDGET_7A0 = 0x7a0,
    BATTLE_RESULTS_WIDGET_7A4 = 0x7a4,
    BATTLE_RESULTS_TASK_14 = 0x14, BATTLE_RESULTS_TASK_28 = 0x28,
    BATTLE_RESULTS_PARTY_WIDGET = 0x30,
    UI_WIDGET_DESTROY_CALLBACK = 12,
    BATTLE_RESULTS_SAVED_FLAG = 0x140, BATTLE_RESULTS_SAVED_142 = 0x142,
    BATTLE_RESULTS_SAVED_144 = 0x144
};
enum BattleResultsEntryLayout {
    BATTLE_RESULTS_SELECTION_FLAGS = 0x738,
BATTLE_RESULTS_FLAGS_RESET = 0, BATTLE_RESULTS_FLAGS_SET = 1,
BATTLE_RESULTS_FLAGS_CLEAR = 2, BATTLE_RESULTS_FLAGS_TEST = 3,
BATTLE_RESULTS_ENTRY_LIST = 0x704,
    BATTLE_RESULTS_ROW_TEMPLATE_COUNT = 25,
    BATTLE_RESULTS_TEMPLATE_STRIDE = 12,
    BATTLE_RESULTS_ENTRY_SIZE = 44,
    BATTLE_RESULTS_ENTRY_ID = 0, BATTLE_RESULTS_ENTRY_NEXT = 0x28,
    BATTLE_RESULTS_LIST_BYTES = 0xc, BATTLE_RESULTS_ENTRY_LINK = 0x24,
    BATTLE_RESULTS_ENTRY_ALPHA = 32
};
/* Byte offsets in a party member's animated experience result. */
/* Shared counters used while showing the level-up transition. */
enum BattleResultsLevelAnimationLayout {
    BATTLE_RESULTS_LEVEL_FRAME = 0x69a,
    BATTLE_RESULTS_LEVEL_PROGRESS = 0x69c,
    BATTLE_RESULTS_UNK_5A = 0x5a,
    BATTLE_RESULTS_LEVEL_FRAME_COUNT = 4,
    BATTLE_RESULTS_LEVEL_PROGRESS_STEP = 32,
    BATTLE_RESULTS_LEVEL_PROGRESS_MAX = 100,
    BATTLE_RESULTS_LEVEL_DELAY = 60,
    BATTLE_RESULTS_PHASE_APPLY_LEVELS = 5
};
enum BattleResultsExperienceLayout {
    RESULT_EXP_TOTAL = 4, RESULT_EXP_PENDING = 8, RESULT_EXP_DEFERRED = 12,
    RESULT_LEVEL = 16, RESULT_LEVEL_FLAGS = 18, RESULT_EXP_ANIMATED = 20,
    RESULT_FLASH_STATE = 0x2a, RESULT_FLASH_INTENSITY = 0x2c,
    RESULT_NEXT = 0x38, RESULT_LEARNED_SKILLS = 0x3c,
    BATTLE_RESULTS_EXP_THRESHOLDS = 0x64,
    BATTLE_RESULTS_PARTY_COUNT = 0x694, BATTLE_RESULTS_PHASE_COUNTER = 0x698,
    BATTLE_RESULTS_LEVEL_TRANSITION_FLAGS = 0x696
};
/* Nitro 3D resource-file signatures, stored little-endian. */
/* TimeMove information-panel variants and byte offsets. */
enum TimeMoveInfoPanelMode {
    TIME_MOVE_PANEL_COUNT = 13, TIME_MOVE_PANELS_OFFSET = 0xe4,
    TIME_MOVE_INFO = 0, TIME_MOVE_BASE_TITLE = 1,
    TIME_MOVE_BASE_EPISODE_A = 2, TIME_MOVE_BASE_EPISODE_B = 3,
    TIME_MOVE_EVENT_TITLE = 4, TIME_MOVE_DESCRIPTION = 5
};
enum TimeMoveInfoPanelLayout {
    TIME_MOVE_PANEL_WIDGET = 4, TIME_MOVE_PANEL_SCROLL_TASK = 0xc,
    TIME_MOVE_PANEL_SCROLL_DATA = 0x40, TIME_MOVE_PANEL_FLAGS = 0x5c,
    UI_TEXTURE_POSITION_X = 0x44, UI_TEXTURE_POSITION_Y = 0x48,
    UI_TEXTURE_POSITION_Z = 0x4c
};
/* Cartridge bus registers and the boot-copied ROMCTRL timing value. */
#define CARD_BOOT_ROMCTRL 0x02fffe60
#define CARD_ROMCTRL_BUSY 0x80000000
#define CARD_ROMCTRL_DATA_READY 0x800000
#define CARD_ROMCTRL_BLOCK_SIZE_MASK 0x07000000U
#define CARD_ROMCTRL_READ_512 0xa1000000U
enum CardPolledReadConstants {
    CARD_AUXSPICNT_HIGH = 0x040001a1, CARD_BUS_ENABLE = 0x80,
    CARD_ROMCTRL_REGISTER = 0x040001a4, CARD_COMMAND_REGISTER = 0x040001a8,
    CARD_DATA_REGISTER = 0x04100010, CARD_ROM_SECTOR_BYTES = 0x200,
    CARD_ROM_SECTOR_MASK = 0x1ff
};
enum CardVerificationConstants {
    CARD_VERIFY_SECTOR_BYTES = 0x200,
    CARD_VERIFY_SECTOR_COUNT = 3,
    CARD_ROMCTRL_OFFSET = 0x1a4,
    CARD_COMMAND_OFFSET = 0x1a8,
    CARD_READ_COMMAND = 0xb7,
    CARD_EXMEMCNT_OFFSET = 0x204,
    CARD_DATA_OFFSET = 0x100010
};
enum Nitro3dResourceSignature {
    NITRO3D_BMD0 = 0x30444d42, NITRO3D_BTX0 = 0x30585442,
    NITRO3D_BCA0 = 0x30414342, NITRO3D_BMA0 = 0x30414d42,
    NITRO3D_BTA0 = 0x30415442, NITRO3D_BVA0 = 0x30415642,
    NITRO3D_BTP0 = 0x30505442
};
enum BattleResultsConstants {
    BATTLE_RESULTS_MAX_LEVEL = 99,
    BATTLE_RESULTS_ROW_HEIGHT = 56,
    BATTLE_REWARD_VISIBLE_ROWS = 7,
    BATTLE_REWARD_ROW_HEIGHT = 19,
    BATTLE_REWARD_MAX_DISPLAY_COUNT = 99
};

/* Runtime decimal value: sign, decimal exponent, and up to 32 unpacked digits. */
typedef struct RuntimeDecimal {
    u8 sign;
    u8 padding;
    s16 exponent;
    u8 length;
    u8 digits[32];
} RuntimeDecimal;

/* Byte offsets retained for the partially understood field controller. */
enum FieldSceneCleanupLayout {
    FIELD_SCENE_OWNED_LIST = 0x8ac, FIELD_SCENE_LIST_384 = 0x384,
    FIELD_SCENE_FLAGS = 0x36e, FIELD_SCENE_BUFFER = 0x3a8,
    FIELD_SCENE_ACTOR_MANAGER = 0x80, FIELD_SCENE_WIDGET = 0x78,
    FIELD_SCENE_ACTIVE = 0x36c
};
enum FieldControllerLayout {
    FIELD_CONTROLLER_MODE = 0x10,
    FIELD_CONTROLLER_SELECTED_ACTOR = 0x88,
    FIELD_CONTROLLER_HUD_FLAGS = 0x3ac,
    FIELD_MAP_PLAYER_X = 0x58d28, FIELD_MAP_PLAYER_Y = 0x58d2c,
    FIELD_MAP_PLAYER_Z = 0x58d30,
    FIELD_CONTROLLER_TRANSITION = 0xc,
    FIELD_CONTROLLER_PLAYER = 0x68,
    FIELD_CONTROLLER_OBJECT_ACTION = 0x368,
    FIELD_CONTROLLER_OBJECT_ACTION_ID = 0x36a,
    FIELD_CONTROLLER_TOUCH_MODE = 0x6e4
};
/* Scene transition opening: source marker, spawned model, and two camera tracks. */
/* Dialogue input flags and the blinking advance prompt in its window. */
enum DialogueAdvanceLayout {
    DIALOGUE_TEXT_RUN = 0x4c, DIALOGUE_TEXT_REMAINING = 0x60,
    DIALOGUE_PAGE_INDEX = 0x100, DIALOGUE_FLAGS = 0x108,
    DIALOGUE_PROMPT_FLAGS = 0x10c, DIALOGUE_PROMPT_FRAME = 0x10e,
    DIALOGUE_INPUT_ENABLED = 1, DIALOGUE_PAGE_REVEALED = 2,
    DIALOGUE_FINISHED = 4, DIALOGUE_LAST_PAGE = 8,
    DIALOGUE_PROMPT_VISIBLE = 0x40, DIALOGUE_PROMPT_PERIOD = 30
};
enum SceneOpeningSetup {
    SCENE_OPENING_MARKER_ID = 0x3e4, SCENE_OPENING_MODEL_ID = 0x2764,
    SCENE_OPENING_INSTANCE_ID = 0x1f5,
    SCENE_OPENING_CAMERA_FRAMES = 0x96, SCENE_OPENING_TARGET_FRAMES = 0x3c
};
/* Entries used to rank each battle action group and insert bonus actions. */
/* HUD bar renderer and widget use distinct visibility fields. */
/* Main menu page is selected from a two-column grid. */
/* Audio fader curves convert full-scale gain to tenths of a decibel. */
enum AudioGainCurve {
    /* Fader states: delay, gain ramp, then completion hold. */
    AUDIO_GAIN_WORK_BYTES = 0x44,
    AUDIO_GAIN_IDLE = 0, AUDIO_GAIN_WAITING = 1,
    AUDIO_GAIN_RAMPING = 2, AUDIO_GAIN_HOLDING = 3,
    AUDIO_GAIN_STEP = 4, AUDIO_GAIN_TICK = 8,
    AUDIO_GAIN_HOLD_START = 12, AUDIO_GAIN_START_DELAY = 16,
    AUDIO_GAIN_END_DELAY = 20, AUDIO_GAIN_DB10 = 28,
    AUDIO_GAIN_CURRENT = 32, AUDIO_GAIN_TARGET_DB10 = 36,
    AUDIO_GAIN_CURVE_FIELD = 0x18,
    /* Each fade notification receives two caller-supplied pointers. */
    AUDIO_GAIN_START_CALLBACK = 0x2c, AUDIO_GAIN_START_ARGUMENT1 = 0x30,
    AUDIO_GAIN_START_ARGUMENT2 = 0x34,
    AUDIO_GAIN_END_CALLBACK = 0x38, AUDIO_GAIN_END_ARGUMENT1 = 0x3c,
    AUDIO_GAIN_END_ARGUMENT2 = 0x40,
    AUDIO_GAIN_FULL_SCALE = 3238200,
    AUDIO_GAIN_SILENCE_DB10 = -960,
    AUDIO_GAIN_CURVE_LOG = 0, AUDIO_GAIN_CURVE_LINEAR = 1,
    AUDIO_GAIN_CURVE_SINE = 2, AUDIO_GAIN_CURVE_COSINE = 3,
    AUDIO_GAIN_CURVE_EXPONENTIAL = 4
};
enum MainMenuPageLayout {
    MAIN_MENU_PAGE = 0x3f, MAIN_MENU_PAGE_STATE = 0x44,
    MAIN_MENU_HELP_PANEL = 0x68, MAIN_MENU_EXTENDED_HELP_PANEL = 0x6c,
    MAIN_MENU_CATEGORY_INPUT_DISABLED = 0x50b4,
    MAIN_MENU_SPRITE_LINK_OFFSET = 44,
    MAIN_MENU_CURSOR_ROW = 0x50d1, MAIN_MENU_CURSOR_COLUMN = 0x50d2,
    MAIN_MENU_PARTY_SELECTION = 0x50dc,
    MAIN_MENU_TEXT_FIRST = 0x2f4, MAIN_MENU_TEXT_SECOND = 0x344,
    MAIN_MENU_TEXT_THIRD = 0x394
};
enum FieldHudInitLayout {
    FIELD_HUD_TEXT_RESOURCE = 0xa8, FIELD_HUD_TEXT_RENDERER = 0x2e4,
    FIELD_HUD_TEXT_STATE = 0x2e8, FIELD_HUD_TEXT_TASK = 0x300,
    FIELD_HUD_SPRITE_LIST = 0x8c4, FIELD_HUD_NUMBER_LIST = 0x8d0,
    FIELD_HUD_SPRITE_LINK = 0x4c, FIELD_HUD_NUMBER_LINK = 0x20,
    FIELD_HUD_PARTY_LEVEL = 0x43, FIELD_HUD_GOLD = 0x28,
    FIELD_HUD_LOCATION_TEXT_ID = 0x72
};
/* HUD widget lookup compares its ID and follows the intrusive list link. */
enum PartyHudBarLayout {
    PARTY_HUD_WIDGET_NEXT = 0x3c, PARTY_HUD_WIDGET_ID = 0x48,
    PARTY_HUD_WIDGET_X = 8, PARTY_HUD_WIDGET_VISIBLE = 0x20,
    PARTY_HUD_BAR_SCALE = 0x20, PARTY_HUD_BAR_VISIBLE = 0x28
};
/* Battle queue entries retain the original request alongside its working copy. */
enum BattleQueueInsertLayout {
    BATTLE_INSERT_ACTOR = 0, BATTLE_INSERT_ARGUMENT = 4, BATTLE_INSERT_REQUEST = 8,
    BATTLE_INSERT_FLAGS = 0xe, BATTLE_INSERT_NEXT = 0x1c,
    BATTLE_INSERT_SAVED_ACTOR = 0x34, BATTLE_INSERT_SAVED_ARGUMENT = 0x38,
    BATTLE_INSERT_SAVED_REQUEST = 0x3c, BATTLE_INSERT_AUXILIARY = 0x48,
    BATTLE_INSERT_PRIORITY = 0x4c, BATTLE_INSERT_SPECIAL_REQUEST = 2,
    BATTLE_INSERT_REQUEST_KIND = 0x14, BATTLE_INSERT_UNIT_DATA = 0x118,
    BATTLE_INSERT_TIE_ORDER = 0x65, BATTLE_INSERT_QUEUE_LIST = 8
};
enum BattleActionOrderLayout {
    BATTLE_ORDER_ACTIVE_LIST = 0x48, BATTLE_ORDER_PENDING_LIST = 0x6c,
    BATTLE_ORDER_NEXT_GROUP = 0x78, BATTLE_ORDER_LAST_GROUP = 25,
    BATTLE_ORDER_PREVIEW_COUNT = 10,
    BATTLE_ORDER_DISPLAY_LIST = 8, BATTLE_ORDER_DISPLAY_TURN = 0x48,
    BATTLE_ORDER_DISPLAY_NEXT = 0x1c,
    /* Staged turns are restored to the active list after group advancement. */
    BATTLE_ORDER_STAGED_LIST = 0x54, BATTLE_ORDER_STAGED_COUNT = 0x5c,
    BATTLE_ORDER_EXCESS_LIST = 0x60, BATTLE_ORDER_SUPPRESS_EXTRA_TURNS = 0x80,
    BATTLE_EXCESS_NODE_SIZE = 0x10, BATTLE_EXCESS_ACTOR = 4,
    BATTLE_EXCESS_NEXT = 0xc, BATTLE_EXTRA_TURN_THRESHOLD = 50,
    BATTLE_ORDER_GROUP = 0, BATTLE_ORDER_RANK = 1,
    BATTLE_ORDER_OBJECT = 4, BATTLE_ORDER_SPEED = 0x10,
    BATTLE_ORDER_EXCESS_SPEED = 0x16, BATTLE_ORDER_FLAGS = 0x18,
    BATTLE_ORDER_NEEDS_NORMALIZATION = 0x1a,
    BATTLE_ORDER_PREV = 0x20, BATTLE_ORDER_NEXT = 0x24,
 BATTLE_ORDER_ENTRY_SIZE = 0x2c, BATTLE_ORDER_SPEED_JITTER = 0x12,
 BATTLE_ORDER_TIE_BREAK = 0x14, BATTLE_ORDER_BASE_SPEED = 0x28
};
/* Blink toggles actor visibility every three updates until the byte timer expires. */
enum FieldActorBlink {
    FIELD_PLAYER_ACTOR_ID = 0,
    FIELD_ACTOR_BLINK_TIMER = 0xa3,
    FIELD_ACTOR_BLINK_ACTIVE = 0x2000,
    FIELD_ACTOR_DEFAULT_BLINK_FRAMES = 45
};
enum FieldActorLayout {
    FIELD_ACTOR_FLAGS = 0xac,
    FIELD_ACTOR_MOVE_X = 0x30, FIELD_ACTOR_MOVE_Y = 0x34,
    FIELD_ACTOR_MOVE_Z = 0x38, FIELD_ACTOR_MOVE_SCALE = 0x78
};
/* Direction bits retain the camera yaw until the held direction changes. */
enum FieldMovementInput {
    FIELD_MOVE_INVALID = 1, FIELD_MOVE_LEFT = 2, FIELD_MOVE_DOWN = 4,
    FIELD_MOVE_RIGHT = 8, FIELD_MOVE_UP = 16,
    FIELD_KEY_B = 2, FIELD_KEY_RIGHT = 0x10, FIELD_KEY_LEFT = 0x20,
    FIELD_KEY_UP = 0x40, FIELD_KEY_DOWN = 0x80
};

enum FieldActionInput {
    FIELD_INPUT_A = 1,
    FIELD_INPUT_X = 0x400,
    FIELD_INPUT_R = 0x100,
    FIELD_INPUT_L = 0x200,
    FIELD_INPUT_Y = 0x800
};

/* Time travel information panel: state bytes and text layers in its owner. */
enum TimeMoveInfoLayout {
    TIME_INFO_TRANSITION = 0x3c, TIME_INFO_STATE = 0x40,
    TIME_INFO_TITLE = 0x44, TIME_INFO_DISMISSED = 0x48,
    TIME_INFO_SUBTITLE = 0x4c,
    TIME_INFO_PHASE = 0, TIME_INFO_TIMER = 2, TIME_INFO_FLAGS = 4,
    TIME_INFO_TEXT_ID = 6, TIME_INFO_SPRITE = 8,
    TIME_INFO_SPRITE_ID = 0xc, TIME_INFO_ALPHA = 0xe
};
enum TimeMoveInfoPhase {
    TIME_INFO_SETUP = 0, TIME_INFO_OPENING = 1, TIME_INFO_WAIT = 2
};
enum TimeMoveInfoFlags {
    TIME_INFO_VISIBLE = 1, TIME_INFO_TEXT_STARTED = 2, TIME_INFO_TEXT_COMPLETE = 4
};

/* Damage is split into a first hit and equal remaining hits. */
enum BattleHitFlags {
    BATTLE_HIT_LATER = 1, BATTLE_HIT_FIRST = 2,
    BATTLE_HIT_PHYSICAL = 4, BATTLE_HIT_MAGICAL = 8,
    BATTLE_HIT_ACCUMULATE = 0x10, BATTLE_HIT_APPLY_TOTAL = 0x20
};
enum BattleDamageLayout {
    BATTLE_SKILL_CATEGORY = 7, BATTLE_SKILL_DAMAGE_KIND = 0x1a,
    BATTLE_SKILL_HIT_COUNT = 0x24, BATTLE_SKILL_EFFECTS = 0x2c,
    BATTLE_DAMAGE_FIRST_HIT = 2, BATTLE_DAMAGE_LATER_HIT = 3,
    BATTLE_DAMAGE_PHYSICAL = 0, BATTLE_DAMAGE_MAGICAL = 1
};

enum BattleUnitLayout {
    BATTLE_UNIT_HP = 4, BATTLE_UNIT_MAX_HP = 8,
    BATTLE_UNIT_MP = 0xc, BATTLE_UNIT_MAX_MP = 0xe,
    BATTLE_UNIT_STATUS_LIST = 0x60
};
/* Actor fields and overlay ID ranges used when displaying a battle status. */
enum BattleStatusDisplayLayout {
    BATTLE_ACTOR_ID_OFFSET = 0x90,
    BATTLE_ACTOR_UNIT_OFFSET = 0x118,
    BATTLE_UNIT_STATUS_ICONS_OFFSET = 0xa0,
    BATTLE_STATUS_OVERLAY_ALLY_BASE = 0x190,
    BATTLE_STATUS_OVERLAY_ENEMY_BASE = 0x135
};

/* Timed status list nodes retain their successor while expiration removes them. */
/* World map point CSV rows share the same layout with time-move map points. */
/* Field ability consumes MP as the player travels and plays its shutdown effects when depleted. */
/* Timed field-object scan state and the nodes linking its actors. */
enum FieldObjectScanLayout {
    FIELD_OBJECT_SCAN_STATE = 0x10, FIELD_OBJECT_SCAN_ACTIVE = 0,
    FIELD_OBJECT_SCAN_TIMER = 2, FIELD_OBJECT_SCAN_HEAD = 4,
    FIELD_OBJECT_SCAN_PERIOD = 450,
    FIELD_OBJECT_NODE_ACTOR = 0x2c, FIELD_OBJECT_NODE_NEXT = 0x54,
    FIELD_OBJECT_SCAN_RANGE = 32 << 12
};
enum FieldMpAbilityLayout {
    FIELD_MP_ABILITY_STATE = 0xc, FIELD_MP_ABILITY_TIMER = 2,
    FIELD_MP_ABILITY_PLAYER = 0x68, FIELD_MP_ABILITY_PULSE_PERIOD = 24,
    FIELD_MP_ABILITY_PULSE_FRAME = 23, FIELD_MP_ABILITY_STEP_DISTANCE = 0x80000,
    FIELD_MP_ABILITY_END_EFFECT_FRAME = 12, FIELD_MP_ABILITY_STOP_FRAME = 20
};

enum WorldPointLayout {
    WORLD_POINT_ROUTE_0 = 0x18, WORLD_POINT_ROUTE_1 = 0x1b,
    WORLD_POINT_ROUTE_2 = 0x19, WORLD_POINT_ROUTE_3 = 0x1a,
    WORLD_MAP_ROUTE_LIST = 0x118, WORLD_ROUTE_ENDPOINT_A = 4,
    WORLD_ROUTE_ENDPOINT_B = 8, WORLD_ROUTE_NEXT = 0x14,
    WORLD_POINT_ID = 0, WORLD_POINT_ROW = 2,
    WORLD_POINT_X = 6, WORLD_POINT_Y = 8,
    WORLD_POINT_NAME = 0x1c, WORLD_POINT_DESCRIPTION = 0x5c
};
enum WorldPointTableKind {
    WORLD_POINT_TABLE_WORLD = 0, WORLD_POINT_TABLE_TIME_MOVE = 1
};

/* Frame palette VRAM allocator keeps ascending and descending allocation edges. */
/* Tracking hooks preserve the texture/palette allocator and release callbacks. */
enum VramTrackingHookLayout {
    VRAM_HOOK_SAVED_PALETTE_ALLOC = 4, VRAM_HOOK_SAVED_TEXTURE_FREE = 8,
    VRAM_HOOK_SAVED_TEXTURE_ALLOC = 0xc, VRAM_HOOK_SAVED_PALETTE_FREE = 0x14,
    VRAM_HOOK_TEXTURE_SLOTS = 4, VRAM_HOOK_PALETTE_BYTES = 0x8000
};
enum PaletteVramFrameLayout {
    PALETTE_VRAM_LOW_EDGE = 0, PALETTE_VRAM_HIGH_EDGE = 1,
    PALETTE_VRAM_CAPACITY = 2, PALETTE_VRAM_ALLOCATE_LOW = 1,
    PALETTE_VRAM_4COLOR_LIMIT = 0x10000
};
typedef struct AdxTrackPathTable { u32 paths[24]; } AdxTrackPathTable;
typedef struct AdxMusicPlayers {
    u8 unk_00[8];
    u32 primary_player;
    u32 secondary_player;
    u8 unk_10[8];
    u8 flags[2];
    s8 track_ids[2];
    u8 unk_1c[8];
    u32 volume_bits[2];
} AdxMusicPlayers;
/* Byte layout of the two music fade tween records. */
enum AdxMusicFadeLayout {
    ADX_MUSIC_FADE_STRIDE = sizeof(LinearTween),
    ADX_MUSIC_FADE_REMAINING_TICKS = 12,
    ADX_MUSIC_PRIMARY_MASK = 1, ADX_MUSIC_SECONDARY_MASK = 2,
    ADX_MUSIC_PRIMARY_FADE_VALUE = 0x34, ADX_MUSIC_SECONDARY_FADE_VALUE = 0x44,
    ADX_MUSIC_FADE_FRACTION_BITS = 12
};
enum AdxMusicConstants {
    ADX_MUSIC_SERVICE_REQUESTED = 1, ADX_MUSIC_SERVICE_TICK_OFFSET = 4,
    ADX_MUSIC_PLAYER_COUNT = 2, ADX_MUSIC_PLAYER_RELEASED = 8,
    ADX_MUSIC_PLAYER_PAUSED = 4, ADX_MUSIC_CLEAR_PAUSED_MASK = 0xfb,
    ADX_MUSIC_KEEP_PLAYER_MASK = 0xf7, ADX_MUSIC_VOLUME_ONE_BITS = 0x3f800000
};

enum AcsSoundFadeLayout {
    ACS_SOUND_CURRENT_PLAYER = 8,
    ACS_SOUND_CURRENT_SLOT = 0x10, ACS_SOUND_UNK_DC = 0xdc,
    ACS_SOUND_PLAYER_READY = 2,
    ACS_SOUND_STOP_MODE = 0x68,
    ACS_SOUND_PLAYING = 0x6c,
    ACS_SOUND_FADE_OUT_DURATION = 0xb0,
    ACS_SOUND_RESTART_DELAY = 0xbc, ACS_SOUND_COMMAND = 0x30,
    ACS_SOUND_FILENAME = 0x34, ACS_SOUND_FILENAME_BYTES = 0x100,
    ACS_SOUND_COMMAND_FILENAME = 0,
    ACS_SOUND_ACTION_NONE = 0, ACS_SOUND_ACTION_RESTART = 1,
    ACS_SOUND_ACTION_STOP = 2, ACS_SOUND_ACTION_PLAY = 3,
 ACS_SOUND_FADE_IN_DURATION = 0xb4,
    ACS_SOUND_VOLUME_FADE_DURATION = 0xb8,
    ACS_SOUND_VOLUME_FADE_STARTED_EVENT = 2,
    ACS_SOUND_VOLUME_FADE_FINISHED_EVENT = 5,
    ACS_SOUND_SLOT_VOLUME_FADING = 3,
 ACS_SOUND_TARGET_VOLUME = 0xc4,
    ACS_SOUND_FADE_INTERVAL = 0xc0,
    ACS_SOUND_SLOT_PLAYER = 0,
    ACS_SOUND_SLOT_STATE = 4,
    ACS_SOUND_SLOT_ACTION = 5,
    ACS_SOUND_SLOT_FADER = 8,
    ACS_SOUND_PLAYER_STOP_METHOD = 0x20,
    ACS_SOUND_PLAYER_PLAY_METHOD = 0x24,
    ACS_SOUND_PLAYER_STATE_METHOD = 0x2c,
    ACS_SOUND_VOLUME_SILENT = -0x3c0,
    ACS_SOUND_INITIALIZED = 0x58, ACS_SOUND_AHX_WORK = 0x74,
    ACS_SOUND_PLAYER_KIND = 0x9c, ACS_SOUND_AHX_ENABLED = 0xa0,
    ACS_SOUND_CHANNEL_COUNT = 0x8c, ACS_SOUND_CHANNEL_VOLUMES = 0xc8,
    ACS_SOUND_VOLUME_OFFSET = 0xcc,
    ACS_SOUND_PLAYER_VOLUME_METHOD = 0x30,
    ACS_SOUND_PLAYER_CHANNEL_VOLUME_METHOD = 0x38,
    ACS_SOUND_AHX_WORK_PER_PLAYER = 0x1800,
/* Player vtable entry returning the underlying decoder handle. */
ACS_SOUND_PLAYER_DECODER_METHOD = 0x44
};

/* Actor display positions include an optional resource translation. */
enum ActorDisplayPositionLayout {
    ACTOR_DISPLAY_RESOURCE = 0x1a4,
    ACTOR_DISPLAY_X = 0x1a8, ACTOR_DISPLAY_Y = 0x1ac, ACTOR_DISPLAY_Z = 0x1b0,
    ACTOR_RESOURCE_OFFSET_X = 0x18, ACTOR_RESOURCE_OFFSET_Y = 0x1c,
    ACTOR_RESOURCE_OFFSET_Z = 0x20
};

enum BattleStatusTimerLayout {
    BATTLE_SCENE_ACTORS_70 = 0x70,
    BATTLE_ACTOR_NEXT_70 = 0x13c,
    BATTLE_UNIT_STATUS_ENABLED = 0x70,
    BATTLE_STATUS_LIST_HEAD = 4,
    BATTLE_STATUS_TURNS = 0xa,
    BATTLE_STATUS_TIMER_FLAGS = 0xe,
    BATTLE_STATUS_NEXT = 0x14,
    BATTLE_STATUS_TIMER_PAUSED = 1
};

enum BattleStatusId {
    BATTLE_STATUS_REGENERATE_HP = 0x98,
    BATTLE_STATUS_REGENERATE_MP = 0x99
};

/* Vertical stack motion is stored in the actor's block at 0x124. */
enum BattleManagerLayout {
    BATTLE_MANAGER_SIZE = 0x174,
    BATTLE_MANAGER_FLOW_SIZE = 0xa0,
    BATTLE_MANAGER_INTRO = 4, BATTLE_MANAGER_GRID = 8,
    BATTLE_MANAGER_FLOW_TASK = 0x84, BATTLE_MANAGER_ACTOR_TASK = 0x98,
    BATTLE_MANAGER_DRAW_TASK = 0xac, BATTLE_MANAGER_REMOVE_TASK = 0xd4,
    BATTLE_MANAGER_EFFECT_LIST = 0x120, BATTLE_MANAGER_LIST_12C = 0x12c,
    BATTLE_MANAGER_PARTY_LIST = 0x150, BATTLE_MANAGER_LIST_160 = 0x160,
    BATTLE_MANAGER_GRID_COUNT = 12, BATTLE_MANAGER_PARTY_COUNT = 3
};
/* Vertical stack motion is stored in the actor's block at 0x124. */
enum BattleFallLayout {
    BATTLE_ACTOR_FALL = 0x124, BATTLE_ACTOR_NEXT_FALL = 0x174,
    BATTLE_FALL_STATE = 0, BATTLE_FALL_STACK_LEVEL = 2,
    BATTLE_FALL_TIMER = 4, BATTLE_FALL_FLAGS = 8,
    BATTLE_FALL_SPEED = 12, BATTLE_FALL_PAUSED = 0x12,
    BATTLE_FALL_STACK_STEP = 88, BATTLE_FALL_GROUND_HEIGHT = 32,
    BATTLE_FALL_EFFECT = 107
};
enum BattleFallState {
    BATTLE_FALL_IDLE = 0, BATTLE_FALL_DESCENDING = 2,
    BATTLE_FALL_STACKED = 3, BATTLE_FALL_LANDED = 4,
    BATTLE_FALL_RESET = 5, BATTLE_FALL_RESET_WAIT = 6,
    BATTLE_FALL_START = 7
};
/* Defeated actors retain their unit record but stop participating in battle. */
enum BattleDefeatCleanup {
    BATTLE_DEFEAT_ANIMATION = 6,
    BATTLE_DEFEAT_ACTION_FLAGS = 0x18,
    BATTLE_DEFEAT_ACTION_ACTIVE = 2
};

/* Screen-space marker placement uses the actor's projected position and vertical offset. */
enum BattleActorMarkerLayout {
    BATTLE_ACTOR_SCREEN_X = 0xfc, BATTLE_ACTOR_SCREEN_Y = 0x100,
    BATTLE_ACTOR_MARKER_OFFSET = 0x1a4, BATTLE_MARKER_OFFSET_Y = 4,
    BATTLE_ACTOR_SHOW_MARKER = 0x4000, BATTLE_MARKER_TEXTURE = 100,
    BATTLE_MARKER_SIZE = 32, BATTLE_MARKER_HALF_WIDTH = 16
};
/* Battle command highlighting controls the main engine's rear-plane fog. */
/* Action target queue nodes contain an ID, an actor pointer, and intrusive links. */
/* Sound manager retains its archive heap and optional streaming state. */
/* Nitro 3D files store a block-offset table after their binary header. */
enum NitroModelFileLayout {
    NITRO3D_FILE_HEADER_SIZE = 0xc, NITRO3D_FILE_BLOCK_COUNT = 0xe,
    NITRO3D_MODEL_SET_DICTIONARY = 8,
    NITRO3D_MODEL_SET_COUNT = 9,
    NITRO3D_MODEL_SET_ENTRY_OFFSET = 0xe
};

enum SoundManagerLayout {
    SOUND_MANAGER_ARCHIVE_HEAP = 0,
    SOUND_MANAGER_STREAM_STATE = 0x14
};

enum BattleActionTargetQueueLayout {
    BATTLE_ACTION_TARGET_QUEUE = 0x64,
    BATTLE_ACTION_TARGET_QUEUE_NEXT = 0xc,
    BATTLE_ACTION_TARGET_NODE_BYTES = 0x10,
    BATTLE_ACTION_TARGET_NODE_ID = 0,
    BATTLE_ACTION_TARGET_NODE_OBJECT = 4
};

enum BattleCommandFogLayout {
    BATTLE_COMMAND_FOG_FLAGS = 0x14,
    BATTLE_COMMAND_FOG_ENABLED = 1,
    BATTLE_COMMAND_FOG_OFFSET = 0x5800
};

/* Battle AI script counters cycle through values zero to thirty. */
enum BattleBrainCounterLayout {
    BATTLE_BRAIN_CYCLIC_COUNTER = 0xe, BATTLE_BRAIN_COUNTER_MAX = 30,
    BATTLE_BRAIN_WORK_BYTES = 0x28
};
enum BattleActorLayout {
    BATTLE_ACTOR_FLAGS = 0x80,
    BATTLE_ACTOR_UNIT_ID = 0x8c,
    BATTLE_ACTOR_UNIT = 0x118,
    BATTLE_ACTOR_TRICKS = 0x11c,
    BATTLE_ACTOR_SCRIPT = 0x12c
};

/* Four-stage battle transition: approach, pause, presentation, and release. */
enum BattleTransitionLayout {
    BATTLE_TRANSITION_TIMER = 4,
    BATTLE_TRANSITION_MODE = 0x10,
    BATTLE_TRANSITION_PHASE = 0x12,
    BATTLE_TRANSITION_CAMERA_POSITION = 0x14
};

/* Field presentation owns six animation slots beginning at 0xb4. */
typedef struct FieldPresentationPrefix {
    u8 unk_00[0x9c];
    void *resources[6];
    void *firstAnimatedObject;
    u8 firstAnimation[1];
} FieldPresentationPrefix;
enum FieldPresentationLayout {
    FIELD_PRESENTATION_SLOT_COUNT = 6,
    FIELD_PRESENTATION_SLOT_STRIDE = 0x50,
    FIELD_PRESENTATION_EXTRA_OBJECT = 0x2e4,
    FIELD_PRESENTATION_EXTRA_ANIMATION = 0x300
};

/* Sound-bank slots also form each wave archive's list of referencing banks. */
typedef struct SoundBankWaveArchiveLink {
    u8 *waveArchive;
    u8 *next;
} SoundBankWaveArchiveLink;
typedef struct SoundBankWaveArchiveSlots {
    u8 header[0x18];
    SoundBankWaveArchiveLink links[4];
} SoundBankWaveArchiveSlots;
enum SoundBankWaveArchiveLayout {
    SOUND_WAVE_ARCHIVE_BANK_LINKS = 0x18,
    SOUND_BANK_WAVE_LINK_NEXT = 4, SOUND_BANK_WAVE_LINK_BYTES = 8
};
/* CSV fields are zero-terminated in place; cur points to the next field or row. */
typedef struct CsvReader {
    u8 *buf;
    s32 size;
    u8 *cur;
} CsvReader;

/* ACSSND owns decoder pointers followed by 12-byte channel records. */
enum AcssndDecoderLayout {
    ACSSND_CHANNEL_DECODER = 0x18,
    ACSSND_PAUSED = 0x68,
    ACSSND_DECODER_PAUSE_METHOD = 9,
    ACSSND_CHANNEL_FADER = 0x20,
    ACSSND_CHANNEL_BYTES = 0x0c,
    ACSSND_INITIALIZED = 0x58,
    ACSSND_INITIALIZING = 0x5c,
    ACSSND_EXTERNAL_DECODERS = 0x9c,
    ACSSND_DECODER_COUNT = 0xa8
};

/* Script runners own a CSV interpreter and register an update task. */
enum ScriptRunnerLayout {
    SCRIPT_RUNNER_SIZE = 0x1f8,
    SCRIPT_RUNNER_INTERPRETER = 0x14,
    SCRIPT_RUNNER_REGISTERED = 0x1f4, /* Linked into the field script runner list. */
    SCRIPT_RUNNER_SELECTION = 0x1b4,
    SCRIPT_RUNNER_TASK_ID = 1001,
    SCRIPT_INTERPRETER_CONTEXT = 0x10
};

/* Enemy battle tricks are 64-byte objects with an effect list at 0x2c. */
enum BattleTrickLayout {
    BATTLE_TRICK_CSV_PATH_BYTES = 64,
    USER_TRICK_CATEGORY_FIELD_COUNT = 22,
    USER_TRICK_GRAPHIC_FIELD_COUNT = 19,
    BATTLE_TRICK_SIZE = 64,
    BATTLE_TRICK_EFFECT_LIST = 44,
    BATTLE_TRICK_INDEX = 1,
    BATTLE_TRICK_OWNER_ID = 60
};

/* Filesystem normalization reserves one byte of this buffer for the terminator. */
enum FilePathLimits { FILE_PATH_CAPACITY = 0x104 };

/* Layer-II audio uses three scale-factor groups per subband. */
enum AudioScaleFactorLayout {
    AUDIO_SUBBAND_COUNT = 32,
    AUDIO_SCALE_FACTOR_GROUPS = 3,
    AUDIO_SCALE_FACTOR_SILENCE = 63
};

/* A 0x40-byte menu trick record; field 0x26 determines ascending list order. */
typedef struct UserTrickMenuEntry {
    unsigned int unk_00[9];
    unsigned short unk_24;
    signed short sortKey;
    unsigned int unk_28[6];
} UserTrickMenuEntry;

/* UserTrick.csv groups battle tricks into eight fixed-size character records. */
enum UserTrickTableLayout {
    USER_TRICK_GROUP_COUNT = 8,
    USER_TRICK_GROUP_STRIDE = 0x844,
    USER_TRICK_COUNT = 0x650,
    USER_TRICK_ENTRY_SHIFT = 6,
    USER_TRICK_ENTRIES = 0x654,
    USER_TRICK_FILTERED_COUNT = 0x4870,
    USER_TRICK_FILTERED_ENTRIES = 0x4874,
    USER_TRICK_VISIBLE_COUNT = 0x50d4,
    USER_TRICK_SCROLL_THUMB = 0x50d8
};

/* Circular actor switches remember one occupant and run enter/leave scripts. */
enum FieldActorSwitchLayout {
    FIELD_ACTOR_SWITCH_LIST = 0xc4,
    FIELD_ACTOR_SWITCH_RADIUS = 12,
    FIELD_ACTOR_SWITCH_ENTER_SCRIPT = 14,
    FIELD_ACTOR_SWITCH_LEAVE_SCRIPT = 16,
    FIELD_ACTOR_SWITCH_FILTER = 0x12,
    FIELD_ACTOR_SWITCH_OCCUPANT_KIND = 0x14,
    FIELD_ACTOR_SWITCH_OCCUPANT_ID = 0x16,
    FIELD_ACTOR_SWITCH_NEXT = 0x1c
};
enum FieldTriggerLayout {
    /* Field manager's rectangular hazard-trigger list. */
FIELD_MANAGER_TRIGGERS = 0xb8,
FIELD_TRIGGER_ID = 0x10,
    FIELD_TRIGGER_TYPE = 0x12,
    FIELD_TRIGGER_INITIAL_DELAY = 0x14,
    FIELD_TRIGGER_INTERVAL = 0x16,
    FIELD_TRIGGER_AMOUNT_OR_JITTER = 0x18,
    FIELD_TRIGGER_TIMER = 0x1a,
    FIELD_TRIGGER_ACTIVE = 0x1c,
    FIELD_TRIGGER_RANDOM_DELAY = 0x1d,
    FIELD_TRIGGER_SPAWN_X = 0x20,
    FIELD_TRIGGER_SPAWN_Z = 0x28,
    FIELD_TRIGGER_NEXT = 0x30
};
enum FieldTriggerType {
    FIELD_TRIGGER_PARTY_DAMAGE = 1,
    FIELD_TRIGGER_SPAWN_HAZARD = 2,
    FIELD_TRIGGER_SPAWN_HAZARD_3 = 3,
    FIELD_TRIGGER_SPAWN_HAZARD_4 = 4,
    FIELD_TRIGGER_SPAWN_ONCE = 5
};

enum MenuFrameLayout {
    MENU_FRAME_PHASE = 0x3434,
    MENU_FRAME_MODE = 0x3438,
    MENU_FRAME_VARIANT = 0x3440
};

/* ACSSBADX wrapper: dispatch table, decoder instance and source handle. */
enum AcssbadxLayout {
    ACSSBADX_WORK_BYTES = 12,
    ACSSBADX_DECODER = 4,
    ACSSBADX_SOURCE = 8
};

enum AudioStreamPlayerLayout {
    AUDIO_PLAYER_STATE = 1,
    AUDIO_PLAYER_MODE = 2,
    AUDIO_PLAYER_MAX_CHANNELS = 3,
    AUDIO_PLAYER_DECODER = 4,
    AUDIO_PLAYER_READER = 8,
    AUDIO_PLAYER_OUTPUT = 0xc,
    AUDIO_PLAYER_CHUNK_SAMPLES = 0x48,
    AUDIO_PLAYER_CHANNEL_BUFFERS = 0x18,
    AUDIO_PLAYER_STARTUP_SAMPLE_LIMIT = 0x800,
    AUDIO_PLAYER_PREPARING = 1, AUDIO_PLAYER_BUFFERING = 2,
    AUDIO_PLAYER_PLAYING = 3, AUDIO_PLAYER_FINISHED = 5,
    AUDIO_PLAYER_DRAINING = 4, AUDIO_PLAYER_DRAIN_THRESHOLD = 64,
    AUDIO_PLAYER_DECODE_BYTE_LIMIT = 0xc0,
    AUDIO_PLAYER_ERROR_CODE = 0x60, AUDIO_PLAYER_ERROR = 6,
    AUDIO_READER_ERROR = 4,
    AUDIO_DECODER_FINISHED = 3
};

/* Instrument iterator records: PCM wave index and wave-archive slot follow the type. */
enum SoundInstrumentRecordLayout {
    SOUND_INSTRUMENT_RECORD_BYTES = 12, SOUND_INSTRUMENT_PCM = 1,
    SOUND_INSTRUMENT_WAVE_INDEX = 2, SOUND_INSTRUMENT_ARCHIVE_SLOT = 4
};

enum EventScriptTaskLayout {
    EVENT_TASK_BYTES = 0x6c,
    EVENT_TASK_CALLBACK = 0, EVENT_TASK_KIND = 4, EVENT_TASK_CONTEXT = 8,
    EVENT_TASK_KIND_SCRIPT = 1001,
    EVENT_TASK_PARAMETER = 0x4c, EVENT_TASK_SCHEDULE_MODE = 0x68,
    EVENT_TASK_NEXT = 0x64,
    EVENT_TASK_SCRIPT = 0x14,
    EVENT_TASK_DELAY = 0x18,
    EVENT_TASK_WAIT_FLAGS = 0x1c,
    EVENT_TASK_ACTOR = 0x20,
    EVENT_TASK_MOVE_POSITION = 0x30,
    EVENT_TASK_MOVE_TARGET_X = 0x34,
    EVENT_TASK_MOVE_TARGET_Y = 0x38,
    EVENT_TASK_MOVE_TARGET_Z = 0x3c,
    EVENT_TASK_MOVE_STEP_X = 0x40,
    EVENT_TASK_MOVE_STEP_Y = 0x44,
    EVENT_TASK_MOVE_STEP_Z = 0x48,
    EVENT_TASK_ANIM_STATE = 0x57
};
enum EventScriptWaitFlags {
    EVENT_WAIT_CAMERA = 1,
    EVENT_WAIT_MOVE = 2,
    EVENT_TASK_PAUSED = 4,
    EVENT_WAIT_ANIMATION = 8
};

enum BufferedReadLayout {
    BUFFERED_READ_POOL_COUNT = 10, BUFFERED_READ_POOL_LOCK_WORD = 3,
    /* Reference count and byte size of the shared buffered-reader pool. */
    BUFFERED_READ_INIT_REFERENCES_WORD = 5, BUFFERED_READ_POOL_BYTES = 1000,
    BUFFERED_READ_ALLOCATED = 0,
    BUFFERED_READ_STATE = 1, BUFFERED_READ_IO_PENDING = 2,
BUFFERED_READ_POOL_KIND = 3, /* Set to 1 by the pool selected for requests below 0x100. */
    BUFFERED_READ_DESTINATION = 4, BUFFERED_READ_FILE = 8,
    BUFFERED_READ_TOTAL_BYTES = 0x10,
    BUFFERED_READ_OPEN_REQUESTED = 0x49, BUFFERED_READ_CLOSE_REQUESTED = 0x4a,
    BUFFERED_READ_RESET_PENDING = 0x4b, BUFFERED_READ_OPENED = 0x4d,
    BUFFERED_READ_FILENAME = 0x54, BUFFERED_READ_OPEN_MODE = 0x58,
    BUFFERED_READ_START_SECTOR = 0x0c, BUFFERED_READ_TOTAL_SECTORS = 0x18,
    BUFFERED_READ_BUFFER_REQUEST = 0x1c, BUFFERED_READ_MIN_FREE = 0x20,
    BUFFERED_READ_PENDING_SECTORS = 0x24, BUFFERED_READ_PENDING_BUFFER = 0x28,
    BUFFERED_READ_PENDING_BYTES = 0x2c, BUFFERED_READ_MAX_BATCH = 0x30,
    BUFFERED_READ_NOTIFY_SECTOR = 0x34, BUFFERED_READ_COMPLETED_BYTES = 0x38,
    BUFFERED_READ_CALLBACK = 0x3c, BUFFERED_READ_CALLBACK_CONTEXT = 0x40,
    BUFFERED_READ_CAPACITY = 0x44, BUFFERED_READ_PAUSED = 0x48,
    BUFFERED_READ_STOPPED = 0x4c, BUFFERED_READ_RETRY_COUNT = 0x50,
    BUFFERED_READ_COMPLETED_SECTORS = 0x5c, BUFFERED_READ_LIMIT = 0x60
};
enum BufferedReadConstants {
    BUFFERED_READ_SECTOR_SIZE = 0x800, BUFFERED_READ_NO_LIMIT = 0xfffff,
    BUFFERED_READ_UNKNOWN_SIZE = 0x7ffff800
};

/* Camera offsets for applying bob, shake and horizontal tracking to the view. */
/* Shared stream library state words; word zero is reset at lifecycle boundaries. */
enum StreamLibraryStateWord {
    STREAM_LIBRARY_FIELD_00_WORD = 0,
    STREAM_LIBRARY_REFERENCE_COUNT_WORD = 1
};

enum CameraViewLayout {
    CAMERA_VIEW_POSITION = 0x14, CAMERA_VIEW_TARGET = 0x20,
    CAMERA_VIEW_DEFAULT_BASIS_Z = 0x50,
    CAMERA_VIEW_FIXED_ONE = 0x1000,
    CAMERA_MOTION_TARGET = 0x20, CAMERA_MOTION_STEP_X = 0x2c,
    CAMERA_MOTION_STEP_Y = 0x30, CAMERA_MOTION_STEP_Z = 0x34,
    CAMERA_MOTION_FIELD_14 = 0x14, CAMERA_PERCENT_SCALE = 100,
    CAMERA_VIEW_UP = 0x2c, CAMERA_VIEW_PAN = 0x38,
    CAMERA_VIEW_FORWARD_X = 0x54, CAMERA_VIEW_FORWARD_Z = 0x5c,
    CAMERA_VIEW_INVERSE_ROTATION = 0x60,
    CAMERA_VIEW_BOB = 0x98, CAMERA_VIEW_BOB_TARGET = 0x9c,
    CAMERA_VIEW_BOB_REMAINING = 0xa4, CAMERA_VIEW_BOB_PHASE = 0xa8,
    CAMERA_VIEW_BOB_SPEED = 0xac, CAMERA_VIEW_BOB_OFFSET = 0xb0,
    CAMERA_VIEW_SHAKE_AMPLITUDE = 0xc8, CAMERA_VIEW_SHAKE_FRAMES = 0xc9
};

enum InventoryMenuInitLayout {
    INVENTORY_MENU_STATE_SIZE = 0x8450,
    INVENTORY_MENU_TEXT_SLOTS = 12,
    INVENTORY_MENU_TEXT_STRIDE = 0x50,
    INVENTORY_MENU_TEXT_OBJECTS = 0x70,
    INVENTORY_MENU_TEXT_ANIMATIONS = 0x74,
    INVENTORY_MENU_TEXT_RUNS = 0xa8,
    INVENTORY_MENU_EXIT_REGION = 0x5000,
    INVENTORY_MENU_EXIT_FLAG = 0xb4,
    INVENTORY_MENU_RETURN_REGION = 0x100,
    INVENTORY_MENU_RETURN_VALUE = 0x1a,
    INVENTORY_MENU_DISPLAY_MASK = 3,
    INVENTORY_MENU_FADE_FRAMES = 6,
    INVENTORY_MENU_BRIGHTNESS_NORMAL = 0,
    INVENTORY_MENU_BRIGHTNESS_BLACK = -16
};

/* Partial layouts used when applying a healing item from the inventory. */
    struct InventoryHealingCharacter {
        u8 unk_00[0x10];
        u16 hp;
        u16 maxHp;
        u16 mp;
        u16 maxMp;
        u8 unk_18[0xc];
        s16 bonusHp;
        s16 bonusMp;
    };
    struct InventoryHealingItem {
        u16 id;
        u8 count;
        u8 unk_03[3];
        s16 recoveryIndex;
        s16 effect;
        u8 target;
        u8 unk_0b[0x59];
    };
    struct InventoryHealingMenu {
        u8 unk_00[0x44];
        u8 *state;
        u8 unk_48[0x5cc];
        u8 partyCount;
        u8 unk_615[0x4ac2];
        u8 selectedItem;
        u8 unk_50d8[6];
        u8 targetIndex;
        u8 unk_50df[0x2a3];
        s16 flags;
        u8 unk_5384[0x1ec];
        struct InventoryHealingItem items[1];
    };

enum InventoryHealingEffect { INVENTORY_HEAL_HP = 501, INVENTORY_HEAL_MP = 502, INVENTORY_HEAL_PARTY = 12 };

/* Skill entries use MP costs only for kind 5; availability returns 0 or 2. */
enum MenuSkillAvailabilityLayout {
    MENU_SKILL_ENTRY_KIND = 0x487b, MENU_SKILL_ENTRY_MP_COST = 0x4890,
    MENU_SKILL_KIND_USES_MP = 5,
    MENU_SKILL_MP_SUFFICIENT = 0, MENU_SKILL_MP_UNAVAILABLE = 2
};

/* Recovery conditions used by the menu's 0x40-byte action entries. */
enum MenuRecoveryCondition {
    MENU_RECOVERY_HP = 101,
    MENU_RECOVERY_MP = 102,
    MENU_RECOVERY_ALL_TARGETS = -1
};

/* Animated battle popup node offsets; the linked-list link follows the delay. */
enum BattlePopupLayout {
    BATTLE_POPUP_KIND = 0x0c, BATTLE_POPUP_AGE = 0x10,
    BATTLE_POPUP_HOLD = 0x18, BATTLE_POPUP_OFFSET_X = 0x1c,
    BATTLE_POPUP_OFFSET_Y = 0x20, BATTLE_POPUP_VELOCITY_X = 0x24,
    BATTLE_POPUP_VELOCITY_Y = 0x28, BATTLE_POPUP_GRAVITY = 0x2c,
    BATTLE_POPUP_REVERSE = 0x30, BATTLE_POPUP_PAUSED = 0x34,
    BATTLE_POPUP_PHASE = 0x36, BATTLE_POPUP_FINISHED = 0x38,
    BATTLE_POPUP_OWNER = 0x3c, BATTLE_POPUP_DELAY = 0x40,
    BATTLE_POPUP_NEXT = 0x48
};

/* Two-choice confirmation prompt, with a second confirmation page. */
enum ConfirmationPromptLayout {
    CONFIRM_PROMPT_PAGE = 164, CONFIRM_PROMPT_CHOICE = 168,
    CONFIRM_PROMPT_FIRST_OBJECT = 184, CONFIRM_PROMPT_SECOND_OBJECT = 264,
    CONFIRM_PROMPT_TEXT = 344, CONFIRM_PROMPT_ANIMATION = 348,
    CONFIRM_PROMPT_MESSAGES = 424,
    CONFIRM_PROMPT_FIRST_PRINTER = 0xbc, CONFIRM_PROMPT_SLOT_STRIDE = 0x50,
    CONFIRM_PROMPT_SLOT_COUNT = 3, CONFIRM_PROMPT_DESTROY_CALLBACK = 0xc
};

/* Equipment selection and touch-repeat state used by the equipment menu. */
enum EquipmentMenuLayout { EQUIPMENT_MENU_SLOT = 0x2aa8 };
enum EquipmentItemKind { EQUIPMENT_KIND_WEAPON = 1, EQUIPMENT_KIND_ARMOR = 2, EQUIPMENT_KIND_ACCESSORY = 3 };
/* Inclusive CSV item-ID ranges used when applying equipment stat bonuses. */
enum EquipmentItemIdRange {
    EQUIPMENT_WEAPON_FIRST = 0x12d,
    EQUIPMENT_WEAPON_LAST = 0x1a9,
    EQUIPMENT_ARMOR_FIRST = 0x208,
    EQUIPMENT_ARMOR_LAST = 0x26c,
    EQUIPMENT_ACCESSORY_FIRST = 0x2bd,
    EQUIPMENT_ACCESSORY_LAST = 0x31e
};
enum MenuTouchWord { MENU_TOUCH_TARGET = 0, MENU_TOUCH_FRAMES = 1, MENU_TOUCH_RELEASED = 2, MENU_TOUCH_REPEAT = 3 };

/* Word groups preserve the inventory record's original aggregate-copy layout. */
typedef struct InventoryRecordWordGroup {
    u32 words[4];
} InventoryRecordWordGroup;
typedef struct InventoryRecordCopy {
    InventoryRecordWordGroup groups[6];
    u32 finalWord;
} InventoryRecordCopy;

/* Inventory menu list records are 100 bytes; item data begins four bytes in. */
enum InventoryListLayout {
    INVENTORY_LIST_COUNT = 0x50d4,
    INVENTORY_LIST_SELECTION = 0x50d6,
    INVENTORY_LIST_TOP = 0x50d7,
    INVENTORY_LIST_SCROLL_SIZE = 0x50d8,
    INVENTORY_LIST_ENTRIES = 0x5570,
    INVENTORY_LIST_QUANTITY = 0x5572,
    INVENTORY_LIST_ITEM_DATA = 0x5574,
    INVENTORY_LIST_SORT_KEY = 0x559a,
    INVENTORY_LIST_ENTRY_SIZE = 100,
    INVENTORY_LIST_BUFFER_SIZE = 0x2ee0
};
enum InventoryListCategory {
    INVENTORY_LIST_ITEMS = 0, INVENTORY_LIST_VALUABLES = 1,
    INVENTORY_LIST_WEAPONS = 2, INVENTORY_LIST_ARMOR = 3,
    INVENTORY_LIST_ACCESSORIES = 4
};

/* Selected shop entry copied from the 12-byte catalog record. */
typedef struct ShopPurchaseItem {
    s32 price;
    u16 itemId;
    u8 unk_06[6];
} ShopPurchaseItem;
enum ShopBuyResult {
    SHOP_BUY_ALLOWED = 1, SHOP_BUY_NO_MONEY = 3, SHOP_BUY_INVENTORY_FULL = 4
};
enum ShopListLayout {
    SHOP_LIST_TOP = 0x2a98, SHOP_LIST_CURSOR = 0x2aa0,
    SHOP_LIST_CATEGORY = 0x2aa4, SHOP_LIST_CATEGORY_MASK = 0x2ab0,
    SHOP_LIST_VISIBLE_ROWS = 5,
    SHOP_LIST_QUANTITY = 0x2aac
};

/* ADXB decoder fields filled from the big-endian ADX/AHX stream header. */
/* ADXT trap callback consumes a stream chunk and restarts the configured region. */
/* ADXT main service phases and callback/argument pairs in the library work area. */
enum AdxtMainServiceLayout {
    ADXT_MAIN_PHASE = 0x18,
    ADXT_MAIN_IDLE = 0, ADXT_MAIN_PREPARE = 1,
    ADXT_MAIN_PLAYERS = 2, ADXT_MAIN_FINISH = 3,
    ADXT_MAIN_OUTPUT_ARGUMENT = 0x20, ADXT_MAIN_OUTPUT_CALLBACK = 0x24,
    ADXT_MAIN_POST_PLAYERS_ARGUMENT = 0x28, ADXT_MAIN_POST_PLAYERS_CALLBACK = 0x2c,
    ADXT_MAIN_COMPLETE_ARGUMENT = 0x30, ADXT_MAIN_COMPLETE_CALLBACK = 0x34,
    ADXT_MAIN_BEGIN_ARGUMENT = 0x38, ADXT_MAIN_BEGIN_CALLBACK = 0x3c,
    ADXT_MAIN_PLAYER_COUNT = 4
};
/* ADXT file ranges and reader buffer sizes are expressed in 2048-byte sectors. */
enum AdxtFileRangeConstants { ADXT_SECTOR_BYTE_SHIFT = 11 };
/* ADXT channel streams expose reset as virtual method five. */
enum AdxtStreamMethods { ADXT_STREAM_DESTROY_SLOT = 3, ADXT_STREAM_RESET_SLOT = 5 };

/* ADXT source ownership and stop-state fields. */
enum AdxtStopConstants {
    ADXT_SOURCE_OWNED_STREAM = 2, ADXT_STOPPED = 0,
    ADXT_PLAYBACK_STATE = 1, ADXT_UNK_A8 = 0xa8
};
/* Limit archive reads to one sector and service audio after forty milliseconds. */
enum ArchiveReadConstants {
    ARCHIVE_READ_CHUNK_BYTES = 0x800,
    ARCHIVE_READ_AUDIO_INTERVAL_MS = 40,
    ARCHIVE_TICK_MS_NUMERATOR = 64,
    ARCHIVE_TICK_MS_DENOMINATOR = 33514
};
/* Texture/palette records use DS texture size exponents and texture format codes. */
/* Geometry texture binding uses texcoord transformation and transparent color zero. */
/* Per-character battle result records carry the value copied back to party body word 04. */
enum BattleResultCommitLayout {
    BATTLE_RESULT_BODY_WORD_04 = 4, BATTLE_RESULT_CHARACTER_NEXT = 0x38,
    BATTLE_RESULT_MONEY_DELTA = 0x108
};
enum FieldTextureBindingConstants {
    FIELD_TEXTURE_TRANSFORM_TEXCOORD = 0x40000000,
    FIELD_TEXTURE_COLOR_ZERO_TRANSPARENT = 0x20000000,
    FIELD_TEXTURE_FORMAT_FOUR_COLOR = 2,
    FIELD_TEXTURE_COLOR_WHITE = 0x7fff,
    FIELD_TEXTURE_IMAGE_PORT = 0x040004a8,
    FIELD_TEXTURE_PALETTE_PORT = 0x040004ac,
    FIELD_TEXTURE_COLOR_PORT = 0x04000480
};
enum TextureResourceLayout {
    TEXTURE_RESOURCE_BYTES = 0x1c, TEXTURE_RESOURCE_NODE_BYTES = 0x10,
    TEXTURE_RESOURCE_WIDTH_SHIFT = 0x10, TEXTURE_RESOURCE_HEIGHT_SHIFT = 0x14,
    TEXTURE_RESOURCE_FORMAT = 0x18,
    TEXTURE_RESOURCE_VRAM_OFFSET = 4, TEXTURE_PALETTE_VRAM_OFFSET = 0xc,
    PARTICLE_TEXTURE_LIST = 0x3c, TEXTURE_RESOURCE_NODE_NEXT = 0xc,
    TEXTURE_REQUEST_WIDTH_SHIFT = 8, TEXTURE_REQUEST_HEIGHT_SHIFT = 0xc,
    TEXTURE_REQUEST_FORMAT = 0x10, TEXTURE_RESOURCE_NODE_ID = 4,
    TEXTURE_REQUEST_BYTES = 0x18, TEXTURE_REQUEST_COMPRESSION = 0x14,
    TEXTURE_COMPRESSION_LZ = 1, TEXTURE_COMPRESSION_HUFFMAN = 2
};
/* Battle unit gauge gains depend on the event code and an unlock flag in battle state. */
enum BattleUnitGaugeLayout {
    BATTLE_UNIT_GAUGE = 0x5a, BATTLE_GAUGE_ENABLED = 0x11c,
    BATTLE_GAUGE_FULL = 100, BATTLE_GAUGE_SPEND_EVENT = 6
};
enum AdxtTrapLayout {
    ADXT_SOURCE_MODE = 2, ADXT_CHANNEL_COUNT = 3,
    ADXT_DECODER = 4, ADXT_OUTPUT = 8, ADXT_FILE = 0xc,
    ADXT_OWNED_STREAM = 0x10, ADXT_STREAM = 0x14,
    ADXT_WORK_BUFFER = 0x74, ADXT_EXTRA_WORK = 0x94,
    ADXT_WORK_SIZE = 0xc4, ADXT_STREAM_DESTROY_METHOD = 0xc,
    ADXT_TRAP_COUNT = 0x4c, ADXT_TRAP_CHUNK_SIZE = 0x50,
    ADXT_LOOP_ENABLED = 0x6c, ADXT_REGION_REMAINING = 0x90,
    ADXT_LOOP_BYTE_OFFSET = 0xc0, ADXT_STREAM_BLOCK_BYTES = 2048,
    ADXT_STREAM_RESET_METHOD = 0x14,
    ADXT_STREAM_GET_CHUNK_METHOD = 0x18,
    ADXT_STREAM_RETURN_CHUNK_METHOD = 0x20
};

enum AdxbHeaderLayout {
    ADXB_HEADER_ENCODING = 12, ADXB_HEADER_SAMPLE_BITS = 13,
    ADXB_HEADER_CHANNELS = 14, ADXB_HEADER_BLOCK_BYTES = 15,
    ADXB_HEADER_SAMPLES_PER_BLOCK = 16, ADXB_HEADER_SAMPLE_RATE = 20,
    ADXB_HEADER_SAMPLE_COUNT = 24, ADXB_AHX_DECODER = 0xb8,
    ADXB_HEADER_VERSION = 0xde, ADXB_HEADER_REVISION = 0xdf,
    ADXB_INPUT_BUFFER = 0x48, ADXB_INPUT_BLOCK_COUNT = 0x4c,
    ADXB_DECODED_SAMPLES = 0x90, ADXB_DECODED_BYTES = 0x94,
    ADXB_DECODE_MODE = 0x98
};

/* World-map text panel: resource, rendering surfaces, reveal task, and text cursor. */
enum WorldMapTextPanelLayout {
    WORLD_TEXT_SURFACE = 4, WORLD_TEXT_TILE_SURFACE = 8,
    WORLD_TEXT_REVEAL_TASK = 12, WORLD_TEXT_CURSOR = 0x40,
    WORLD_TEXT_FLAGS = 0x5c,
WORLD_TEXT_REVEAL_ACTIVE = 1,
WORLD_TEXT_SURFACE_DESTROY_CALLBACK = 0xc
};
enum WorldMapTextPanelKind {
    WORLD_TEXT_POINTS = 0, WORLD_TEXT_LABELS = 1, WORLD_TEXT_CAMP = 2,
    WORLD_TEXT_CAMP_HEADING = 3, WORLD_TEXT_CAMP_MESSAGE = 4,
    WORLD_TEXT_POINT_OVERLAY = 6, WORLD_TEXT_TIME_HELP = 7
};

/* Expanding four-corner effect with four randomly respawned inward-moving sparks. */
enum CornerSparkEffectState {
    CORNER_SPARK_SETUP = 0, CORNER_SPARK_EXPAND = 1, CORNER_SPARK_HOLD = 2,
    CORNER_SPARK_SPAWN_FRAMES = 32, CORNER_SPARK_LIFETIME = 128
};

/* Nitro compression header stores the output byte count above the encoding byte. */
typedef struct MapCompressionHeader {
    u32 encoding : 8;
    u32 size : 24;
} MapCompressionHeader;

/* Twelve-byte field terrain cells and the active collision-search bounds. */
enum FieldTerrainLayout {
    FIELD_TERRAIN_CELLS = 0xbc8, FIELD_TERRAIN_CELL_SIZE = 12,
    FIELD_TERRAIN_MIN_X = 0x58bc8, FIELD_TERRAIN_MAX_X = 0x58bcc,
    FIELD_TERRAIN_MIN_Z = 0x58bd0, FIELD_TERRAIN_MAX_Z = 0x58bd4,
    FIELD_TERRAIN_ROW_STRIDE = 0x58d36, FIELD_TERRAIN_ROW_COUNT = 0x58d38,
    FIELD_TERRAIN_CELL_CAPACITY = 0x4000,
    FIELD_TERRAIN_LOADED = 0xc,
    FIELD_TERRAIN_DRAW_REGISTERED = 0x58bdc,
    FIELD_TERRAIN_DRAW_TASK_LINK = 4,
    FIELD_TERRAIN_RESOURCE = 0x58be4,
    FIELD_TERRAIN_RESOURCE_CALLBACK = 0x10,
    FIELD_TERRAIN_NODE_RESOURCE = 8
};
/* Neighbor bits follow a 3-by-3 scan, including the unused center bit. */
enum FieldTerrainNeighborMask {
    FIELD_NEIGHBOR_NORTH = 0x2, FIELD_NEIGHBOR_WEST = 0x8,
    FIELD_NEIGHBOR_EAST = 0x20, FIELD_NEIGHBOR_SOUTH = 0x80
};
enum FieldTerrainCellBytes {
    FIELD_CELL_TYPE = 0, FIELD_CELL_EDGE_VARIANT = 1,
    FIELD_CELL_NONE = 0xff
};

/* Sprite instances used by scene effects; coordinates and depth are 20.12 fixed point. */
enum SceneSpriteLayout {
    SCENE_SPRITE_ID = 4, SCENE_SPRITE_GROUP = 8,
    SCENE_SPRITE_FLAGS = 24, SCENE_SPRITE_X = 28,
    SCENE_SPRITE_Y = 32, SCENE_SPRITE_DEPTH = 36
};

/* Phases and state offsets for the battle actor/camera intro sequence. */
enum BattleIntroPhase {
    BATTLE_INTRO_GATHER = 0, BATTLE_INTRO_ANIMATE = 1,
    BATTLE_INTRO_PRESENT = 2, BATTLE_INTRO_CAMERA_OUT = 3,
    BATTLE_INTRO_FINISH = 4
};
/* Alternate battle entrance drops actors onto their home positions. */
enum BattleEntranceLayout {
    BATTLE_ENTRANCE_HEIGHT = 8, BATTLE_ENTRANCE_FALL_SPEED = 0xc,
    BATTLE_ENTRANCE_LANDED = 1, BATTLE_ENTRANCE_GRAVITY = 0x480
};
enum BattleIntroLayout {
    BATTLE_INTRO_FRAME_OFFSET = 4, BATTLE_INTRO_MODE_OFFSET = 0x10,
    BATTLE_INTRO_PHASE_OFFSET = 0x12, BATTLE_INTRO_CAMERA_OFFSET = 0x14
};

/* Nitro joint animation weights and scale components use 12 fractional bits. */
enum { JOINT_ANIMATION_FX_SHIFT = 12 };
/* NitroSDK lock word: atomic flag followed by the current and extension owner IDs. */
typedef struct OSLockWord {
    u32 lockFlag;
    u16 ownerID;
    u16 extension;
} OSLockWord;
enum { OS_LOCK_WORD_OWNER_OFFSET = 4 };
/* Shared cartridge-bus lock used when transferring Slot-2 ownership. */
#define OS_CARTRIDGE_LOCK_ADDRESS 0x02ffffe8
/* Nitro joint animation result: fx32 scales, row-major rotation and translation. */
typedef struct JointAnimationResult {
    u32 flags;
    s32 scale[3];
    s32 scaleEx0[3];
    s32 scaleEx1[3];
    s32 rotation[9];
    s32 translation[3];
} JointAnimationResult;
enum JointAnimationFlags {
    JOINT_SCALE_ONE = 1, JOINT_ROTATION_IDENTITY = 2, JOINT_TRANSLATION_ZERO = 4,
    JOINT_SCALE_EX0_ONE = 8, JOINT_SCALE_EX1_ONE = 16,
    JOINT_SCALE_COMPENSATION = 0x20,
    JOINT_MAPPING_FLAGS = 0x300, JOINT_MAPPING_VALID = 0x100,
    JOINT_MAPPING_INDEX = 0xff
};

typedef s32 (*IntegerScanReader)(void *context, s32 character, s32 operation);
enum IntegerScanState {
    INT_SCAN_SPACE = 1, INT_SCAN_PREFIX = 2, INT_SCAN_LEADING_ZERO = 4,
    INT_SCAN_FIRST_DIGIT = 8, INT_SCAN_DIGITS = 16,
    INT_SCAN_DONE = 32, INT_SCAN_FAILED = 64,
    INT_SCAN_STOP_MASK = 96, INT_SCAN_VALID_MASK = 52
};
enum AsciiCharacterClass {
    ASCII_CLASS_ALPHA = 1, ASCII_CLASS_DIGIT = 8, ASCII_CLASS_SPACE = 256
};

/* 0x28-byte scene actor spawn record; -1 terminates the table and disables flag tests. */
typedef struct {
    s32 id;
    s16 scene;
    s16 angle;
    s32 x;
    s32 z;
    s32 required;
    s32 excluded;
    s32 param;
    s32 alternate;
    s8 mode;
    s8 value;
    s8 field22;
    s8 field23;
    s16 field24;
    s16 field26;
} SceneActorSpawnEntry;

/* Equipment bonuses are cached separately before being added to party totals. */
enum PartyEquipmentLayout {
    PARTY_EQUIPMENT_SLOT_COUNT = 8,
    PARTY_EQUIPMENT_SLOT_STRIDE = 0x128,
    PARTY_WEAPON_ID_OFFSET = 112,
    PARTY_ARMOR_ID_OFFSET = 114,
    PARTY_WEAPON_BONUS_OFFSET = 180,
    PARTY_ARMOR_BONUS_OFFSET = 214
};
enum EquipmentTableKind { EQUIPMENT_TABLE_WEAPON = 0, EQUIPMENT_TABLE_ARMOR = 1 };
/* Equipment list fields within the shared inventory menu buffer. */
enum EquipmentListLayout {
    EQUIPMENT_LIST_CHARACTER = 0x50dc,
    EQUIPMENT_LIST_ORDER = 0x559a,
    EQUIPMENT_LIST_STATS = 0x55b4,
    EQUIPMENT_LIST_STAT_COUNT = 15
};

enum CameraIntroPhase {
    CAMERA_INTRO_SETUP = 0, CAMERA_INTRO_IDLE = 1,
    CAMERA_INTRO_FINISH_FADE = 2, CAMERA_INTRO_RESTART = 3,
    CAMERA_INTRO_PREPARE_FADE = 4, CAMERA_INTRO_FADE = 5,
    CAMERA_INTRO_EXIT = 6, CAMERA_INTRO_SHOW_ACTOR = 7
};
/* Shared camera state offsets used by the scripted intro. */
enum CameraIntroConstants {
    CAMERA_INTRO_FADE_FRAMES = 60,
    CAMERA_INTRO_TIMER_OFFSET = 0xba,
    CAMERA_INTRO_PHASE_OFFSET = 0xbe
};

/* Rotation tracks store a flags word followed by the key-index stream offset. */
typedef struct {
    u32 flags;
    u32 keyIndicesOffset;
} AnimationRotationTrack;
#define ANIMATION_TRACK_STEP_MASK 0xc0000000u
#define ANIMATION_TRACK_STEP_2 0x40000000u
#define ANIMATION_TRACK_LAST_FRAME_MASK 0x1fff0000u
/* Scalar tracks select signed 16-bit rather than 32-bit samples with this bit. */
#define ANIMATION_TRACK_S16_SAMPLES 0x20000000u
#define ANIMATION_LOOP_INTERPOLATION 2

/* Row-major 3x3 matrix with signed 20.12 fixed-point entries. */
typedef struct {
    s32 _00, _01, _02;
    s32 _10, _11, _12;
    s32 _20, _21, _22;
} RotationMatrixFx12;
#define ROTATION_FX12_ONE 4096

/* Intrusive list objects store their two link pointers at linkOffset. */
typedef struct {
    void *head;
    void *tail;
    u16 count;
    u16 linkOffset;
} IntrusiveObjectList;
enum ItemTrickCatalogLayout {
    ITEM_TRICK_LINK_OFFSET = 0x30,
    ITEM_TRICK_NEXT = 0x34,
    ITEM_TRICK_SORT_ORDER = 0x26,
    ITEM_TRICK_VARIANT = 5,
    ITEM_TRICK_ID_LIMIT = 0x33
};

/* Effect spawn positions are copied as three words to preserve their fixed-point bits. */
typedef struct { u32 x, y, z; } EffectPositionWords;
/* Six fixed-point words: 2x2 linear transform followed by x/y translation. */
typedef struct Affine2DWords { u32 w[6]; } Affine2DWords;
/* ARM9 hardware square-root unit, with a 64-bit operand. */
/* TWLRNA manager initialization and selectable channel defaults. */
enum TwlRnaManagerLayout {
    TWLRNA_MANAGER_BYTES = 724, TWLRNA_MANAGER_FIELD_2B4 = 0x2b4,
    TWLRNA_CHANNEL_COUNT = 0x2bc, TWLRNA_CHANNEL_IDS = 0x2c0
};
enum HardwareSqrtConstants {
    HW_SQRT_CONTROL = 0x040002b0, HW_SQRT_RESULT = 0x040002b4,
    HW_SQRT_OPERAND = 0x040002b8, HW_SQRT_MODE_64 = 1, HW_SQRT_BUSY = 0x8000
};
/* Packed 24-byte effect spawn parameters; fields are addressed by EFFECT_SPAWN_* offsets. */
typedef struct EffectSpawnParamWords { u32 words[6]; } EffectSpawnParamWords;
/* Filesystem identity passed by value: archive pointer word followed by file index. */
typedef struct SoundArchiveFileId { u32 archive; u32 fileIndex; } SoundArchiveFileId;
/* Parameters copied by the effect spawner; padding follows the DS ABI. */
typedef struct EffectSpawnParams {
    u32 x, y, z;
    u8 attachmentMode;
    u16 parameter;
    u8 flags;
    u16 field12;
    u8 variant;
} EffectSpawnParams;
enum EffectSpawnLayout {
    EFFECT_SPAWN_POSITION = 0,
    EFFECT_SPAWN_ATTACHMENT_MODE = 0xc,
    EFFECT_SPAWN_PARAMETER = 0xe,
    EFFECT_SPAWN_FLAGS = 0x10,
    EFFECT_SPAWN_FIELD_12 = 0x12,
    EFFECT_SPAWN_VARIANT = 0x14,
    EFFECT_ATTACH_ACTOR = 0,
    EFFECT_ATTACH_REFERENCE = 1,
    EFFECT_ATTACH_POSITION_COPY = 2,
    EFFECT_ATTACH_REFERENCE_4 = 4
};
/* Battle actor views used when health reaches zero. */
enum BattleActorDefeatLayout {
    BATTLE_DEFEAT_ACTOR_FLAGS = 0x80,
    BATTLE_DEFEAT_ACTOR_KIND = 0x8c,
    BATTLE_DEFEAT_UNIT = 0x118,
    BATTLE_DEFEAT_ACTION_CONTEXT = 0x128,
    BATTLE_DEFEAT_UNIT_HP = 4,
    BATTLE_DEFEAT_UNIT_GRID_MASK = 0x70,
    BATTLE_DEFEAT_UNIT_FIELD_BC = 0xbc
};

/* Battle UI owns three scheduled callbacks and ten auxiliary records. */
/* Closing the Change picker restores command selection after its panel collapses. */
enum BattleChangePickerLayout {
    BATTLE_CHANGE_PICKER_PANEL = 0x94,
    BATTLE_CHANGE_PICKER_FLAGS = 0x1c2,
    BATTLE_CHANGE_PICKER_ACTIVE = 4,
    BATTLE_UI_INPUT_FLAGS = 0x144,
    BATTLE_UI_INPUT_CLEAR = 0,
    BATTLE_UI_INPUT_SET = 1,
    BATTLE_UI_INPUT_REMOVE = 2,
    BATTLE_UI_INPUT_TEST = 3
};
enum BattleUiInitialization {
    BATTLE_UI_STATE_SIZE = 0x1fc,
    BATTLE_UI_UPDATE_PRIORITY = 0x3eb,
    BATTLE_UI_DRAW_PRIORITY = 0x3e8,
    BATTLE_UI_UPDATE_TASK = 0,
    BATTLE_UI_DRAW_TASK = 0x14,
    BATTLE_UI_GRID_DRAW_TASK = 0x28,
    BATTLE_UI_OBJECT_LIST = 0x40,
    BATTLE_UI_ENTRY_LIST = 0x4c,
    BATTLE_UI_AUX_RECORDS = 0x110,
    BATTLE_UI_AUX_RECORD_COUNT = 10,
    BATTLE_UI_AUX_RECORD_SIZE = 0x10,
    BATTLE_UI_LIST_1A4 = 0x1a4,
    BATTLE_UI_FLAGS = 0x58,
    BATTLE_UI_CURRENT_TURN = 0xa0,
    BATTLE_UI_SELECTED_COMMAND = 0xbc,
    BATTLE_UI_SELECTED_ACTION = 0xc0,
    BATTLE_UI_ACTIVE_ACTOR = 0x1c4,
    BATTLE_UI_ACTION_ANIMATION = 0x138, BATTLE_UI_ACTION_NAME_ID = 0x13a,
    BATTLE_UI_ACTION_COMMAND = 0x13c,
    BATTLE_UI_SELECTED_RECORD = 0xc8,
    BATTLE_UI_SELECTION_ROW = 0xce,
    BATTLE_UI_SELECTION_COLUMN = 0xb2,
    BATTLE_UI_RECORD_CONFIRMED = 2
};


typedef struct Unk_020895a0 {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkc;
    s32 unk10;
} Unk_020895a0;

typedef struct Elem_02089220 {
    s16 field;
    u8 pad[0x3e];
} Elem_02089220;
/* Party menu records have a 26-byte stride. The flag view reaches the following record. */
typedef struct { u8 pad[0x1a]; s16 flags; } PartyMenuFlagView;
typedef struct { u8 bytes[0x1a]; } PartyMenuItem;
/* Object kinds stored in the transient battle depth-ranking list. */
enum BattleDepthObjectKind {
    BATTLE_DEPTH_ACTOR = 1,
    BATTLE_DEPTH_EFFECT = 2
};
/* Battle party sprite strip: controller, node, and render-descriptor offsets. */
enum BattlePartyStripLayout {
    BATTLE_PARTY_STRIP_NODES = 0x40,
    BATTLE_PARTY_RECORD_BYTES = 0x2c, BATTLE_PARTY_NODE_MODE = 0,
    BATTLE_PARTY_NODE_ACTOR_INDEX = 4, BATTLE_PARTY_NODE_ACTOR = 0x18,
    BATTLE_PARTY_NODE_X = 0xa, BATTLE_PARTY_NODE_Y = 0xc, BATTLE_PARTY_NODE_Z = 0xe,
    BATTLE_PARTY_NODE_OFFSET_X = 0x10, BATTLE_PARTY_NODE_OFFSET_Y = 0x12,
    BATTLE_PARTY_NODE_OFFSET_Z = 0x14, BATTLE_PARTY_NODE_MASK = 0x28,
    BATTLE_PARTY_ACTOR_INDEX = 0x8c, BATTLE_PARTY_PORTRAIT_BASE = 0x86,
    BATTLE_PARTY_SLOT_SPACING = 0x53, BATTLE_PARTY_FIRST_X = 5,
    BATTLE_PARTY_STRIP_FLASH_FRAME = 0x1e4,
    BATTLE_PARTY_STRIP_FLASH_TIMER = 0x1e5,
    BATTLE_PARTY_NODE_SHAKE_TIMER = 8,
    BATTLE_PARTY_NODE_SPRITE = 0x1c,
    BATTLE_PARTY_NODE_NEXT = 0x24,
    BATTLE_PARTY_SPRITE_FLASH_FRAME = 0x28,
    BATTLE_PARTY_SPRITE_FLASH_ENABLED = 0x29,
    BATTLE_PARTY_Y_NORMAL = 0x9e,
    BATTLE_PARTY_Y_HIDDEN = 0xc1,
    BATTLE_PARTY_Y_RAISED = 0x94,
BATTLE_PARTY_KEEP_VALUE = 999,
BATTLE_PARTY_MODE_RAISED = 2, BATTLE_PARTY_MODE_SELECTED = 3,
BATTLE_PARTY_SPRITE_SELECTED = 0x20
};

enum PartyMenuWidgetFlags { MENU_WIDGET_TOUCHED = 2, MENU_WIDGET_ACTIVATED = 4 };
enum PartyMenuInputMask {
    MENU_INPUT_CONFIRM = 1, MENU_INPUT_CANCEL = 2,
    MENU_INPUT_RIGHT = 0x10, MENU_INPUT_LEFT = 0x20,
    MENU_INPUT_UP = 0x40, MENU_INPUT_DOWN = 0x80
};
/* World and time-travel map node discovery fields. */
enum {
    MAP_NODE_MODE_WORLD = 0, MAP_NODE_MODE_TIME = 1,
    MAP_NODE_LINKS = 4, MAP_NODE_NEXT = 0x14, MAP_NODE_ENABLED = 0x18,
 MAP_NODE_DISCOVERED = 0x1c, MAP_NODE_LINK_TARGET = 4, MAP_NODE_LINK_NEXT = 0x10,
    MAP_NODE_FLAGS = 0x20, MAP_NODE_NEW = 1, MAP_NODE_KNOWN = 2,
    MAP_NODE_WORLD_FLAG_BASE = 0x7f, MAP_NODE_TIME_FLAG_BASE = 0xbf,
    MAP_NODE_FIRST_WORLD_FLAG = 0x80, MAP_STATE_DISCOVERY_FLAG_BASE = 0x184
};
/* Expanded time-map destination nodes retain enable and discovery flags. */
enum TimeMapDestinationLayout {
    TIME_MAP_NODE_OWNER = 4,
    TIME_MAP_NODE_NEXT = 0xa4, TIME_MAP_NODE_ENABLED = 0xa8,
    TIME_MAP_NODE_DISCOVERED = 0xac,
    TIME_MAP_NODE_FLAGS = 0xb0, TIME_MAP_NODE_FIRST_ID = 1,
    TIME_MAP_NODE_LAST_ID = 20
};
/* Timed texture strips reveal one segment every thirty frames. */
enum {
    TIMED_STRIP_X = 0, TIMED_STRIP_Y = 1,
    TIMED_STRIP_SOURCE_X = 2, TIMED_STRIP_SOURCE_Y = 3,
    TIMED_STRIP_SEGMENTS = 4, TIMED_STRIP_START = 5, TIMED_STRIP_END = 6,
    TIMED_STRIP_SEGMENT_FRAMES = 30, TIMED_STRIP_SEGMENT_WIDTH = 212,
    TIMED_STRIP_HEIGHT = 16
};
/* Number widgets use adjacent source and destination rectangles. */
typedef struct { s16 x, y, w, h; } UiNumberRect;
enum {
    UI_NUMBER_QUAD = 0x30, UI_NUMBER_SOURCE_RECT = 0x32,
    UI_NUMBER_DEST_RECT = 0x3a, UI_NUMBER_ALPHA = 0x42,
    UI_NUMBER_VALUE = 0x4c, UI_NUMBER_ALIGNMENT = 0x50,
    UI_NUMBER_ALIGN_LEFT = 0, UI_NUMBER_ALIGN_RIGHT = 1,
    UI_NUMBER_ALIGN_RIGHT_TIGHT = 2
};
#define TRUE 1
extern void func_0200e314();
#define FALSE 0
#ifndef NULL
#define NULL ((void*)0)
#endif

/* Credits texture streaming uses two staged upload buffers. */
enum CreditsStreamLayout {
    CREDITS_UPPER_BUFFER = 0x7c, CREDITS_LOWER_BUFFER = 0x80,
    CREDITS_TEXTURE_VRAM_OFFSET = 0x84, CREDITS_PALETTE_VRAM_OFFSET = 0x88,
    CREDITS_TEXTURE_UPLOAD_BYTES = 0x8c, CREDITS_PALETTE_UPLOAD_BYTES = 0x200,
    CREDITS_UPPER_PENDING = 0x90, CREDITS_UPPER_UPLOADED = 0x94,
    CREDITS_LOWER_PENDING = 0x98, CREDITS_LOWER_UPLOADED = 0x9c,
    CREDITS_FRAME = 0x6c, CREDITS_PAGE_FRAME = 0x70,
    CREDITS_LAST_FRAME = 0x1fc2,
    CREDITS_PHASE_SKIP_REQUESTED = 1, CREDITS_PHASE_ENDING = 2,
    CREDITS_SKIP_BUTTON = 8,
    CREDITS_START_FRAME = 180, CREDITS_PAGE_FRAMES = 300,
    CREDITS_PAGE_COUNT = 24,
    CREDITS_PHASE_PLAYING = 0, CREDITS_SELECTED_OPTION = 0xa8,
    CREDITS_SKIP_WAIT_FRAME = 0xa0, CREDITS_SKIP_WAIT_FRAMES = 30,
    CREDITS_LAST_IMAGE_FRAME = 0x1cd4, CREDITS_SUB_TEXT_SCROLL_OFFSET = 242
};

/* Radiant Historia 3x3 battle grid (cells 0-8). */
#define BATTLE_GRID_FREE       (-1)
#define BATTLE_GRID_TAKEN      1
#define BATTLE_GRID_PLACED     (-1) /* unit status: successfully occupied */
#define BATTLE_GRID_BLOCKED    26   /* unit status: needs free-slot search */
#define BATTLE_GRID_UNIT_SETTLED 0x1 /* already at destination cell */
#define BATTLE_GRID_UNIT_QUEUED  0x2 /* present in the priority queue */

/* Packed movement request and reservation-map byte offsets. */
enum BattleGridMoveLayout {
    BATTLE_GRID_SOURCE_CELL = 0,
    BATTLE_GRID_UNIT_SHAPE = 1,
    BATTLE_GRID_DESTINATION_CELL = 2,
    BATTLE_GRID_PLACEMENT_STATUS = 3,
    BATTLE_GRID_RESERVATIONS = 0x38
};

/* Axes accepted by the grid shift and nudge routines. */
enum BattleGridMoveAxis {
    BATTLE_GRID_MOVE_ROWS = 0,
    BATTLE_GRID_MOVE_COLUMNS = 1,
    BATTLE_GRID_MOVE_DIAGONAL = 2
};

/* Cached battle-object turn positions are rebuilt after grid occupancy changes. */
enum BattleTurnRefreshLayout {
    BATTLE_CACHED_TURN_LIST = 0x30, BATTLE_CACHED_TURN_INDEX = 4,
    BATTLE_CACHED_TURN_NEXT = 0xc, BATTLE_CACHED_TURN_FALLBACK = 99,
    BATTLE_TURN_OBJECT_UNIT = 0xc, BATTLE_TURN_OBJECT_KIND = 0x17,
    BATTLE_UI_PHASE = 0x2c, BATTLE_UI_MODE = 0x38,
    BATTLE_UI_SAVED_PHASE = 0x3e, BATTLE_UI_SAVED_MODE = 0x40,
    BATTLE_GRID_FIELD_108 = 0x108
};
#define BATTLE_GRID_WIDTH 3
#define BATTLE_GRID_LAST_CELL 8

enum BattleGridShape {
    BATTLE_GRID_SHAPE_1x1 = 0,
    BATTLE_GRID_SHAPE_2H  = 1, /* two cells horizontal */
    BATTLE_GRID_SHAPE_2V  = 2, /* two cells vertical (anchor + cell-3) */
    BATTLE_GRID_SHAPE_2x2 = 3,
    BATTLE_GRID_SHAPE_NONE = 4
};

/* Skill/move AoE pattern ids used by battle_grid_aoe_mask (arg0[6]). */
enum BattleAoePattern {
    BATTLE_AOE_COL          = 2,  /* anchor + same column down */
    BATTLE_AOE_ROW_NEIGHBOR = 3,  /* horizontal neighbors */
    BATTLE_AOE_PLUS         = 4,  /* orthogonal neighbors */
    BATTLE_AOE_SIDE         = 5,  /* whole player or enemy side */
    BATTLE_AOE_CUSTOM_BITS  = 7,  /* bits from skill +0x38 */
    BATTLE_AOE_L_SHAPE      = 8,
    BATTLE_AOE_RING         = 9,
    BATTLE_AOE_FORWARD_FAN  = 10,
    BATTLE_AOE_RIGHT        = 11, /* cell to the right */
    BATTLE_AOE_ENEMY_SIDE   = 12, /* bits 0xe00 */
    BATTLE_AOE_FULL_COL     = 13,
    BATTLE_AOE_FULL_ROW     = 14,
    BATTLE_AOE_TWO_ROWS     = 15,
    BATTLE_AOE_CROSS        = 16
};

/* Battle-script "cr" condition kinds (digits after cr). */
enum BattleScriptCrKind {
    BATTLE_CR_PARTY_HAS_STATUS   = 1,
    BATTLE_CR_ENEMY_HAS_STATUS   = 2,
    BATTLE_CR_PARTY_HP_PCT       = 3,
    BATTLE_CR_ENEMY_HP_PCT_STUB  = 4,
    BATTLE_CR_NO_PARTY_SPECIES   = 5,
    BATTLE_CR_DEAD_ENEMY_COUNT   = 6,
    BATTLE_CR_SELF_HP_PCT        = 7,
    BATTLE_CR_SELF_HAS_STATUS    = 8,
    BATTLE_CR_PARTY_LACKS_STATUS = 9,
    BATTLE_CR_ENEMY_LACKS_STATUS = 10,
    BATTLE_CR_SELF_LACKS_STATUS  = 11,
    BATTLE_CR_ENEMY_MP_PCT       = 13,
    BATTLE_CR_PARTY_HAS_SPECIES  = 14
};

/* Status index that checks actor flag 0x20000 instead of stats status bits. */
#define BATTLE_CR_SPECIAL_STATUS_INDEX 0x20
#define BATTLE_ACTOR_FLAG_SPECIAL_STATUS 0x20000

/* Battle actor derived-stat ids for actor_calc_battle_stat. */
enum BattleStatId {
    BATTLE_STAT_ATK = 0,
    BATTLE_STAT_MAG = 1,
    BATTLE_STAT_DEF = 2,
    BATTLE_STAT_MDF = 3
};

/*
 * Party unit as indexed from the save blob base (data_02160078[slot]).
 * Slot 0's body begins at +0x38; pad0 absorbs that header so field offsets
 * match absolute addresses used by ((PartySaveSlot *)data_02160078)[slot].
 * Stride is 0x128 (see func_02021f10).
 */
/* Save-slot preview stores three levels/character IDs and two summary words. */
enum SavePreviewLayout {
    SAVE_PREVIEW_LEVELS = 0, SAVE_PREVIEW_CHARACTERS = 3,
    SAVE_PREVIEW_PROGRESS = 6, SAVE_PREVIEW_FLAG = 7,
    SAVE_PREVIEW_WORD_8 = 8, SAVE_PREVIEW_WORD_C = 12,
    SAVE_PREVIEW_PARTY_SIZE = 3,
    SAVE_PREVIEW_LEADER_LEVEL = 0x7b,
    SAVE_PREVIEW_PARTY_ENTRIES = 0x14d0,
    SAVE_PREVIEW_EVENT_WORDS = 0x14f4, SAVE_PREVIEW_FLAGS_WORD = 0x1650,
    SAVE_PREVIEW_PROGRESS_FIRST_BIT = 0xe0, SAVE_PREVIEW_PROGRESS_BITS = 15,
    SAVE_PREVIEW_CHARACTER_LEVEL = 0x43, SAVE_PREVIEW_CHARACTER_ID = 0x42
};
/* Offsets relative to a party body returned by func_02021f10, after the 0x38-byte save header. */
enum PartySaveRecordLayout {
    PARTY_SAVE_BODY_OFFSET = 0x38, PARTY_SAVE_RECORD_BYTES = 0x128,
    PARTY_SAVE_LAST_INDEX = 7, PARTY_SAVE_INVALID_INDEX = 999
};
enum PartySaveBodyLayout {
    PARTY_BODY_UNK_00 = 0, PARTY_BODY_UNK_04 = 4, PARTY_BODY_UNK_08 = 8,
    PARTY_BODY_HP = 0x10, PARTY_BODY_MAX_HP = 0x12,
    PARTY_BODY_MP = 0x14, PARTY_BODY_MAX_MP = 0x16,
    PARTY_BODY_ATK = 0x18, PARTY_BODY_DEF = 0x1a,
    PARTY_BODY_MAG = 0x1c, PARTY_BODY_MDF = 0x1e,
    PARTY_BODY_SPD = 0x20, PARTY_BODY_LUK = 0x22,
    PARTY_BODY_UNK_28 = 0x28, PARTY_BODY_UNK_2A = 0x2a,
    PARTY_BODY_UNK_2C = 0x2c, PARTY_BODY_UNK_2E = 0x2e,
    PARTY_BODY_UNK_30 = 0x30, PARTY_BODY_UNK_32 = 0x32,
    PARTY_BODY_UNK_34 = 0x34, PARTY_BODY_NAME_ID = 0x38,
    PARTY_BODY_PORTRAIT_ID = 0x3a, PARTY_BODY_UNK_3C = 0x3c,
    PARTY_BODY_CHARACTER_ID = 0x42, PARTY_BODY_LEVEL = 0x43,
    PARTY_BODY_UNK_44 = 0x44, PARTY_BODY_UNK_45 = 0x45,
    PARTY_BODY_EQUIPMENT = 0x46, PARTY_BODY_SKILLS = 0x4e,
    PARTY_BODY_MANA_SKILLS = 0x6c,
    PARTY_EQUIPMENT_COUNT = 8, PARTY_SKILL_COUNT = 30, PARTY_MANA_SKILL_COUNT = 15
};
/* Sound FIFO callback tokens contain a slot byte and a generation byte. */
typedef struct SoundFifoCallbackSlot {
    void (*callback)(void *);
    void *argument;
    u8 generation;
    u8 padding[3];
} SoundFifoCallbackSlot;
enum { SOUND_FIFO_CALLBACK_SLOT_BYTES = 12 };

typedef struct PartySaveSlot {
    u8 pad0[0x44];
    u32 skill_mask;     /* +0x44: bits for skills 11..40 */
    u16 hp;             /* +0x48 */
    u16 hp_max;         /* +0x4a */
    u16 mp;             /* +0x4c */
    u16 mp_max;         /* +0x4e */
    u16 atk;            /* +0x50 */
    u16 def;            /* +0x52 */
    u16 mag;            /* +0x54 */
    u16 mdf;            /* +0x56 */
    u16 spd;            /* +0x58 */
    u16 luk;            /* +0x5a */
    u8 pad5c[4];
    u16 unk_60;
    u16 unk_62;
    u16 unk_64;
    u16 unk_66;
    u16 unk_68;
    u16 unk_6a;
    u16 unk_6c;
    u16 mana_mask;      /* +0x6e: bits for mana skills 101..115 */
    u16 name_id;        /* +0x70 */
    u16 portrait_id;    /* +0x72 */
    u8 pad74[6];
    u8 char_id;         /* +0x7a: species/row id in _User.csv */
    u8 level;           /* +0x7b */
    u8 unk_7c;
    u8 unk_7d;
    u8 equipment[8];    /* +0x7e */
    u8 skills[30];      /* +0x86: skill ids (base 11) */
    u8 mana_skills[15]; /* +0xa4: mana skill ids (base 101) */
    u8 pad_b3[0x128 - 0xb3];
} PartySaveSlot;

/* Touching either horizontal edge scrolls the active menu strip. */
enum MenuEdgeScrollLayout {
    MENU_EDGE_SCROLL_TOUCH_Y = 0x1ce, MENU_EDGE_SCROLL_OFFSET = 0x1e0,
    MENU_EDGE_SCROLL_LEFT_ENABLED = 0x224, MENU_EDGE_SCROLL_RIGHT_ENABLED = 0x230,
    MENU_EDGE_SCROLL_STEP = 0x238,
    MENU_FLAGS_OFFSET = 0x1a0,
    MENU_FLAGS_RESET = 0,
    MENU_FLAGS_SET = 1,
    MENU_FLAGS_CLEAR = 2,
    MENU_FLAGS_TEST = 3,
    MENU_EDGE_SCROLL_LEFT_MIN = 0, MENU_EDGE_SCROLL_LEFT_MAX = 32,
    MENU_EDGE_SCROLL_RIGHT_MIN = 230, MENU_EDGE_SCROLL_RIGHT_MAX = 262,
    MENU_EDGE_SCROLL_TOP = -20, MENU_EDGE_SCROLL_BOTTOM = 212
};

/* Widget slide rules are copied as four halfwords to preserve the table's layout. */
typedef struct UiSlideWidgetRule { s16 widgetId; s16 edge; } UiSlideWidgetRule;
typedef struct UiSlideRulePairStorage { u16 halfwords[4]; } UiSlideRulePairStorage;
enum UiSlideRuleConstant {
    UI_SLIDE_EDGE_BOTTOM = 0, UI_SLIDE_EDGE_TOP = 1,
    UI_SLIDE_SCREEN_HEIGHT = 160, UI_SLIDE_TEXT_WIDGET = 13,
    UI_SLIDE_TEXT_INSET = 5, UI_SLIDE_RULE_PAIR_COUNT = 2
};

/* A cartridge worker copies each request before executing and completing it. */
typedef struct CartridgeTask {
    u32 execute;
    u32 complete;
    u32 result;
    u32 arguments[6];
} CartridgeTask;
enum CartridgeWorkerLayout {
    CARTRIDGE_WORKER_PENDING_TASK = 0xc0,
    CARTRIDGE_WORKER_TASK_STORAGE = 0xc4,
    CARTRIDGE_WORKER_STACK_BYTES = 0x400,
    CARTRIDGE_WORKER_PRIORITY = 20,
    CARTRIDGE_TASK_BYTES = 0x24,
    CARTRIDGE_WORKER_BUSY_FROM_GLOBAL = 0x26
};

/* Initial orbit and update-task settings for the field camera controller. */
/* Common tail fields of actor script commands and their execution state. */
enum ActorScriptCommandLayout {
    ACTOR_SCRIPT_STATE = 0x128,
    ACTOR_COMMAND_FLAGS = 0x14, ACTOR_COMMAND_ANIMATION = 0x18,
    ACTOR_SCRIPT_TIMER = 0x1c, ACTOR_SCRIPT_PROGRESS = 0x14,
    ACTOR_SCRIPT_FLAGS = 0x40
};

/* Texture SRT evaluators clamp a 20.12 frame and select texture-coordinate generation. */
enum TextureSrtEvaluationLayout {
    TEXTURE_SRT_ANIMATION_FRAME = 0, TEXTURE_SRT_ANIMATION_RESOURCE = 8,
    TEXTURE_SRT_FRAME_COUNT = 4,
    TEXTURE_SRT_RESULT_PRESENT = 8,
    TEXTURE_SRT_TEXGEN_MASK = 0xc0000000u,
    TEXTURE_SRT_TEXGEN_TEXCOORD = 0x40000000u
};

/* Texture-pattern animation keys select a texture and an optional palette. */
enum TexturePatternAnimationLayout {
    TEXTURE_PATTERN_ANIMATION_FRAME = 0,
    TEXTURE_PATTERN_ANIMATION_RESOURCE = 8,
    TEXTURE_PATTERN_ANIMATION_TEXTURE_RESOURCE = 0x14,
    TEXTURE_PATTERN_FRAME_COUNT = 4,
    TEXTURE_PATTERN_KEY_TEXTURE = 2, TEXTURE_PATTERN_KEY_PALETTE = 3,
    TEXTURE_PATTERN_NO_PALETTE = 0xff
};

/* Battle grid cells own a list of occupants and a fixed-point world position. */
enum BattleGridCellLayout {
    BATTLE_GRID_CELL_BYTES = 0x3c, BATTLE_GRID_CELL_INDEX = 0,
    BATTLE_GRID_CELL_COLUMN = 1, BATTLE_GRID_CELL_X = 4,
    BATTLE_GRID_CELL_Y = 8, BATTLE_GRID_CELL_Z = 12,
    BATTLE_GRID_CELL_OCCUPANTS = 0x10, BATTLE_GRID_CELL_LIST_LINK = 8,
 BATTLE_GRID_OCCUPANCY_SLOT_COUNT = 12,
    BATTLE_GRID_CELL_OCCUPANT_COUNT = 2, BATTLE_GRID_OCCUPANT_ACTOR = 0,
 BATTLE_GRID_OCCUPANT_NEXT = 0xc,
    BATTLE_GRID_CELL_HEIGHT = 0x20000
};

/* Interleaved signed Q12 sine/cosine samples discard four low binary-angle bits. */
enum SinCosTableLayout {
    SINCOS_ANGLE_INDEX_SHIFT = 4,
    SINCOS_SAMPLE_STRIDE = 2,
    SINCOS_COSINE_INDEX = 1
};

enum FieldCameraInitialSettings {
    FIELD_CAMERA_TASK_SIZE = 0x50,
    FIELD_CAMERA_DEFAULT_DISTANCE = 0x226000,
    FIELD_CAMERA_DEFAULT_PITCH = 0x1555,
    FIELD_CAMERA_DEFAULT_YAW = 0x2000,
    FIELD_CAMERA_TASK_PRIORITY = 0x3f8
};

#endif
/* Saved currency is capped at 9,999,999. */
#define SAVED_MONEY_OFFSET 0x28
#define SAVED_MONEY_MAX 9999999
/* Microphone capture wraps within a 1 KiB sample buffer. */
#define MICROPHONE_SAMPLE_BUFFER_BYTES 0x400
