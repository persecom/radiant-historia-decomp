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

enum SbcRenderConstants {
    SBC_RENDER_STATE_SIZE = 0x188,
    SBC_CALLBACK_COUNT = 32,
    SBC_STATE_VISIBLE = 1,
    SBC_STATE_RETURN = 0x20,
    SBC_NO_MATERIAL_CACHE = 0x80,
    SBC_SKIP_DRAW = 0x400
};
#endif
