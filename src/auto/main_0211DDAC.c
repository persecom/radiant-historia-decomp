/* 13 functions from 0x0211DDAC to 0x0211EA84 (main), found by ds-decomp. */
#include "common.h"
#include "sbc_render.h"
typedef struct {u32 x,y;} Pair_0211e3ec;
extern u8 data_02170464[];
extern const u32 data_02144f08[];
extern u8 data_021701fc[];
extern void *data_02170460;

extern void func_02008e24(u32, void *, u32);
extern void func_02008e68(void *, u32, u32);
extern u32 data_02155f54[];
extern u32 data_02155f48[];
extern u32 data_02155f60[];
extern void func_0211de7c(void *, void *);

extern void (*data_02156070[])(void *, u32);
extern void (*data_02155f80[])(void *);
extern void (*data_02155f90[])(void *);
/* OR together mapped animation results, reporting whether any evaluator ran. */
s32 func_0211ddac(u32 *result, u8 *animation, u32 modelIndex) {
    s32 evaluated = 0;
    *result = 0;
    do {
        if (modelIndex < *(u8 *)(animation + NITRO_ANIM_MAP_COUNT)) {
            u16 mapping = *(u16 *)(animation + NITRO_ANIM_MAP + modelIndex * 2);
            if ((mapping & NITRO_ANIM_MAP_FLAGS) == NITRO_ANIM_MAP_ENABLED) {
                void (*evaluate)(u32 *, u8 *, u32) = *(void (**)(u32 *, u8 *, u32))(animation + NITRO_ANIM_EVALUATE);
                if (evaluate != NULL) {
                    u32 animationResult;
                    evaluate(&animationResult, animation, mapping & NITRO_ANIM_MAP_INDEX);
                    *result |= animationResult;
                    evaluated = 1;
                }
            }
        }
        animation = *(u8 **)(animation + NITRO_ANIM_NEXT);
    } while (animation != NULL);
    return evaluated;
}

void func_0211de34(u8 *state) {
    /* Dispatch SBC rendering commands until a return command ends execution. */
    do {
        u8 command;
        ((SbcRenderState *)state)->flags &= ~SBC_STATE_CALLBACK_HANDLED;
        command = **(u8 **)state;
        data_02156070[command & SBC_OPCODE_MASK](state, command & SBC_COMMAND_OPTION_MASK);
    } while ((((SbcRenderState *)state)->flags & SBC_STATE_RETURN) == 0);
}

/* Initialize the model's SBC render state, install its callback, and execute its commands. */
void func_0211de7c(void *state, void *render_object) {
    func_02008e68(0, state, SBC_RENDER_STATE_SIZE);
    ((SbcRenderState *)state)->unk_0xc4 = 1;
    ((SbcRenderState *)state)->flags = 1;
    if (*(u32 *)((u8 *)render_object + 0x30) == 0) {
        u8 *model = *(u8 **)((u8 *)render_object + 4);
        ((SbcRenderState *)state)->command = (u32)(model + *(u32 *)(model + 4));
    } else {
        ((SbcRenderState *)state)->command = *(u32 *)((u8 *)render_object + 0x30);
    }
    ((SbcRenderState *)state)->render_object = (u32)render_object;
    ((SbcRenderState *)state)->node_info = (u32)(*(u8 **)((u8 *)render_object + 4) ? *(u8 **)((u8 *)render_object + 4) + 0x40 : 0);
    {
        u32 resolved_address;
        if (*(u8 **)((u8 *)render_object + 4) != 0 && *(u32 *)(*(u8 **)((u8 *)render_object + 4) + 8) != 0) {
            resolved_address = (u32)(*(u8 **)((u8 *)render_object + 4) + *(u32 *)(*(u8 **)((u8 *)render_object + 4) + 8));
        } else {
            resolved_address = 0;
        }
        ((SbcRenderState *)state)->materials = resolved_address;
    }
    {
        u32 resolved_address;
        if (*(u8 **)((u8 *)render_object + 4) != 0 && *(u32 *)(*(u8 **)((u8 *)render_object + 4) + 0xc) != 0) {
            resolved_address = (u32)(*(u8 **)((u8 *)render_object + 4) + *(u32 *)(*(u8 **)((u8 *)render_object + 4) + 0xc));
        } else {
            resolved_address = 0;
        }
        ((SbcRenderState *)state)->shapes = resolved_address;
    }
    ((SbcRenderState *)state)->get_joint_scale = data_02155f54[*(u8 *)(*(u8 **)((u8 *)render_object + 4) + 0x15)];
    ((SbcRenderState *)state)->send_joint_srt = data_02155f48[*(u8 *)(*(u8 **)((u8 *)render_object + 4) + 0x15)];
    ((SbcRenderState *)state)->send_texture_srt = data_02155f60[*(u8 *)(*(u8 **)((u8 *)render_object + 4) + 0x16)];
    ((SbcRenderState *)state)->position_scale = *(u32 *)(*(u8 **)((u8 *)render_object + 4) + 0x1c);
    ((SbcRenderState *)state)->inverse_position_scale = *(u32 *)(*(u8 **)((u8 *)render_object + 4) + 0x20);
    if (*(u32 *)((u8 *)render_object + 0x20) != 0 && *(u8 *)((u8 *)render_object + 0x24) < SBC_CALLBACK_COUNT) {
        ((SbcRenderState *)state)->callbacks[*(u8 *)((u8 *)render_object + 0x24)] = *(u32 *)((u8 *)render_object + 0x20);
        ((SbcRenderState *)state)->callback_timing[*(u8 *)((u8 *)render_object + 0x24)] = *(u8 *)((u8 *)render_object + 0x25);
    }
    if (*(u32 *)((u8 *)render_object + 0) & 1) ((SbcRenderState *)state)->flags |= SBC_NO_MATERIAL_CACHE;
    if (*(u32 *)((u8 *)render_object + 0) & 2) ((SbcRenderState *)state)->flags |= SBC_SUPPRESS_GEOMETRY;
    if (*(u32 *)((u8 *)render_object + 0) & 4) ((SbcRenderState *)state)->flags |= SBC_SKIP_BILLBOARD;
    if (*(u32 *)((u8 *)render_object + 0) & 8) ((SbcRenderState *)state)->flags |= SBC_SKIP_DRAW;
    if (*(u32 *)((u8 *)render_object + 0x28) != 0) {
        ((void (*)(u8 *))(*(u32 *)((u8 *)render_object + 0x28)))(state);
    }
    func_0211de34(state);
    *(u32 *)((u8 *)render_object + 0) &= ~1;
}

