#ifndef SBC_RENDER_H
#define SBC_RENDER_H
#include "common.h"
#include "sbc_billboard.h"

/* SBC execution state; address-valued words retain the game's 32-bit layout. */
typedef struct SbcRenderState {
    u32 command;
    u32 render_object;
    u32 flags;
    u32 callbacks[32];
    u8 callback_timing[32];
    u8 unk_0xac[0x18];
    u32 unk_0xc4;
    u8 unk_0xc8[0x0c];
    u32 node_info;
    u32 materials;
    u32 shapes;
    u32 position_scale;
    u32 inverse_position_scale;
    u32 get_joint_scale;
    u32 send_joint_srt;
    u32 send_texture_srt;
    u8 unk_0xf4[0x94];
} SbcRenderState;

/* Joint translation is stored as three fixed-point words after its result matrices. */
enum SbcJointTranslationLayout {
    SBC_JOINT_TRANSLATION_ZERO = 4,
    SBC_JOINT_TRANSLATION_X = 0x4c, SBC_JOINT_TRANSLATION_Y = 0x50,
    SBC_JOINT_TRANSLATION_Z = 0x54,
    SBC_NODE_TRANSLATION_X = 4, SBC_NODE_TRANSLATION_Y = 8,
    SBC_NODE_TRANSLATION_Z = 0xc
};
enum SbcRenderConstants {
    SBC_SHAPE_TABLE = 0xdc,
    SBC_STATE_SKIP_SHAPE = 2,
    SBC_MATERIAL_TABLE = 0xd8,
    SBC_CURRENT_MATERIAL_ID = 0xad,
    SBC_STATE_MATERIAL_VALID = 8,
    SBC_RENDER_STATE_SIZE = 0x188,
    SBC_CALLBACK_COUNT = 32,
    SBC_OPCODE_MASK = 0x1f, SBC_COMMAND_OPTION_MASK = 0xe0,
    SBC_STATE_VISIBLE = 1,
    SBC_STATE_NODE_VALID = 4,
    SBC_STATE_CALLBACK_HANDLED = 0x40,
    SBC_SKIP_NODE = 0x200,
    SBC_MATRIX_CALLBACK = 0x18, SBC_MATRIX_CALLBACK_TIMING = 0x8f,
    SBC_MATRIX_RESTORE_COMMAND = 0x14,
    SBC_NODE_CALLBACK = 0x14,
    SBC_NODE_CALLBACK_TIMING = 0x8e,
    SBC_CURRENT_NODE_ID = 0xac,
    SBC_VISIBILITY_RESULT_POINTER = 0xb8,
    SBC_VISIBILITY_RESULT_BUFFER = 0x184,
    SBC_OBJECT_ANIMATION_MASKS_DIRTY = 0x10,
    SBC_OBJECT_MATERIAL_ANIMATION = 8,
    SBC_OBJECT_JOINT_ANIMATION = 0x10,
    SBC_OBJECT_MATERIAL_MASK = 0x3c,
    SBC_OBJECT_JOINT_MASK = 0x44,
    SBC_OBJECT_ANIMATION_MASK_SIZE = 8,
    SBC_OBJECT_VISIBILITY_ANIMATION = 0x18,
    SBC_OBJECT_VISIBILITY_EVALUATOR = 0x1c,
    SBC_OBJECT_VISIBILITY_MASK = 0x4c,
    SBC_STATE_RETURN = 0x20,
    SBC_NO_MATERIAL_CACHE = 0x80,
    SBC_SKIP_DRAW = 0x400,
    SBC_SHAPE_CALLBACK = 0x20, SBC_SHAPE_CALLBACK_TIMING = 0x91,
    SBC_SHAPE_DISPLAY_LIST_OFFSET = 8, SBC_SHAPE_DISPLAY_LIST_SIZE = 12,
    SBC_CALLBACK_MIDDLE = 2,
    SBC_DISPLAY_LIST_CALLBACK = 0x34,
    SBC_DISPLAY_LIST_CALLBACK_TIMING = 0x96,
    SBC_DISPLAY_LIST_COMMAND_BYTES = 9
};
/* Joint-animation objects map animation tracks to model node IDs. */
enum JointAnimationMapLayout {
    JOINT_ANIMATION_FRAME = 0, JOINT_ANIMATION_FRAME_COUNT = 4,
    JOINT_ANIMATION_FRAME_SHIFT = 12,
    JOINT_ANIMATION_RESOURCE = 8, JOINT_ANIMATION_EVALUATOR = 0xc,
    JOINT_ANIMATION_NODE_COUNT = 0x19, JOINT_ANIMATION_NODE_MAP = 0x1a,
    MODEL_NODE_COUNT = 0x17,
    JOINT_ANIMATION_TRACK_COUNT = 6, JOINT_ANIMATION_TRACK_OFFSETS = 0x14,
    JOINT_ANIMATION_MAP_VALID = 0x100
};
#endif
