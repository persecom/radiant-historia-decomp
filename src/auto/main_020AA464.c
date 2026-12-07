/* 31 functions from 0x020AA464 to 0x020AB250 (main), found by ds-decomp. */
#include "common.h"
#include "shop_ui.h"
#include "quad_renderer.h"
#include "world_fog.h"
extern s32 (*const data_02143898[])(u8 *);
extern s32 (*const data_021438b0[])(u8 *);
extern s32 (*const data_0214388c[])(u8 *);
extern s32 (*const data_02143880[])(u8 *);
extern void *func_020abf3c(void);

typedef struct {
    u16 unk[10];
} Unk20;

typedef struct {
    u8 unk0[8];
    u32 count;
    u8 unk1;
    u8 flag;
} UnkAae98;
extern const Unk20 data_0214386c;
extern void func_020a3bbc(s32);
extern void func_021098ac(void *);
extern u8 *func_020ade60(s32);
extern s32 func_020aab60(void *, s32, s32, s32, s32, s32);

extern void linked_list_remove(void *, void *);
extern void func_020aa3e0(void *);
extern void *func_0210c594(u32, void *);
extern void func_021167ac(void *, s32);
extern void **data_021601d8;
extern void *data_021601dc;
extern void *data_02155c3c;
extern void *func_020a5f14(u8 *, u16);
extern s32 _s32_div_f(s32, s32);

extern void func_0210c5dc(void *);
extern u8 data_021500a8[32];
extern void *func_021092d8(void *);
extern s32 func_020f685c(void *, s32);
extern u8 *func_020aa3b0(void);
extern s32 func_02109444(void *);
extern u8 *func_020aa380(void);
extern void func_021167f0(void *, void *);
extern void func_021093b0(void *);
extern u16 data_021626a6;
extern u16 data_021626a8;
extern void func_0210d27c(s32);
extern void func_020ade8c(s32);
extern void func_020ade30();
extern s32 *func_020b442c(void);
extern void func_020aed5c(s32);
/* Destroy all world fog groups and their entries, then release the group list. */
void func_020aa464(void) {
    void **fogGroups = data_021601d8;
    void *group;
    if (fogGroups == NULL) {
        return;
    }
    group = *fogGroups;
    while (group != NULL) {
        void *nextGroup = *(void **)((u8 *)group + 4);
        linked_list_remove(fogGroups, group);
        func_020aa3e0(group);
        group = nextGroup;
    }
    if (data_021601d8 != NULL) {
        func_0210c5dc(data_021601d8);
    }
    data_021601d8 = NULL;
}

void *func_020aa4d0(s32 groupId) {
    /* Find the world fog group with the requested CSV identifier. */
    u8 *group = (u8 *)*data_021601d8;
    while (group != NULL) {
        if (*(s16 *)(group + WORLD_FOG_GROUP_ID) == groupId) {
            return group;
        }
        group = *(u8 **)(group + WORLD_FOG_GROUP_NEXT);
    }
    return NULL;
}

/* Load world fog groups and their pairs of parameters from _WorldFog.csv. */
s32 func_020aa50c(void) {
    void *fogGroups = data_021601d8;
    void *csv;
    if (fogGroups == NULL) {
        return 1;
    }
    csv = func_021092d8(data_021500a8);
    if (csv != NULL) {
        do {
            s16 groupId = func_020f685c(csv, 0);
            s16 entryCount = func_020f685c(csv, 0);
            if (groupId != 0 && entryCount != 0) {
                u8 *group = func_020aa3b0();
                s16 entryIndex;
                *(s16 *)(group + 0x14) = groupId;
                for (entryIndex = 0; entryIndex < entryCount; entryIndex++) {
                    s32 firstParameter;
                    s32 secondParameter;
                    u8 *entry;
                    func_02109444(csv);
                    firstParameter = func_020f685c(csv, 0);
                    secondParameter = func_020f685c(csv, 1);
                    entry = func_020aa380();
                    *(s16 *)(entry + 8) = firstParameter;
                    *(s16 *)(entry + 0xa) = secondParameter;
                    func_021167f0(group + 8, entry);
                }
                func_021167f0(fogGroups, group);
            }
        } while (func_02109444(csv) != 0);
    }
    if (csv != NULL) {
        func_021093b0(csv);
    }
    return 0;
}

