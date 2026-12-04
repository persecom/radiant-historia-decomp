/* 12 functions from 0x02066D84 to 0x02067744 (main), found by ds-decomp. */
#include "common.h"
typedef struct { u32 ids[6]; } IdList6_6713c;
typedef struct { u32 ids[18]; } IdList18_6713c;
extern const IdList6_6713c data_0213fc8c;
extern const IdList18_6713c data_0213fca4;
extern const u32 data_0213fc74;
extern u8 data_021477a0[];
extern void func_02067354(void *,s32);
extern void *func_02067294(void *,u32);
extern void func_021091b4(void);
extern u8 *data_021600e0[];
extern const s16 gSinCosTable[];
typedef struct { s32 x,y,z; } UnkVec66;

extern void *func_0210c594(u32, u32);
extern void *func_0203be60(void *, void *, void *);
extern void func_021167f0(void *, void *);
extern void func_0210c5dc(void *);
extern void func_021167ac(void *, s32);
extern u32 data_02155c3c;
extern u8 *data_021600e8;
extern void func_0210d9e4(void *);
extern void func_0210db70(void *);
extern void func_0210dbd0(void *);
extern void func_0206713c(s32, s32);
extern void func_0206ed38(void);
extern void func_02067744(void);
s32 func_0210c2f4(void *,void *);
s32 func_02002404(s32,s32);
/* Advance the view toward its target and project its position to screen coordinates. */
void func_02066d84(void) {
    u8 *screen = data_021600e0[1];
    switch (screen[SCREEN_VIEW_MODE]) {
    case SCREEN_VIEW_MOVING_MODE_3:
    case SCREEN_VIEW_MOVING_MODE_4:
        *(s32 *)(screen + SCREEN_VIEW_POSITION) = *(s32 *)(screen + SCREEN_VIEW_MOTION_POSITION);
        *(s32 *)(screen + SCREEN_VIEW_POSITION + 4) = *(s32 *)(screen + SCREEN_VIEW_MOTION_POSITION + 8);
        if (func_0210c2f4(screen + SCREEN_VIEW_MOTION_POSITION, screen + SCREEN_VIEW_TARGET) > SCREEN_VIEW_STEP) {
            s32 angleIndex = func_02002404(*(s32 *)(screen + SCREEN_VIEW_TARGET) - *(s32 *)(screen + SCREEN_VIEW_MOTION_POSITION), *(s32 *)(screen + SCREEN_VIEW_TARGET + 8) - *(s32 *)(screen + SCREEN_VIEW_MOTION_POSITION + 8));
            angleIndex = (angleIndex % 65536) >> 4;
            s32 sinAngle = gSinCosTable[angleIndex * 2], cosAngle = gSinCosTable[angleIndex * 2 + 1];
            *(s32 *)(screen + SCREEN_VIEW_MOTION_POSITION) += (sinAngle * SCREEN_VIEW_STEP) >> 12;
            *(s32 *)(screen + SCREEN_VIEW_MOTION_POSITION + 8) += (cosAngle * SCREEN_VIEW_STEP) >> 12;
        } else {
            *(UnkVec66 *)(screen + SCREEN_VIEW_MOTION_POSITION) = *(UnkVec66 *)(screen + SCREEN_VIEW_TARGET);
            (*(void (**)(void))(screen + SCREEN_VIEW_ARRIVAL_CALLBACK))();
        }
        break;
    default:
        *(UnkVec66 *)(screen + SCREEN_VIEW_POSITION) = *(UnkVec66 *)(screen + SCREEN_VIEW_DEFAULT_POSITION);
    }
    *(s32 *)(screen + SCREEN_VIEW_SCREEN_X) = (*(s32 *)(screen + SCREEN_VIEW_POSITION) * *(s32 *)(screen + SCREEN_VIEW_SCALE)) / 4096 + SCREEN_VIEW_CENTER_X;
    *(s32 *)(screen + SCREEN_VIEW_SCREEN_Y) = (*(s32 *)(screen + SCREEN_VIEW_POSITION + 4) * *(s32 *)(screen + SCREEN_VIEW_SCALE)) / 4096 + SCREEN_VIEW_CENTER_Y;
}

