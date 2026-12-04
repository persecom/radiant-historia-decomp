/* 16 functions from 0x021221E4 to 0x021231B0 (main), found by ds-decomp. */
#include "common.h"
static inline void cross_021221e4(const s32 *a, const s32 *b, s32 *out) {
 s32 x=(a[1]*b[2]-a[2]*b[1])>>12;
 s32 y=(a[2]*b[0]-a[0]*b[2])>>12;
 s32 z=(a[0]*b[1]-a[1]*b[0])>>12;
 out[0]=x; out[1]=y; out[2]=z;
}
extern const u8 data_02144f4c[], data_02144f4d[], data_02144f4e[], data_02144f4f[];
typedef struct { s16 x, y; } Pair_02122b9c;

extern void *data_02155ee8;
extern void *data_02155ed8;
extern u16 *func_02120c74(u8 *);
extern void *func_02121090(void *, u16, u16);
extern u8 func_02121040(void *, u8);
extern void func_02122fa0(void *, u8, u8 *);
extern u8 func_02121068();
void func_02008df0(u8, void *, u32);
s32 func_02120e30(void *, void *);
#pragma opt_propagation off
s32 func_0212251c(s32 *, const s16 *, const s16 *, u32);
void func_02002274(s32 *, s32 *);
#pragma opt_propagation off
void func_021221e4(s32 *rotation, s32 frameTime, AnimationRotationTrack *track, u8 *animation)
{
  /* Sample compressed rotation keys, interpolate normalized rows, and reconstruct the third row if needed. */
  s32 rotationA[9];
  s32 rotationB[9];
  u32 packedKeysOffset;
  u32 pivotKeysOffset;
  u32 nextFrame;
  s32 fraction;
  s32 frameStep;
  u16 *keyIndices;
  u32 frame;
  u32 flags;
  s32 needsCrossProduct = 0;
  keyIndices = (u16 *) (animation + track->keyIndicesOffset);
  frame = frameTime >> 12;
  pivotKeysOffset = *((u32 *) (animation + 12));
  packedKeysOffset = *((u32 *) (animation + 16));
  flags = track->flags;
  if (frame == ((*((u16 *) (animation + 4))) - 1))
  {
    if (flags & ANIMATION_TRACK_STEP_MASK)
    {
      if (flags & ANIMATION_TRACK_STEP_2)
      {
        frame = (frame & 1) + (frame >> 1);
      }
      else
      {
        frame = (frame & 3) + (frame >> 2);
      }
    }
    if ((*((u32 *) (animation + 8))) & 2)
    {
      nextFrame = 0;
      goto sampleAdjacentFrames;
    }
    if (func_0212251c(rotation, (s16 *) (animation + pivotKeysOffset), (s16 *) (animation + packedKeysOffset), keyIndices[frame]))
    {
      s32 x, y, z;
      s32 ax, ay, az, bx, by, bz;
      ax = rotation[0]; bx = rotation[3]; bz = rotation[5];
      ay = rotation[1]; az = rotation[2]; by = rotation[4];
      x = ((ay * bz) - (az * by)) >> 12;
      y = ((az * bx) - (ax * bz)) >> 12;
      z = ((ax * by) - (ay * bx)) >> 12;
      rotation[6] = x; rotation[7] = y; rotation[8] = z;
    }
    else
    {
      func_02002274(rotation + 6, rotation + 6);
    }
    return;
  }
  if (flags & ANIMATION_TRACK_STEP_MASK)
  {
    u32 lastStepFrame = (flags & ANIMATION_TRACK_LAST_FRAME_MASK) >> 16;
    if (flags & ANIMATION_TRACK_STEP_2)
    {
      if (frame >= lastStepFrame)
      {
        frame = lastStepFrame >> 1;
        nextFrame = frame + 1;
        goto sampleAdjacentFrames;
      }
      frame >>= 1;
      nextFrame = frame + 1;
      fraction = frameTime & 0x1fff;
      frameStep = 2;
    }
    else
    {
      if (frame >= lastStepFrame)
      {
        frame = (frame & 3) + (frame >> 2);
        nextFrame = frame + 1;
        goto sampleAdjacentFrames;
      }
      frame >>= 2;
      nextFrame = frame + 1;
      fraction = frameTime & 0x3fff;
      frameStep = 4;
    }
  }
  else
  {
    nextFrame = frame + 1;
    sampleAdjacentFrames:
    fraction = frameTime & 0xfff;

    frameStep = 1;
  }
  needsCrossProduct |= func_0212251c(rotationA, (s16 *) (animation + pivotKeysOffset), (s16 *) (animation + packedKeysOffset), keyIndices[frame]);
  needsCrossProduct |= func_0212251c(rotationB, (s16 *) (animation + pivotKeysOffset), (s16 *) (animation + packedKeysOffset), keyIndices[nextFrame]);
  rotation[0] = (rotationA[0] * frameStep) + ((fraction * (rotationB[0] - rotationA[0])) >> 12);
  rotation[1] = (rotationA[1] * frameStep) + ((fraction * (rotationB[1] - rotationA[1])) >> 12);
  rotation[2] = (rotationA[2] * frameStep) + ((fraction * (rotationB[2] - rotationA[2])) >> 12);
  rotation[3] = (rotationA[3] * frameStep) + ((fraction * (rotationB[3] - rotationA[3])) >> 12);
  rotation[4] = (rotationA[4] * frameStep) + ((fraction * (rotationB[4] - rotationA[4])) >> 12);
  rotation[5] = (rotationA[5] * frameStep) + ((fraction * (rotationB[5] - rotationA[5])) >> 12);
  func_02002274(rotation, rotation);
  func_02002274(rotation + 3, rotation + 3);
  if (!needsCrossProduct)
  {
    rotation[6] = (rotationA[6] * frameStep) + ((fraction * (rotationB[6] - rotationA[6])) >> 12);
    rotation[7] = (rotationA[7] * frameStep) + ((fraction * (rotationB[7] - rotationA[7])) >> 12);
    rotation[8] = (rotationA[8] * frameStep) + ((fraction * (rotationB[8] - rotationA[8])) >> 12);
    func_02002274(rotation + 6, rotation + 6);
  }
  else
  {
    s32 x, y, z;
    s32 ax, ay, az, bx, by, bz;
    ax = rotation[0]; bx = rotation[3]; bz = rotation[5];
    ay = rotation[1]; az = rotation[2]; by = rotation[4];
    x = ((ay * bz) - (az * by)) >> 12;
    y = ((az * bx) - (ax * bz)) >> 12;
    z = ((ax * by) - (ay * bx)) >> 12;
    rotation[6] = x; rotation[7] = y; rotation[8] = z;
  }
}
#pragma opt_propagation on
s32 func_0212251c(s32 *rotation, const s16 *pivotKeys, const s16 *packedKeys, u32 key) {
    /* Decode a pivot matrix or two packed rows; return whether a cross product is needed. */
    if (key & ANIMATION_ROTATION_PIVOT_KEY) {
        const s16 *entry = pivotKeys + (key & ANIMATION_ROTATION_KEY_INDEX_MASK) * 3;
        s32 pivotFlags = entry[0];
        s32 pivotElement = pivotFlags & ANIMATION_ROTATION_PIVOT_ELEMENT_MASK;
        s32 firstComponent, secondComponent;
        rotation[0] = rotation[1] = rotation[2] = rotation[3] = rotation[4] = rotation[5] = rotation[6] = rotation[7] = rotation[8] = 0;
        firstComponent = entry[1];
        secondComponent = entry[2];
        rotation[pivotElement] = (pivotFlags & ANIMATION_ROTATION_PIVOT_NEGATIVE) ? -4096 : 4096;
        rotation[data_02144f4c[pivotElement * 4]] = firstComponent;
        rotation[data_02144f4d[pivotElement * 4]] = secondComponent;
        rotation[data_02144f4e[pivotElement * 4]] = (entry[0] & ANIMATION_ROTATION_NEGATE_SECOND) ? -secondComponent : secondComponent;
        rotation[data_02144f4f[pivotElement * 4]] = (entry[0] & ANIMATION_ROTATION_NEGATE_FIRST) ? -firstComponent : firstComponent;
        return 0;
    } else {
        const s16 *entry = packedKeys + (key & ANIMATION_ROTATION_KEY_INDEX_MASK) * 5;
        s16 packedLowBits;
        packedLowBits = entry[4] & 7;
        rotation[4] = entry[4] >> 3;
        packedLowBits = (packedLowBits << 3) | (entry[0] & 7);
        rotation[0] = entry[0] >> 3;
        packedLowBits = (packedLowBits << 3) | (entry[1] & 7);
        rotation[1] = entry[1] >> 3;
        packedLowBits = (packedLowBits << 3) | (entry[2] & 7);
        rotation[2] = entry[2] >> 3;
        packedLowBits = (packedLowBits << 3) | (entry[3] & 7);
        rotation[3] = entry[3] >> 3;
        rotation[5] = (packedLowBits << 19) >> 19;
        return 1;
    }
}
#pragma opt_propagation on
u16 func_02122684(u8 *animation, u32 trackFlags, u32 frame) {
    /* Sample an RGB555 color track, interpolating between half- or quarter-rate keys. */
    u16 *colors;
    u32 lastSampleFrame,firstIndex,secondIndex,firstColor,secondColor;
    if(trackFlags&MATERIAL_COLOR_CONSTANT) return (u16)trackFlags;
    colors=(u16 *)(animation+(u16)trackFlags);
    if(!(trackFlags&MATERIAL_COLOR_RATE_MASK)) return colors[frame];
    lastSampleFrame=(trackFlags&MATERIAL_COLOR_LAST_FRAME_MASK)>>16;
    if(trackFlags&MATERIAL_COLOR_HALF_RATE) {
        if(frame&1) {
            if(frame>lastSampleFrame) return (colors+(lastSampleFrame>>1))[1];
            firstIndex=frame>>1;
            goto averageAdjacentColors;
        }
        return colors[frame>>1];
    }
    if(frame&3) {
        if(frame>lastSampleFrame) return (colors+(lastSampleFrame>>2))[frame&3];
        if(frame&1) {
            if(frame&2) {
                secondIndex=frame>>2;
                firstIndex=secondIndex+1;
            }
            else {
                firstIndex=frame>>2;
                secondIndex=firstIndex+1;
            }
            firstColor=colors[firstIndex];
            secondColor=colors[secondIndex];
            {
                u32 redBlue=firstColor&RGB555_RED_BLUE_MASK;
                u32 green=firstColor&RGB555_GREEN_MASK;
                green*=3;
                green+=secondColor&RGB555_GREEN_MASK;
                redBlue*=3;
                redBlue+=secondColor&RGB555_RED_BLUE_MASK;
                return (u16)(((redBlue>>2)&RGB555_RED_BLUE_MASK)|((green>>2)&RGB555_GREEN_MASK));
            }
        }
        firstIndex=frame>>2;
        goto averageAdjacentColors;
    }
    return colors[frame>>2];
    averageAdjacentColors:
    firstColor=colors[firstIndex];
    secondColor=(colors+firstIndex)[1];
    return (u16)(((((firstColor&RGB555_RED_BLUE_MASK)+(secondColor&RGB555_RED_BLUE_MASK))>>1)&RGB555_RED_BLUE_MASK)|((((firstColor&RGB555_GREEN_MASK)+(secondColor&RGB555_GREEN_MASK))>>1)&RGB555_GREEN_MASK));
}