/* Lazily allocate the shared world-reference list with links at node offset four. */
void *func_020aa61c(void) {
    void **listPointer = &data_021601dc;
    if (*listPointer != NULL) {
        return *listPointer;
    }
    *listPointer = func_0210c594(0xC, data_02155c3c);
    func_021167ac(*listPointer, 4);
    return *listPointer;
}

extern void func_020aa710(void *);
void func_020aa65c(void) {
    /* Remove and free every registered reference node, then release the list. */
    void *referenceNode;
    if (data_021601dc == NULL) {
        return;
    }
    while ((referenceNode = *(void **)data_021601dc) != NULL) {
        linked_list_remove(data_021601dc, referenceNode);
        func_020aa710(referenceNode);
    }
    if (data_021601dc == NULL) {
        return;
    }
    func_0210c5dc(data_021601dc);
    data_021601dc = NULL;
}

/* Allocate and append a reference wrapper to the shared registration list. */
void *func_020aa6bc(void *object) {
    void **referenceNode;
    if (data_021601dc == NULL) {
        func_020aa61c();
    }
    referenceNode = func_0210c594(sizeof(WorldReferenceNode), data_02155c3c);
    *referenceNode = object;
    func_021167f0(data_021601dc, referenceNode);
    return referenceNode;
}

void func_020aa710(void *arg0) {
    if (arg0 != NULL) {
        func_0210c5dc(arg0);
    }
}

void *func_020aa724(void) {
    void *p = data_021601dc;
    if (p == NULL) {
        return NULL;
    }
    return *(void **)p;
}

void *func_020aa740(void) {
    /* Allocate a world-map marker list with node links at offset 0x14. */
    void *markerList = func_0210c594(0xc, data_02155c3c);
    func_021167ac(markerList, 0x14);
    return markerList;
}

extern void linked_list_remove(void *, void *);
extern void func_020aa3e0(void *);
extern void *func_0210c594(u32, void *);
extern void func_021167ac(void *, s32);
extern void **data_021601d8;
extern void *data_021601dc;
extern void *data_02155c3c;
void func_020aa76c(void **list) {
    /* Unlink and free every owned node, then free the list header. */
    void *node;
    if (list == NULL) {
        return;
    }
    while ((node = *list) != NULL) {
        linked_list_remove(list, node);
        if (node != NULL) {
            func_0210c5dc(node);
        }
    }
    if (list != NULL) {
        func_0210c5dc(list);
    }
}

/* Allocate a zeroed world-map marker, assign its selection ID, and append it to the list. */
void *func_020aa7c0(void *markerList, u16 selectionId) {
    u16 *marker = (u16 *)func_0210c594(WORLD_MAP_MARKER_RECORD_BYTES, data_02155c3c);
    *marker = selectionId;
    func_021167f0(markerList, marker);
    return marker;
}

extern u8 *data_021600e4;
extern s32 func_020bdd40(void);
extern u16 *func_02103c6c(void *, s32);
extern void func_020aa894(void *);
void *func_020aa7fc(void **arg0) {
    if (arg0 == NULL) {
        return NULL;
    }
    if (*arg0 == NULL) {
        return NULL;
    }
    return *arg0;
}

/* Find a world-map marker by its selection ID in a nullable marker list. */
u8 *func_020aa818(u8 **markerList, u16 selectionId) {
    u8 *marker;
    if (markerList == NULL) {
        return NULL;
    }
    marker = *markerList;
    while (marker != NULL) {
        if (*(u16 *)marker == selectionId) {
            return marker;
        }
        marker = *(u8 **)(marker + UI_MAP_MARKER_NEXT);
    }
    return NULL;
}

