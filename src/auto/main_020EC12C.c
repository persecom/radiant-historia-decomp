/* 19 functions from 0x020EC12C to 0x020ED0BC (main), found by ds-decomp. */
#include "common.h"
#include "event_model_draw.h"

extern void func_02108594(void *);
extern void func_0210c5dc(void *);
extern u8 *data_02160ab4;
extern void func_020ebc24(u8 *);
extern s32 func_020ebddc(void *, s32);
extern void linked_list_remove(u8 *, u8 *);
extern void func_0210da14(void *);
extern void func_0210dba0(void *);
extern void func_0210dbe8(void *);
extern void func_0210dc70(void *);
extern u8 data_02160ad8[];
extern u8 data_02160ac4[];
extern u8 data_02160ab8[];
extern void *data_02155c3c;
extern void func_0210db10(void *);
extern void func_0210db58(void *);
extern void func_0210dae0(void *);
extern void func_0210db40(void *);
extern void func_020ed0bc(void);
extern void *func_0210c594(s32, void *);
extern void *func_0210853c(void);
void func_020ec548(u8 *arg0);
extern void func_021167ac(void *, s32);
extern void func_0210d9e4(void *);
extern void func_0210db70(void *);
extern void func_0210dbd0(void *);
extern void func_0210dc58(void *);
extern void func_020ec588(void);
extern void func_020ec6f8(void);
extern void func_020ec6ac(void);
/* Allocate the event model manager and register its update, draw, and post-update callbacks. */
void func_020ec12c(void) {
    s32 updatePriority = EVENT_MODEL_UPDATE_PRIORITY;
    if (data_02160ab4 != NULL) {
        return;
    }
    data_02160ab4 = (u8 *)func_0210c594(EVENT_MODEL_MANAGER_BYTES, data_02155c3c);
    func_021167ac(data_02160ab4 + 0x50, EVENT_MODEL_LIST_LINK_OFFSET);
    *(void (**)(void))(data_02160ab4 + EVENT_MODEL_UPDATE_NODE) = func_020ec588;
    *(s32 *)(data_02160ab4 + EVENT_MODEL_UPDATE_NODE + 4) = updatePriority;
    func_0210d9e4(data_02160ab4);
    *(void (**)(void))(data_02160ab4 + EVENT_MODEL_DRAW_NODE) = func_020ec6f8;
    *(s32 *)(data_02160ab4 + EVENT_MODEL_DRAW_NODE + 4) = updatePriority - EVENT_MODEL_DRAW_PRIORITY_DELTA;
    func_0210db70(data_02160ab4 + EVENT_MODEL_DRAW_NODE);
    *(void (**)(void))(data_02160ab4 + EVENT_MODEL_SECOND_DRAW_NODE) = func_020ec6f8;
    *(s32 *)(data_02160ab4 + EVENT_MODEL_SECOND_DRAW_NODE + 4) = updatePriority - 0xc;
    func_0210dbd0(data_02160ab4 + EVENT_MODEL_SECOND_DRAW_NODE);
    *(void (**)(void))(data_02160ab4 + EVENT_MODEL_POST_UPDATE_NODE) = func_020ec6ac;
    *(s32 *)(data_02160ab4 + EVENT_MODEL_POST_UPDATE_NODE + 4) = EVENT_MODEL_POST_UPDATE_PRIORITY;
    func_0210dc58(data_02160ab4 + EVENT_MODEL_POST_UPDATE_NODE);
    *(s32 *)(data_02160ab4 + EVENT_MODEL_CHAIN_FINISHED) = 0;
    *(s32 *)(data_02160ab4 + EVENT_MODEL_DRAW_PASS) = 1;
}

