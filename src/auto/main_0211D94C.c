/* 24 functions from 0x0211CDC8 to 0x0211DDAC (main), found by ds-decomp. */
#include "common.h"

extern u8 data_021701fc[];
extern u8 data_0217032c[];
extern u8 data_02170248[];
extern u8 data_021702fc[];
extern u8 data_021702b8[];
extern u8 data_0217035c[];
extern void func_02001194(u8 *, u8 *);
extern void func_02001508(u8 *, u8 *, u8 *);
extern void func_02001160(u8 *, u8 *, u32, u32, u32);
extern void func_0211d814(void);
extern void func_0200439c(void);
extern void func_020043f8(void *, u32, u32);
extern void func_02004544(void);
extern void func_02004588(void);
extern void func_020045bc(void *, u32, u32);
extern void func_0200462c(void);
extern void func_021205ec(u32, void *, s32);
extern s32 func_0211d144(void *, void *);
extern s32 func_0211d3a0(void *, void *);
void func_0211d238(u8 *);
void func_0211d49c(u8 *arg0);

static inline u8 *get_material_0211cf5c(u8 *base, u32 idx);
static inline void *get_res_data_by_idx(const u8 *dict, u32 idx) {
    if (dict != NULL && idx < *(const u8 *)(dict + 1)) {
        u16 ofs = *(const u16 *)(dict + 6);
        u16 unit = *(const u16 *)(dict + ofs);
        return (void *)((dict + ofs + 4) + unit * idx);
    }
    return NULL;
}
static inline u8 *get_material_0211cf5c(u8 *base, u32 idx) {
 if (base) { u32 *entry=get_res_data_by_idx(base+4,idx); if(entry) return base+*entry; }
 return NULL;
}

#pragma schedule off

s32 func_02001fb0(s32,s32);
#pragma peephole off

#pragma peephole on

void *func_02120c74(void *, void *);
void func_0211cf5c(void *, void *, void *, void *);
#pragma opt_propagation off
#pragma opt_common_subs off
#pragma opt_strength_reduction off

#pragma opt_strength_reduction on
#pragma opt_common_subs on
#pragma opt_propagation on

#pragma scheduling off

#pragma scheduling reset

extern u8 data_02170204[];
extern void func_020010d8(void *);
extern void func_02001834(void *);
extern void func_02000cb4(void *);

extern u8 data_0217035c[];

extern u8 data_02170248[];
extern u8 data_021702fc[];
extern void func_02001194(u8 *, u8 *);
extern u8 data_021702b8[];
extern void func_02001508(u8 *, u8 *, u8 *);
extern void func_02001160(u8 *, u8 *, u32, u32, u32);

#pragma push
#pragma opt_propagation off