/* Create the world map marker list from the active script sheet's selected entry. */
void func_020aa850(void) {
    u32 selectionStorage;
    u8 *map = data_021600e4;
    u16 *selection = func_02103c6c(&selectionStorage, func_020bdd40());
    if (selection != NULL) {
        void *markers = func_020aa740();
        *(void **)(map + UI_GRID_OWNED_LIST) = markers;
        func_020aa894(func_020aa7c0(markers, *selection));
    }
}

/* Initialize active map markers' grid coordinates from their world-map point records. */
void func_020aa894(void *unused) {
    u8 *map = data_021600e4;
    u8 *marker = func_020aa7fc(*(void **)(map + UI_GRID_OWNED_LIST));
    while (marker != NULL) {
        u8 *point = func_020a5f14(map + UI_GRID_PATH_LIST, *(u16 *)marker);
        if (point != NULL) {
            *(s32 *)(marker + UI_MAP_MARKER_GRID_X) = *(s16 *)(point + WORLD_POINT_X);
            *(s32 *)(marker + UI_MAP_MARKER_GRID_Y) = *(s16 *)(point + WORLD_POINT_Y);
        }
        marker = *(u8 **)(marker + UI_MAP_MARKER_NEXT);
    }
}

#pragma push
#pragma optimization_level 4
void func_020aa8e8(void)
{
  u8 *map = data_021600e4;
  int gridYOffset;
  s32 *gridXAddress;
  u8 *marker = func_020aa7fc(*((void **) (map + UI_GRID_OWNED_LIST)));
  int screenXOffset;
  /* Project active marker grid coordinates into the scrolled, scaled map view. */
  gridYOffset = UI_MAP_MARKER_GRID_Y;
  while (marker != NULL)
  {
    s32 screenX = *(gridXAddress = (s32 *) (marker + UI_MAP_MARKER_GRID_X));
    unsigned int screenY = *((s32 *) (marker + gridYOffset));
    s32 scale = *((s32 *) (map + UI_GRID_INTEGER_ZOOM));
    screenX = screenX * scale;
    screenY = screenY * scale;
    screenX = screenX - UI_MAP_MARKER_X_BIAS;
    screenY = screenY + UI_MAP_MARKER_Y_BIAS;
    screenXOffset = UI_MAP_MARKER_SCREEN_X;
    *((u16 *) (marker + screenXOffset)) = (*((s32 *) (map + UI_GRID_ORIGIN_X))) + screenX;
    *((u16 *) (marker + UI_MAP_MARKER_SCREEN_Y)) = (*((s32 *) (map + UI_GRID_ORIGIN_Y))) + screenY;
    marker = *((u8 **) (marker + UI_MAP_MARKER_NEXT));
  }
}
#pragma pop
/* Draw a textured marker at each node in the active shop list. */
void func_020aa94c(void) {
    u8 *shop = data_021600e4;
    Unk20 marker = data_0214386c;
    u8 *node;

    *(volatile u32 *)QUAD_GX_POLYGON_ATTR = 0x001F00C0;
    func_020a3bbc(0xa);
    node = func_020aa7fc(*(void **)(shop + 0x13f4));
    while (node != NULL) {
        marker.unk[QUAD_DESC_TEXTURE_X] = 0;
        marker.unk[QUAD_DESC_TEXTURE_Y] = 0;
        marker.unk[QUAD_DESC_TEXTURE_WIDTH] = 0x13;
        marker.unk[QUAD_DESC_TEXTURE_HEIGHT] = 0x15;
        marker.unk[QUAD_DESC_POSITION_X] = *(s16 *)(node + 0x10) - 9;
        marker.unk[QUAD_DESC_POSITION_Y] = *(s16 *)(node + 0x12) - 26;
        marker.unk[QUAD_DESC_DISPLAY_WIDTH] = 0x13;
        marker.unk[QUAD_DESC_DISPLAY_HEIGHT] = 0x15;
        marker.unk[QUAD_DESC_POSITION_Z] = 10;
        func_021098ac(&marker);
        node = *(u8 **)(node + 0x18);
    }
}