void func_020ec218(void) {
    /* Destroy all event model instances, unregister scheduler nodes, and free the manager. */
    while (*(u8 **)(data_02160ab4 + EVENT_MODEL_LIST) != NULL) {
        func_020ec548(*(u8 **)(data_02160ab4 + EVENT_MODEL_LIST));
    }
    func_0210da14(data_02160ab4);
    func_0210dba0(data_02160ab4 + EVENT_MODEL_DRAW_NODE);
    func_0210dbe8(data_02160ab4 + EVENT_MODEL_SECOND_DRAW_NODE);
    func_0210dc70(data_02160ab4 + EVENT_MODEL_POST_UPDATE_NODE);
    if (data_02160ab4 != NULL) {
        func_0210c5dc(data_02160ab4);
        data_02160ab4 = NULL;
    }
}

extern u8 *data_02160aa4;
extern s32 data_02155bac;
extern void func_02108ffc(void);
extern void *func_020eb400(void);
extern s32 func_020eb44c(void *, u32, u32, s32, s32);
extern void func_021167f0(void *, void *);
#pragma optimization_level 0
/* Load a supported 2D character resource and register its initialized instance. */
u8 *func_020ec294(u32 resourceId, u16 variant, s32 value34, s32 resourceOffset) {
    void *resource = NULL;
    s32 active = 1;
    u8 *instance = NULL;
    u32 resourceLocation;

    if (resourceId == 0x2b02) {
        resourceLocation = *(u32 *)(data_02160aa4 + 0x14) + resourceOffset;
    } else {
        resourceLocation = *(u32 *)(data_02160aa4 + 0xc) + resourceOffset;
    }

    func_02108ffc();

    if (resourceId > 0x7d0 && resourceId < 0xf9f) {
        void *loadedResource = func_020eb400();
        data_02155bac = 0;
        if (func_020eb44c(loadedResource, resourceId, resourceLocation, 0, 0) == 0) {
            (void)0;
        }
        data_02155bac = 1;
        resource = loadedResource;
    } else if (resourceId > 0x1f40 && resourceId < 0x2af7) {
        void *loadedResource = func_020eb400();
        data_02155bac = 0;
        if (func_020eb44c(loadedResource, resourceId, resourceLocation, 0, 1) == 0) {
            (void)0;
        }
        data_02155bac = 1;
        resource = loadedResource;
    } else if (resourceId > 0x2af8 && resourceId < 0x2b03) {
        void *loadedResource = func_020eb400();
        if (func_020eb44c(loadedResource, resourceId, resourceLocation, 0, 2) == 0) {
            (void)0;
        }
        resource = loadedResource;
    } else if (resourceId > 0xfa0 && resourceId < 0x1004) {
        void *loadedResource = func_020eb400();
        data_02155bac = 0;
        if (func_020eb44c(loadedResource, resourceId, resourceLocation, 0, 3) == 0) {
            (void)0;
        }
        data_02155bac = 1;
        resource = loadedResource;
    } else {
        return NULL;
    }

    instance = (u8 *)func_0210c594(CHARACTER2D_INSTANCE_SIZE, data_02155c3c);
    func_02108ffc();
    *(s32 *)(instance + CHARACTER2D_ACTIVE) = active;
    *(u32 *)(instance + CHARACTER2D_RESOURCE_ID) = resourceId;
    *(u32 *)(instance + CHARACTER2D_VARIANT) = variant;
    *(void **)(instance + CHARACTER2D_RESOURCE) = resource;
    *(s32 *)(instance + 0x38) = 0;
    *(s32 *)(instance + CHARACTER2D_SCALE_X) = 0x1000;
    *(s32 *)(instance + CHARACTER2D_SCALE_Y) = 0x1000;
    *(u16 *)(instance + CHARACTER2D_COLOR) = 0x7fff;
    func_021167f0(data_02160ab4 + 0x50, instance);
    if (resourceId == 0x2b02) {
        *(u32 *)(instance + 0x30) = *(u32 *)(data_02160aa4 + 0x14);
        *(s32 *)(instance + 0x34) = value34;
    } else {
        *(u32 *)(instance + 0x30) = *(u32 *)(data_02160aa4 + 0xc);
        *(s32 *)(instance + 0x34) = value34;
    }
    return instance;
}
#pragma optimization_level 4