u16 func_021227e4(u8 *animation, u32 trackFlags, u32 frame)
{
    /* Sample a material alpha track, interpolating half-rate and quarter-rate keys. */
    u8 *samples;
    u32 lastFrame;
    u8 *weightedSample;
    if (trackFlags & MATERIAL_COLOR_CONSTANT)
    {
        return (u16) trackFlags;
    }
    samples = animation + ((u16) trackFlags);
    if (!(trackFlags & MATERIAL_COLOR_RATE_MASK))
    {
        return samples[frame];
    }
    lastFrame = (trackFlags & MATERIAL_COLOR_LAST_FRAME_MASK) >> 16;
    if (trackFlags & MATERIAL_COLOR_HALF_RATE)
    {
        if (frame & 1)
        {
            if (frame > lastFrame)
            {
                return (samples + (lastFrame >> 1))[1];
            }
            return (u16) ((samples[frame >> 1] + (samples + (frame >> 1))[1]) >> 1);
        }
        return samples[frame >> 1];
    }
    if (frame & 3)
    {
        if (frame > lastFrame)
        {
            return (samples + (lastFrame >> 2))[frame & 3];
        }
        if (frame & 1)
        {
            u32 weightedIndex;
            if (frame & 2)
            {
                frame = frame >> 2;
                weightedIndex = frame + 1;
            }
            else
            {
                weightedIndex = frame >> 2;
                frame = weightedIndex + 1;
            }
            weightedSample = &samples[weightedIndex];
            return (u16) (((3 * (*weightedSample)) + samples[frame]) >> 2);
        }
        return (u16) ((samples[frame >> 2] + (samples + (frame >> 2))[1]) >> 1);
    }
    return samples[frame >> 2];
}
#pragma opt_propagation on
/* Bind material-color animation tracks to model materials by resource name. */
void func_021228d0(u8 *animationObject, u8 *animationResource, u8 *model) {
    u32 trackIndex;
    u8 *materials;

    if (model != NULL && *(u32 *)(model + MODEL_MATERIAL_OFFSET) != 0) {
        materials = model + *(u32 *)(model + MODEL_MATERIAL_OFFSET);
    } else {
        materials = NULL;
    }

    *(void **)(animationObject + MATERIAL_ANIM_EVALUATOR) = data_02155ee8;
    animationObject[MATERIAL_ANIM_MATERIAL_COUNT] = model[MODEL_MATERIAL_COUNT];
    func_02008df0(0, animationObject + MATERIAL_ANIM_MAP, (u32)animationObject[MATERIAL_ANIM_MATERIAL_COUNT] * 2);

    for (trackIndex = 0; trackIndex < animationResource[9]; trackIndex++) {
        void *materialName;
        s32 materialIndex;
        if ((animationResource + 8) != NULL && trackIndex < *(u8 *)(animationResource + 9)) {
            u8 *entries = (animationResource + 8) + *(u16 *)((animationResource + 8) + 6);
            materialName = entries + *(u16 *)(entries + 2) + trackIndex * 0x10;
        } else {
            materialName = NULL;
        }
        if (materials == NULL) {
            materialIndex = -1;
        } else {
            materialIndex = func_02120e30(materials + MODEL_MATERIAL_DICT, materialName);
        }
        if (materialIndex >= 0) {
            *(u16 *)(animationObject + MATERIAL_ANIM_MAP + materialIndex * 2) = (u16)(trackIndex | MATERIAL_ANIM_MAP_VALID);
        }
    }
}