/* Linearly interpolate between endpoints, clamping elapsed time to the duration. */
s32 func_020aaa20(s32 startValue, s32 endValue, s32 duration, s32 elapsed) {
    s32 result;
    if (duration == 0) {
        return endValue;
    }
    if (elapsed <= 0) {
        return startValue;
    }
    if (elapsed >= duration) {
        return endValue;
    } else {
        s32 delta = endValue - startValue;
        result = _s32_div_f(delta * elapsed, duration);
        result += startValue;
        return result;
    }
}

/* Interpolate a byte value and snap to the target when the duration or endpoint is reached. */
s32 func_020aaa60(u8 *value, s32 start, s32 target, s32 duration, s32 elapsed) {
    s32 done = 0;
    *value = func_020aaa20(start * 100, target * 100, duration, elapsed) / 100;
    if (elapsed == duration) {
        done = 1;
    }
    if (target - start > 0) {
        if (*value >= target) {
            done = 1;
        }
    } else {
        if (*value <= target) {
            done = 1;
        }
    }
    if (done != 0) {
        *value = target;
        return 1;
    }
    return 0;
}

/* Interpolate toward the target, clamp on completion, and report whether it was reached. */
s32 func_020aaaec(s32 *valueOut, s32 startValue, s32 targetValue, s32 duration, s32 elapsed) {
    s32 done = 0;
    *valueOut = func_020aaa20(startValue, targetValue, duration, elapsed);
    if (elapsed == duration) {
        done = 1;
    }
    if (targetValue - startValue > 0) {
        if (*valueOut >= targetValue) {
            done = 1;
        }
    } else {
        if (*valueOut <= targetValue) {
            done = 1;
        }
    }
    if (done != 0) {
        *valueOut = targetValue;
        return 1;
    }
    return 0;
}

extern f32 func_0201f884(s32);
extern f32 func_020201f4(f32,f32), func_02020888(f32,f32), func_02020604(f32,f32), func_020203d4(f32,f32);
extern f64 func_0201f800(f32);
extern f64 func_0201dea0(f64), func_0201e518(f64);
extern f32 func_0201f114(f64);
extern s32 func_0201ff0c(f32);
/* Interpolate an integer with sine easing, clamp at the endpoint, and report completion. */
s32 func_020aab60(void *valueOut,s32 startValue,s32 endValue,s32 duration,s32 elapsed,s32 easeOut){
s32 distance=endValue-startValue;
f32 easedFraction;
if(distance<0)distance=-distance;
if(elapsed<duration){
f32 fraction=func_0201f884(elapsed);
fraction=func_02020888(fraction,func_0201f884(duration));
if(easeOut)easedFraction=func_0201f114(func_0201e518(func_0201f800(func_020201f4(1.57079637f,fraction))));
else easedFraction=func_02020604(1.0f,func_0201f114(func_0201dea0(func_0201f800(func_020201f4(1.57079637f,fraction)))));
if(startValue<endValue){
f32 startFloat=func_0201f884(startValue);
*(s32 *)valueOut=func_0201ff0c(func_020203d4(startFloat,func_020201f4(func_0201f884(distance),easedFraction)));
if(*(s32 *)valueOut>=endValue){*(s32 *)valueOut=endValue;return 1;}
}else{
f32 startFloat=func_0201f884(startValue);
*(s32 *)valueOut=func_0201ff0c(func_02020604(startFloat,func_020201f4(func_0201f884(distance),easedFraction)));
if(*(s32 *)valueOut<=endValue){*(s32 *)valueOut=endValue;return 1;}
}
}else {*(s32 *)valueOut=endValue;return 1;}
return 0;
}