#pragma push
#pragma optimize 3
/* Accumulate a weighted scale vector, treating an implicit unit scale as (1, 1, 1). */
void func_0211d94c(s32 *accumulatedScale, s32 *sampleScale, s32 weight, s32 scaleIsOne)
{
  if (scaleIsOne)
  {
    s32 x = accumulatedScale[0] + weight;
    s32 y = accumulatedScale[1] + weight;
    s32 z = accumulatedScale[2] + weight;
    accumulatedScale[1] = y;
    accumulatedScale[2] = z;
    accumulatedScale[0] = x;
  }
  else
  {
    s32 x = accumulatedScale[0] + ((weight * sampleScale[0]) >> JOINT_ANIMATION_FX_SHIFT);
    s32 y = accumulatedScale[1] + ((weight * sampleScale[1]) >> JOINT_ANIMATION_FX_SHIFT);
    s32 z = accumulatedScale[2] + ((weight * sampleScale[2]) >> JOINT_ANIMATION_FX_SHIFT);
    *((volatile s32 *) accumulatedScale) = x;
    *((volatile s32 *) (accumulatedScale + 1)) = y;
    *((volatile s32 *) (accumulatedScale + 2)) = z;
  }
}
#pragma pop
extern void func_02008e68(u8, void *, u32);
extern void func_02008e38(const void *, void *, u32);
extern s32 func_02001fb0(s32, s32);
extern void func_02002194(void *, void *, void *);
extern void func_02002274(void *, void *);
/* Blend mapped joint animations by weight and reconstruct an orthonormal rotation, retaining fallback rows. */
BOOL func_0211d9bc(u8 *pResult, u8 *pAnmObj, u32 nodeID) {
    u8 sampleResult[sizeof(JointAnimationResult)];
    u8 firstRotationRow0[0xc];
    u8 firstRotationRow2[0xc];
    s32 totalWeight;
    u8 *animation;
    s32 mappedAnimationCount;
    s32 animationIndex;
    u8 *lastMappedAnimation;

    if (pAnmObj == NULL) {
        return FALSE;
    }

    if (*(u8 **)(pAnmObj + 0x10) == NULL) {
        if (nodeID < *(u8 *)(pAnmObj + 0x19)) {
            u16 nodeMapping = *(u16 *)(pAnmObj + 0x1a + nodeID * 2);
            if ((nodeMapping & JOINT_MAPPING_FLAGS) == JOINT_MAPPING_VALID) {
                void (*evaluateJoint)(u8 *, u8 *, u32) = *(void (**)(u8 *, u8 *, u32))(pAnmObj + 0xc);
                if (evaluateJoint == NULL) {
                    return FALSE;
                }
                evaluateJoint(pResult, pAnmObj, nodeMapping & JOINT_MAPPING_INDEX);
                return TRUE;
            }
            return FALSE;
        }
        return FALSE;
    }

    totalWeight = 0;
    mappedAnimationCount = 0;
    animationIndex = 0;
    animation = pAnmObj;

    do {
        if (nodeID < *(u8 *)(animation + 0x19)) {
            u16 nodeMapping = *(u16 *)(animation + 0x1a + nodeID * 2);
            if ((nodeMapping & JOINT_MAPPING_FLAGS) == JOINT_MAPPING_VALID) {
                s32 blendWeight = *(s32 *)(animation + 4);
                if (blendWeight > 0x1000) {
                    totalWeight += 0x1000;
                } else if (blendWeight > 0) {
                    totalWeight += blendWeight;
                }
                lastMappedAnimation = animation;
                mappedAnimationCount++;
            }
        }
        animation = *(u8 **)(animation + 0x10);
    } while (animation != NULL);

    if (totalWeight == 0) {
        return FALSE;
    }

    if (mappedAnimationCount == 1) {
        void (*evaluateJoint)(u8 *, u8 *, u32) = *(void (**)(u8 *, u8 *, u32))(lastMappedAnimation + 0xc);
        u16 nodeMapping = *(u16 *)(lastMappedAnimation + 0x1a + nodeID * 2);
        if (evaluateJoint == NULL) {
            return FALSE;
        }
        evaluateJoint(pResult, lastMappedAnimation, nodeMapping & JOINT_MAPPING_INDEX);
        return TRUE;
    }

    func_02008e68(0, pResult, 0x58);
    *(u32 *)pResult = 0xffffffff;

    do {
        if (nodeID < *(u8 *)(pAnmObj + 0x19)) {
            u16 nodeMapping = *(u16 *)(pAnmObj + 0x1a + nodeID * 2);
            if ((nodeMapping & JOINT_MAPPING_FLAGS) == 0x100 && *(s32 *)(pAnmObj + 4) > 0) {
                void (*evaluateJoint)(u8 *, u8 *, u32) = *(void (**)(u8 *, u8 *, u32))(pAnmObj + 0xc);
                if (evaluateJoint != NULL) {
                    s32 blendWeight;
                    evaluateJoint(sampleResult, pAnmObj, nodeMapping & JOINT_MAPPING_INDEX);
                    if (animationIndex == 0) {
                        func_02008e38(sampleResult + 0x28, firstRotationRow0, 0xc);
                        func_02008e38(sampleResult + 0x40, firstRotationRow2, 0xc);
                    }
                    if (totalWeight != 0x1000) {
                        blendWeight = func_02001fb0(*(s32 *)(pAnmObj + 4), totalWeight);
                    } else {
                        blendWeight = *(s32 *)(pAnmObj + 4);
                    }
                    func_0211d94c((s32 *)(pResult + 4), (s32 *)(sampleResult + 4), blendWeight, *(u32 *)sampleResult & JOINT_SCALE_ONE);
                    func_0211d94c((s32 *)(pResult + 0x10), (s32 *)(sampleResult + 0x10), blendWeight, *(u32 *)sampleResult & JOINT_SCALE_EX0_ONE);
                    func_0211d94c((s32 *)(pResult + 0x1c), (s32 *)(sampleResult + 0x1c), blendWeight, *(u32 *)sampleResult & JOINT_SCALE_EX1_ONE);
                    if (!(*(u32 *)sampleResult & JOINT_TRANSLATION_ZERO)) {
                        *(s32 *)(pResult + 0x4c) += (s32)(((s64)blendWeight * *(s32 *)(sampleResult + 0x4c)) >> 12);
                        *(s32 *)(pResult + 0x50) += (s32)(((s64)blendWeight * *(s32 *)(sampleResult + 0x50)) >> 12);
                        *(s32 *)(pResult + 0x54) += (s32)(((s64)blendWeight * *(s32 *)(sampleResult + 0x54)) >> 12);
                    }
                    if (!(*(u32 *)sampleResult & JOINT_ROTATION_IDENTITY)) {
                        *(s32 *)(pResult + 0x28) += (blendWeight * *(s32 *)(sampleResult + 0x28)) >> 12;
                        *(s32 *)(pResult + 0x2c) += (blendWeight * *(s32 *)(sampleResult + 0x2c)) >> 12;
                        *(s32 *)(pResult + 0x30) += (blendWeight * *(s32 *)(sampleResult + 0x30)) >> 12;
                        *(s32 *)(pResult + 0x34) += (blendWeight * *(s32 *)(sampleResult + 0x34)) >> 12;
                        *(s32 *)(pResult + 0x38) += (blendWeight * *(s32 *)(sampleResult + 0x38)) >> 12;
                        *(s32 *)(pResult + 0x3c) += (blendWeight * *(s32 *)(sampleResult + 0x3c)) >> 12;
                    } else {
                        *(s32 *)(pResult + 0x28) += blendWeight;
                        *(s32 *)(pResult + 0x38) += blendWeight;
                    }
                    *(u32 *)pResult &= *(u32 *)sampleResult;
                }
            }
        }
        pAnmObj = *(u8 **)(pAnmObj + 0x10);
        animationIndex++;
    } while (pAnmObj != NULL);

    func_02002194(pResult + 0x28, pResult + 0x34, pResult + 0x40);
    if (*(s32 *)(pResult + 0x28) == 0 && *(s32 *)(pResult + 0x2c) == 0 && *(s32 *)(pResult + 0x30) == 0) {
        func_02008e38(firstRotationRow0, pResult + 0x28, 0xc);
    } else {
        func_02002274(pResult + 0x28, pResult + 0x28);
    }
    if (*(s32 *)(pResult + 0x40) == 0 && *(s32 *)(pResult + 0x44) == 0 && *(s32 *)(pResult + 0x48) == 0) {
        func_02008e38(firstRotationRow2, pResult + 0x40, 0xc);
    } else {
        func_02002274(pResult + 0x40, pResult + 0x40);
    }
    func_02002194(pResult + 0x40, pResult + 0x28, pResult + 0x34);
    return TRUE;
}