void func_0211e014(u32 *animatedIndexMask, u8 *animation) {
    /* Collect enabled model indices from every animation in the chain. */
    while (animation != NULL) {
        s32 modelIndex;
        for (modelIndex = 0; modelIndex < *(u8 *)(animation + NITRO_ANIM_MAP_COUNT); modelIndex++) {
            if (*(u16 *)(animation + NITRO_ANIM_MAP + modelIndex * 2) & NITRO_ANIM_MAP_ENABLED) {
                animatedIndexMask[modelIndex >> 5] |= 1 << (modelIndex & 0x1F);
            }
        }
        animation = *(u8 **)(animation + NITRO_ANIM_NEXT);
    }
}

/* Refresh dirty animation masks, then render using the shared state or a temporary state. */
void func_0211e078(u8 *renderObject) {
    u8 temporaryState[SBC_RENDER_STATE_SIZE];
    if ((*(u32 *)renderObject & SBC_OBJECT_ANIMATION_MASKS_DIRTY) == SBC_OBJECT_ANIMATION_MASKS_DIRTY) {
        s32 zero = 0, maskSize = SBC_OBJECT_ANIMATION_MASK_SIZE;
        func_02008e24(zero, renderObject + SBC_OBJECT_MATERIAL_MASK, maskSize);
        func_02008e24(zero, renderObject + SBC_OBJECT_JOINT_MASK, maskSize);
        func_02008e24(zero, renderObject + SBC_OBJECT_VISIBILITY_MASK, maskSize);
        if (*(void **)(renderObject + SBC_OBJECT_MATERIAL_ANIMATION))
            func_0211e014((u32 *)(renderObject + SBC_OBJECT_MATERIAL_MASK), *(u8 **)(renderObject + SBC_OBJECT_MATERIAL_ANIMATION));
        if (*(void **)(renderObject + SBC_OBJECT_JOINT_ANIMATION))
            func_0211e014((u32 *)(renderObject + SBC_OBJECT_JOINT_MASK), *(u8 **)(renderObject + SBC_OBJECT_JOINT_ANIMATION));
        if (*(void **)(renderObject + SBC_OBJECT_VISIBILITY_ANIMATION))
            func_0211e014((u32 *)(renderObject + SBC_OBJECT_VISIBILITY_MASK), *(u8 **)(renderObject + SBC_OBJECT_VISIBILITY_ANIMATION));
        *(u32 *)renderObject &= ~SBC_OBJECT_ANIMATION_MASKS_DIRTY;
    }
    if (data_02170460) func_0211de7c(data_02170460, renderObject);
    else {
        data_02170460 = temporaryState;
        func_0211de7c(temporaryState, renderObject);
        data_02170460 = NULL;
    }
}

void func_0211e158(u8 *state) {
    /* Invoke the NOP callback and advance to the next SBC command. */
    void (*callback)(void *) = (void (*)(void *))((SbcRenderState *)state)->callbacks[0];
    if (callback != NULL) {
        callback(state);
    }
    *(u8 **)state += 1;
}

/* Invoke the RET callback and stop SBC command execution. */
void func_0211e180(u8 *state)
{
    void (*callback)(void *) = (void (*)(void *))((SbcRenderState *)state)->callbacks[1];
    if (callback != NULL)
    {
        callback(state);
    }
    ((SbcRenderState *)state)->flags |= SBC_STATE_RETURN;
}