/* Create particle lists, register update and draw tasks, and load the texture group. */
void func_02066eac(s32 textureGroup) {
    s32 updatePriority = 0x3f6;
    if (data_021600e8 != NULL) {
        return;
    }
    data_021600e8 = (u8 *)func_0210c594(0x60, data_02155c3c);
    func_021167ac(data_021600e8 + 0x3c, 8);
    func_021167ac(data_021600e8 + 0x48, 0x60);
    func_021167ac(data_021600e8 + 0x54, 0x24);
    *(void (**)(void))data_021600e8 = func_0206ed38;
    *(s32 *)(data_021600e8 + 4) = updatePriority;
    func_0210d9e4(data_021600e8);
    *(void (**)(void))(data_021600e8 + 0x14) = func_02067744;
    *(s32 *)(data_021600e8 + 0x18) = updatePriority - 0xc;
    func_0210db70(data_021600e8 + 0x14);
    if (textureGroup == 0x12) {
        *(void (**)(void))(data_021600e8 + 0x28) = func_02067744;
        *(s32 *)(data_021600e8 + 0x2c) = updatePriority - 0xc;
        func_0210dbd0(data_021600e8 + 0x28);
    } else {
        *(void (**)(void))(data_021600e8 + 0x28) = NULL;
    }
    func_0206713c(textureGroup, 0);
}

void linked_list_remove(void *,void *);
void func_0210da14(void *);
void func_0210dba0(void *);
void func_0210dbe8(void *);
/* Free all effects, particles, resources, and scheduled spawns, then unregister the manager tasks. */
void func_02066f9c(void) {
    u8 *effect,*childOrScheduled;
    while((effect=*(u8 **)(data_021600e8+FX_MANAGER_EFFECTS))!=0) {
        while((childOrScheduled=*(u8 **)(effect+FX_EFFECT_PARTICLES))!=0) {
            linked_list_remove(effect+FX_EFFECT_PARTICLES,childOrScheduled);
            if(childOrScheduled)func_0210c5dc(childOrScheduled);
        }
        linked_list_remove(data_021600e8+FX_MANAGER_EFFECTS,effect);
        if((u8)(effect[FX_EFFECT_ATTACHMENT_KIND]+254)<=1) {
            if(*(void **)(effect+FX_EFFECT_ATTACHMENT)) {
                func_0210c5dc(*(void **)(effect+FX_EFFECT_ATTACHMENT));
                *(void **)(effect+FX_EFFECT_ATTACHMENT)=0;
            }
        }
        if(effect)func_0210c5dc(effect);
    }
    {
        u8 *resourceEntry, *nextResource;
        resourceEntry=*(u8 **)(data_021600e8+FX_MANAGER_RESOURCES);
        while(resourceEntry) {
            nextResource=*(u8 **)(resourceEntry+0xc);
            linked_list_remove(data_021600e8+FX_MANAGER_RESOURCES,resourceEntry);
            if(*(void **)resourceEntry) {
                func_0210c5dc(*(void **)resourceEntry);
                *(void **)resourceEntry=0;
            }
            if(resourceEntry)func_0210c5dc(resourceEntry);
            resourceEntry=nextResource;
        }
    }
    while((childOrScheduled=*(u8 **)(data_021600e8+FX_MANAGER_SCHEDULED))!=0) {
        linked_list_remove(data_021600e8+FX_MANAGER_SCHEDULED,childOrScheduled);
        if((u8)(childOrScheduled[FX_SCHEDULED_ATTACHMENT_KIND]+254)<=1) {
            if(*(void **)(childOrScheduled+FX_SCHEDULED_ATTACHMENT)) {
                func_0210c5dc(*(void **)(childOrScheduled+FX_SCHEDULED_ATTACHMENT));
                *(void **)(childOrScheduled+FX_SCHEDULED_ATTACHMENT)=0;
            }
        }
        if(childOrScheduled)func_0210c5dc(childOrScheduled);
    }
    func_0210da14(data_021600e8);
    func_0210dba0(data_021600e8+FX_MANAGER_DRAW_TASK);
    if(*(void **)(data_021600e8+FX_MANAGER_EXTRA_DRAW_TASK))func_0210dbe8(data_021600e8+FX_MANAGER_EXTRA_DRAW_TASK);
    if(data_021600e8)func_0210c5dc(data_021600e8);
    data_021600e8=0;
}