/* Advance shop animation record 0 through its entrance, pause, and exit. */
void func_020aac90(void) {
    s32 zero = 0;
    u8 *animation = func_020ade60(zero);
    if (animation[SHOP_PANEL_CYCLE_STATE] == SHOP_PANEL_ENTER) {
        if (func_020aab60(animation, SHOP_PANEL_START_X, zero, SHOP_PANEL_SLIDE_FRAMES, *(s32 *)(animation + SHOP_PANEL_CYCLE_TIMER), 1)) {
            *(s32 *)(animation + SHOP_PANEL_CYCLE_TIMER) = SHOP_PANEL_HOLD_FRAMES;
            animation[SHOP_PANEL_CYCLE_STATE] = SHOP_PANEL_HOLD;
        } else {
            *(s32 *)(animation + SHOP_PANEL_CYCLE_TIMER) += 1;
        }
    } else if (animation[SHOP_PANEL_CYCLE_STATE] == SHOP_PANEL_HOLD) {
        if (*(s32 *)(animation + SHOP_PANEL_CYCLE_TIMER) > 0)
            *(s32 *)(animation + SHOP_PANEL_CYCLE_TIMER) -= 1;
        else {
            *(s32 *)(animation + SHOP_PANEL_CYCLE_TIMER) = zero;
            animation[SHOP_PANEL_CYCLE_STATE] = SHOP_PANEL_EXIT;
        }
    } else if (animation[SHOP_PANEL_CYCLE_STATE] == SHOP_PANEL_EXIT) {
        if (func_020aab60(animation, zero, zero - SHOP_PANEL_EXIT_DISTANCE, SHOP_PANEL_SLIDE_FRAMES, *(s32 *)(animation + SHOP_PANEL_CYCLE_TIMER), zero)) {
            animation[SHOP_PANEL_CYCLE_STATE] = zero;
            *(s32 *)(animation + SHOP_PANEL_CYCLE_TIMER) = zero;
        } else {
            *(s32 *)(animation + SHOP_PANEL_CYCLE_TIMER) += 1;
        }
    }
}

extern void func_020ade8c(s32);
void func_020aad6c(void) {
    func_020ade8c(1);
}

extern s32 func_020aaa20(s32, s32, s32, s32);
extern u8 *func_020ade60(s32);
extern s32 func_020aae98(void);
/* Slide the lower shop panel into place over four frames and report completion. */
s32 func_020aad7c(void) {
    u8 *animation = func_020ade60(SHOP_LOWER_PANEL_ANIMATION);
    if (func_020aaaec((s32 *)(animation + SHOP_PANEL_ANIMATION_Y), SHOP_PANEL_ENTRANCE_START_Y, 0, SHOP_PANEL_ENTRANCE_FRAMES, *(s32 *)(animation + SHOP_PANEL_CYCLE_TIMER)) != 0) {
        *(s32 *)(animation + SHOP_PANEL_CYCLE_TIMER) = 0;
        return 1;
    }
    *(s32 *)(animation + SHOP_PANEL_CYCLE_TIMER) += 1;
    return 0;
}

extern void *func_020a5f14(u8 *, u16);
extern s32 _s32_div_f(s32, s32);
/* Reset the shop's lower panel, panel alpha and side-panel entrance animations. */
void func_020aadd8(void) {
    func_020ade8c(SHOP_LOWER_PANEL_ANIMATION);
    func_020ade8c(SHOP_PANEL_ALPHA_ANIMATION);
    func_020ade8c(SHOP_SIDE_PANEL_ANIMATION);
}

