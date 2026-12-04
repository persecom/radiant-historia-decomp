/* 8 functions from 0x0205317C to 0x02054118 (main), found by ds-decomp. */
#include "common.h"
#include "actor_motion.h"

extern s32 func_02054e14(void *);
extern s32 func_020552e4(void *);

extern s32 func_0205453c(void *);
extern void func_02055564(void *, u8);

void func_02054018(u8 *actor) {
    /* Select a random or cyclic route destination, then move until it is reached. */
    u8 *behavior = *(u8 **)(actor + ACTOR_BEHAVIOR);
    if (*(u8 *)(behavior + ACTOR_ROUTE_BEHAVIOR) % 10 != ACTOR_ROUTE_BEHAVIOR_KIND) {
        return;
    }
    switch (*(u16 *)(behavior + ACTOR_ROAM_PHASE)) {
    case 1:
        if (*(u16 *)(behavior + ACTOR_ROAM_RADIUS) != 0) {
            if (func_0205453c(actor) != 0) {
                *(u16 *)(behavior + ACTOR_ROAM_PHASE) = 2;
            } else {
                *(u16 *)(behavior + ACTOR_ROAM_PHASE) = 0;
            }
        } else {
            u8 *waypoint = *(u8 **)(behavior + ACTOR_ROUTE_LIST);
            while (waypoint != NULL) {
                if (*waypoint == *(u8 *)(behavior + ACTOR_ROUTE_INDEX)) {
                    break;
                }
                waypoint = *(u8 **)(waypoint + ACTOR_ROUTE_NODE_NEXT);
            }
            if (waypoint == NULL) {
                *(u16 *)(behavior + ACTOR_ROAM_PHASE) = 0;
            } else {
                *(u32 *)(actor + ACTOR_DESTINATION) = *(u32 *)(waypoint + ACTOR_ROUTE_NODE_X);
                *(u32 *)(actor + ACTOR_DESTINATION_Z) = *(u32 *)(waypoint + ACTOR_ROUTE_NODE_Z);
                *(u8 *)(behavior + ACTOR_ROUTE_INDEX) += 1;
                *(u8 *)(behavior + ACTOR_ROUTE_INDEX) %= *(u16 *)(behavior + ACTOR_ROUTE_COUNT);
            }
            *(u16 *)(behavior + ACTOR_ROAM_PHASE) = 2;
        }
        break;
    case 2:
        func_02055564(actor, *(u8 *)(behavior + ACTOR_ROAM_SPEED));
        if (*(u8 *)(behavior + ACTOR_BEHAVIOR_MOVING) == 0) {
            *(u16 *)(behavior + ACTOR_ROAM_PHASE) = 0;
        }
        break;
    }
}