extern u16 func_02122684(u8 *, u32, u32);
void func_0212299c(u8 *result, u8 *animationObject, u32 materialIndex) {
    /* Sample diffuse, ambient, specular, emission and alpha tracks into material commands. */
    u8 *resource = *(u8 **)(animationObject + MATERIAL_ANM_RESOURCE);
    s32 frame = *(s32 *)(animationObject + MATERIAL_ANM_FRAME);
    s32 maxFrame = *(u16 *)(resource + MATERIAL_RES_FRAME_COUNT) << 12;
    u32 integerFrame;
    u8 *dictionary;
    u8 *tracks;
    u32 diffuse;
    u32 ambient;
    u32 emission;
    u32 specular;
    u32 alpha;

    if (frame >= maxFrame) {
        frame = maxFrame - 1;
    } else if (frame < 0) {
        frame = 0;
    }
    integerFrame = frame >> 12;

    dictionary = resource + MATERIAL_RES_DICTIONARY;
    if (dictionary != NULL && (u32)(u16)materialIndex < (u32)resource[MATERIAL_RES_ENTRY_COUNT]) {
        u8 *entries = dictionary + *(u16 *)(resource + MATERIAL_RES_ENTRY_OFFSET);
        tracks = (entries + 4) + *(u16 *)entries * (u16)materialIndex;
    } else {
        tracks = NULL;
    }

    diffuse = func_02122684(resource, *(u32 *)(tracks + MATERIAL_TRACK_DIFFUSE), integerFrame);
    ambient = func_02122684(resource, *(u32 *)(tracks + MATERIAL_TRACK_AMBIENT), integerFrame);
    *(u32 *)(result + MATERIAL_RESULT_DIFFUSE_AMBIENT) = diffuse | (ambient << 16) | (((*(u32 *)(result + MATERIAL_RESULT_DIFFUSE_AMBIENT) & MATERIAL_COLOR_COMMAND_FLAG) != 0) << 15);

    emission = func_02122684(resource, *(u32 *)(tracks + MATERIAL_TRACK_EMISSION), integerFrame);
    specular = func_02122684(resource, *(u32 *)(tracks + MATERIAL_TRACK_SPECULAR), integerFrame);
    *(u32 *)(result + MATERIAL_RESULT_SPECULAR_EMISSION) = specular | (emission << 16) | (((*(u32 *)(result + MATERIAL_RESULT_SPECULAR_EMISSION) & MATERIAL_COLOR_COMMAND_FLAG) != 0) << 15);

    alpha = func_021227e4(resource, *(u32 *)(tracks + MATERIAL_TRACK_ALPHA), integerFrame);
    *(u32 *)(result + MATERIAL_RESULT_POLYGON_ATTR) = (*(u32 *)(result + MATERIAL_RESULT_POLYGON_ATTR) & ~MATERIAL_POLYGON_ALPHA_MASK) | (alpha << 16);
}

#pragma optimization_level 3