/* Fade in the panel while sliding it into place, completing when the side panel arrives. */
s32 func_020aadf8(void) {
    u8 *alphaAnimation = func_020ade60(SHOP_PANEL_ALPHA_ANIMATION);
    u8 *positionAnimation;
    func_020aaa60(alphaAnimation + SHOP_PANEL_ENTRANCE_ALPHA, SHOP_PANEL_ENTRANCE_MIN_ALPHA, SHOP_PANEL_OPAQUE_ALPHA, SHOP_PANEL_ENTRANCE_FRAMES, *(s32 *)(alphaAnimation + SHOP_PANEL_CYCLE_TIMER));
    positionAnimation = func_020ade60(SHOP_LOWER_PANEL_ANIMATION);
    func_020aaaec((s32 *)(positionAnimation + SHOP_PANEL_ANIMATION_Y), SHOP_PANEL_ENTRANCE_START_Y, 0, SHOP_PANEL_ENTRANCE_FRAMES, *(s32 *)(positionAnimation + SHOP_PANEL_CYCLE_TIMER));
    if (func_020aae98() != 0) {
        *(s32 *)(positionAnimation + SHOP_PANEL_CYCLE_TIMER) = 0;
        *(s32 *)(alphaAnimation + SHOP_PANEL_CYCLE_TIMER) = 0;
        *(u8 *)(alphaAnimation + SHOP_PANEL_ENTRANCE_ALPHA) = 1;
        *(u8 *)(alphaAnimation + SHOP_PANEL_CYCLE_STATE) = 0;
        return 1;
    }
    *(u8 *)(alphaAnimation + SHOP_PANEL_CYCLE_STATE) = 1;
    *(s32 *)(alphaAnimation + SHOP_PANEL_CYCLE_TIMER) += 1;
    *(s32 *)(positionAnimation + SHOP_PANEL_CYCLE_TIMER) = *(s32 *)(alphaAnimation + SHOP_PANEL_CYCLE_TIMER);
    return 0;
}

#pragma push
#pragma optimization_level 2
s32 func_020aae98(void) {
    /* Slide the shop side panel into place once and report the frame it arrives. */
    u8 *animation = func_020ade60(SHOP_SIDE_PANEL_ANIMATION);
    if (animation[SHOP_PANEL_CYCLE_STATE] == SHOP_PANEL_ENTER) {
        if (func_020aaaec((s32 *)animation, -SHOP_SIDE_PANEL_START_DISTANCE, 0, SHOP_PANEL_ENTRANCE_FRAMES, *(s32 *)(animation + SHOP_PANEL_CYCLE_TIMER)) != 0) {
            animation[SHOP_PANEL_CYCLE_STATE] = SHOP_PANEL_HOLD;
            *(s32 *)(animation + SHOP_PANEL_CYCLE_TIMER) = 0;
            return 1;
        }
        ++*(s32 *)(animation + SHOP_PANEL_CYCLE_TIMER);
    }
    return 0;
}
#pragma pop
s32 func_020aaf08(void)
{
    u8 *alphaAnimation = func_020ade60(SHOP_SECOND_ALPHA_ANIMATION);
    /* Advance the second shop alpha animation to opaque and clear its phase when complete. */
    if (alphaAnimation[SHOP_PANEL_CYCLE_STATE] != 0) {
        if (func_020aaa60(alphaAnimation + SHOP_PANEL_ENTRANCE_ALPHA, SHOP_PANEL_ENTRANCE_MIN_ALPHA, SHOP_PANEL_OPAQUE_ALPHA, SHOP_PANEL_ENTRANCE_FRAMES, *(s32 *)(alphaAnimation + SHOP_PANEL_CYCLE_TIMER))) {
            alphaAnimation[SHOP_PANEL_CYCLE_STATE] = 0;
            *(s32 *)(alphaAnimation + SHOP_PANEL_CYCLE_TIMER) = 0;
            return 1;
        }
        alphaAnimation[SHOP_PANEL_CYCLE_STATE] = 2;
        ++*(s32 *)(alphaAnimation + SHOP_PANEL_CYCLE_TIMER);
    }
    return 0;
}