void func_0211e1a8(u8 *state) {
    /* Evaluate an SBC NODE visibility command with callbacks before evaluation, application, and completion. */
    u32 flags = *(u32 *)(state + 8);
    if (!(flags & SBC_SKIP_NODE)) {
        u32 nodeId = (*(u8 **)state)[1];
        u32 callbackTiming;
        u32 handled;

        state[SBC_CURRENT_NODE_ID] = (u8)nodeId;
        *(u32 *)(state + 8) = flags | SBC_STATE_NODE_VALID;
        *(u32 *)(state + SBC_VISIBILITY_RESULT_POINTER) = (u32)(state + SBC_VISIBILITY_RESULT_BUFFER);

        callbackTiming = *(void **)(state + SBC_NODE_CALLBACK) != NULL ? state[SBC_NODE_CALLBACK_TIMING] : 0;
        if (callbackTiming == 1) {
            *(u32 *)(state + 8) &= ~SBC_STATE_CALLBACK_HANDLED;
            (*(void (**)(void *))(state + SBC_NODE_CALLBACK))(state);
            callbackTiming = *(void **)(state + SBC_NODE_CALLBACK) != NULL ? state[SBC_NODE_CALLBACK_TIMING] : 0;
            handled = *(u32 *)(state + 8) & SBC_STATE_CALLBACK_HANDLED;
        } else {
            handled = 0;
        }
        if (!handled) {
            u8 *renderObject = *(u8 **)(state + 4);
            void *visibilityAnimation = *(void **)(renderObject + SBC_OBJECT_VISIBILITY_ANIMATION);
            if (visibilityAnimation == NULL || !(*(u32 *)(renderObject + SBC_OBJECT_VISIBILITY_MASK + (nodeId >> 5) * 4) & (1 << (nodeId & 0x1f))) ||
                !(*(s32 (**)(void *, void *, u32))(renderObject + SBC_OBJECT_VISIBILITY_EVALUATOR))(*(void **)(state + SBC_VISIBILITY_RESULT_POINTER), visibilityAnimation, nodeId)) {
                **(u32 **)(state + SBC_VISIBILITY_RESULT_POINTER) = (*(u8 **)state)[2] & 1;
            }
        }
        if (callbackTiming == 2) {
            *(u32 *)(state + 8) &= ~SBC_STATE_CALLBACK_HANDLED;
            (*(void (**)(void *))(state + SBC_NODE_CALLBACK))(state);
            callbackTiming = *(void **)(state + SBC_NODE_CALLBACK) != NULL ? state[SBC_NODE_CALLBACK_TIMING] : 0;
            handled = *(u32 *)(state + 8) & SBC_STATE_CALLBACK_HANDLED;
        } else {
            handled = 0;
        }
        if (!handled) {
            if (**(u32 **)(state + SBC_VISIBILITY_RESULT_POINTER) != 0) {
                *(u32 *)(state + 8) |= SBC_STATE_VISIBLE;
            } else {
                *(u32 *)(state + 8) &= ~SBC_STATE_VISIBLE;
            }
        }
        if (callbackTiming == 3) {
            *(u32 *)(state + 8) &= ~SBC_STATE_CALLBACK_HANDLED;
            (*(void (**)(void *))(state + SBC_NODE_CALLBACK))(state);
        }
    }
    *(u8 **)state += 3;
}

extern void func_021205ec(u32, void *, u32);
void func_0211e320(u8 *state) {
    /* Restore the SBC matrix stack slot for visible nodes, with before/after callbacks. */
    u32 flags = *(u32 *)(state + 8);
    if (!(flags & SBC_SKIP_NODE) && (flags & SBC_STATE_VISIBLE)) {
        u32 callbackTiming = *(void **)(state + SBC_MATRIX_CALLBACK) != NULL ? state[SBC_MATRIX_CALLBACK_TIMING] : 0;
        u32 handled;
        if (callbackTiming == 1) {
            *(u32 *)(state + 8) &= ~SBC_STATE_CALLBACK_HANDLED;
            (*(void (**)(void *))(state + SBC_MATRIX_CALLBACK))(state);
            callbackTiming = *(void **)(state + SBC_MATRIX_CALLBACK) != NULL ? state[SBC_MATRIX_CALLBACK_TIMING] : 0;
            handled = *(u32 *)(state + 8) & SBC_STATE_CALLBACK_HANDLED;
        } else handled = 0;
        if (!handled) {
            u32 matrixSlot = (*(u8 **)state)[1];
            if (!(*(u32 *)(state + 8) & SBC_SUPPRESS_GEOMETRY)) func_021205ec(SBC_MATRIX_RESTORE_COMMAND, &matrixSlot, 1);
        }
        if (callbackTiming == 3) {
            *(u32 *)(state + 8) &= ~SBC_STATE_CALLBACK_HANDLED;
            (*(void (**)(void *))(state + SBC_MATRIX_CALLBACK))(state);
        }
    }
    *(u8 **)state += 2;
}

#pragma push
#pragma opt_lifetimes off