/* Add a step, apply the selected range boundary rule, and report boundary crossing. */
BOOL func_020aaf88(s32 *value, s32 step, s32 minimum, s32 end, s32 boundaryMode) {
    s32 next = *value + step;
    *value = next;
    if (next < minimum) {
        if (boundaryMode == RANGE_BOUNDARY_WRAP_TO_END) {
            if (end == minimum) {
                *value = minimum;
            } else {
                next = end - 1;
                *value = next;
            }
        } else if (boundaryMode == RANGE_BOUNDARY_WRAP_REMAINDER) {
            *value = end - (minimum - next);
        } else {
            *value = minimum;
        }
        return TRUE;
    }
    if (next < end) {
        goto inRange;
    }
    if (boundaryMode == RANGE_BOUNDARY_WRAP_TO_END) {
        *value = minimum;
    } else if (boundaryMode == RANGE_BOUNDARY_WRAP_REMAINDER) {
        *value = minimum + (next - end);
    } else if (end == minimum) {
        *value = minimum;
    } else {
        next = end - 1;
        *value = next;
    }
    return TRUE;
inRange:
    return FALSE;
}

/* Handle directional selection, confirmation, and cancellation in the shop's main menu. */
s32 func_020ab024(u8 *shop) {
    s32 direction = 0;
    if (data_021626a6 & 0x80) {
        direction = 1;
    } else if (data_021626a6 & 0x40) {
        direction = -1;
    } else if (data_021626a8 & 1) {
        if (*(s32 *)(shop + SHOP_MAIN_SELECTED_OPTION) == 2) {
            func_0210d27c(5);
            return 3;
        }
        func_0210d27c(0xb);
        func_020ade8c(0);
        return 1;
    } else if (data_021626a8 & 2) {
        func_0210d27c(5);
        *(s32 *)(shop + SHOP_MAIN_SELECTED_OPTION) = 2;
        func_020ade30(2);
        return 3;
    }
    if (direction != 0) {
        func_0210d27c(2);
        *func_020b442c() = SHOP_TOUCH_NONE;
        func_020aaf88((s32 *)(shop + SHOP_MAIN_SELECTED_OPTION), direction, 0, 3, 1);
        if (*(s32 *)(shop + SHOP_MAIN_SELECTED_OPTION) == 2) {
            func_020aed5c(0);
        }
    }
    return 0;
}

/* Dispatch shop submenu button and touch input, reset touch state on transitions, and tick the input delay. */
s32 func_020ab140(u8 *shop, u8 *state) {
    u8 nextState = *state;
    s32 result;
    if (*(s32 *)(shop + SHOP_DELAY) == 0) {
        if (*(s32 *)(shop + SHOP_MAIN_SELECTED_OPTION) == 0) {
            result = data_02143898[nextState](&nextState);
            if (result == SHOP_INPUT_IDLE) result = data_021438b0[nextState](&nextState);
        } else {
            result = data_0214388c[nextState](&nextState);
            if (result == SHOP_INPUT_IDLE) result = data_02143880[nextState](&nextState);
        }
        if (nextState != *state) {
            func_020abf3c();
            *state = nextState;
        }
    }
    if (result == SHOP_INPUT_COMPLETE) return SHOP_INPUT_COMPLETE;
    if (result == SHOP_INPUT_CANCEL) { func_020ade8c(0); return SHOP_INPUT_CANCEL; }
    if (result == SHOP_INPUT_CONFIRM) *(s32 *)(shop + SHOP_DELAY) = SHOP_INPUT_DELAY_TICKS;
    if (*(s32 *)(shop + SHOP_DELAY) > 0) --*(s32 *)(shop + SHOP_DELAY);
    else *(s32 *)(shop + SHOP_DELAY) = 0;
    return 0;
}

