/* 5 functions from 0x020637E4 to 0x02064590 (main), found by ds-decomp. */
#include "common.h"
#include "vblank_dispatch.h"

extern u8 *data_021600c4;
extern u8 **data_02160244;
extern u32 data_02155c3c;
extern void func_0210da14(void *);
extern void func_0210c5dc(void *);
extern void *func_0210c594(u32, u32);
extern void func_0210d9e4(void *);
extern void battle_entities_update(void);
extern void func_02064590(void);
extern void func_02064a30(void);
extern void func_0202d444(void *);
extern s32 battle_grid_resolve_moves(void *);
s16 func_02063e18(void);
#pragma push
#pragma optimization_level 3
#pragma scheduling off

#pragma pop

/* Check the nine battle cells for a field_18 value of at least two, traversing their occupant lists. */
s16 func_02063e18(void) {
    u8 *cell;
    s32 found = 0;
    u8 cellIndex;
    for (cellIndex = 0; cellIndex < 9; cellIndex++) {
        cell = *(u8 **)((u8 *)data_02160244 + cellIndex * 4 + BATTLE_GRID_CELL_TABLE);
        u16 field_18 = *(u16 *)(cell + 0x18);
        if (field_18 != 0) {
            if (field_18 >= 2) {
                found = 1;
            }
        }
        {
            u8 *occupant = *(u8 **)(cell + BATTLE_CELL_OCCUPANT_LIST);
            while (occupant != NULL) {
                occupant = *(u8 **)(occupant + BATTLE_OCCUPANT_NEXT);
            }
        }
    }
    return found;
}

/* Register the battle entity, actor part synchronization and attachment position tasks. */
void func_02063e84(void) {
    data_021600c4 = (u8 *)heap_alloc_zeroed(BATTLE_FRAME_TASKS_BYTES, data_02155c3c);
    *(void **)(data_021600c4 + 0x0) = (void *)battle_entities_update;
    *(u32 *)(data_021600c4 + 0x4) = BATTLE_ENTITY_UPDATE_PRIORITY;
    func_0210d9e4(data_021600c4);
    *(void **)(data_021600c4 + BATTLE_FRAME_TASK_BYTES) = (void *)func_02064590;
    *(u32 *)(data_021600c4 + 0x18) = BATTLE_PART_SYNC_PRIORITY;
    func_0210d9e4(data_021600c4 + BATTLE_FRAME_TASK_BYTES);
    *(void **)(data_021600c4 + 0x28) = (void *)func_02064a30;
    *(u32 *)(data_021600c4 + 0x2c) = BATTLE_POSITION_UPDATE_PRIORITY;
    func_0210d9e4(data_021600c4 + 0x28);
}

void func_02063f20(void) {
    /* Unregister the three battle frame tasks and free their shared storage. */
    func_0210da14(data_021600c4);
    func_0210da14(data_021600c4 + BATTLE_FRAME_TASK_BYTES);
    func_0210da14(data_021600c4 + 2 * BATTLE_FRAME_TASK_BYTES);
    if (data_021600c4 != NULL) {
        func_0210c5dc(data_021600c4);
        data_021600c4 = NULL;
    }
}

extern u8 *data_02160a6c;
extern void func_020de0a8(void *);
extern const s16 gSinCosTable[];
extern u16 gCameraYaw;
extern u32 gLcgState[3];
extern s32 func_020dd9b4(void *, s32 *);
extern s32 func_02117d80(s32);
extern void actor_set_anim_state(void *, s32, s32);
extern void linked_list_remove(void *, void *);
extern void func_0210d27c(s32);
extern void func_020ddf2c(void *);
extern void func_020dde88(void *);
extern void func_020f1dd4(void *, s32);
extern void *func_02030630(u8 *, u16);
/* Per-frame battle entity pass: blink/fade, anim states, knockback, and list bookkeeping. */
void battle_entities_update(void) {
    u8 *actor, *aux, *node;
    s32 anim_done = 0;
    if (data_02160a6c == NULL) return;
    for (actor = *(u8 **)(data_02160a6c + 0xac); actor; actor = *(u8 **)(actor + 0x16c)) {
        if (actor[0x104] != 4) *(u16 *)(actor + 0x88) = 0x7fff;
        switch (actor[0x104]) {
        case 1: case 2: case 4: case 5: case 7: case 8: break;
        case 3: case 9:
            *(u16 *)(actor + 0x88) = 0x7fff;
            if (++actor[0x9c] < 6 && (s32)actor[0x9c] % 4 < 2)
                *(u16 *)(actor + 0x88) = *(u16 *)(actor + 0x8a);
            break;
        case 0:
            if (((u8 *)data_02160244)[0x10c] == 0) func_020de0a8(actor);
            break;
        case 6:
            aux = *(u8 **)(actor + 0x128);
            if (*(u32 *)(aux + 0x24) == 0) {
                while ((node = *(u8 **)(aux + 0x58)) != NULL) {
                    linked_list_remove(aux + 0x58, node);
                    if (node) func_0210c5dc(node);
                }
            }
            break;
        }
    }
    for (actor = *(u8 **)(data_02160a6c + 0xb8); actor; actor = *(u8 **)(actor + 0x174)) {
        *(u16 *)(actor + 0x88) = 0x7fff;
        if (actor[0x104] == 3 || actor[0x104] == 9) {
            actor[0x9c]++;
            if (actor[0x9c] < 6 && (s32)actor[0x9c] % 4 < 2)
                *(u16 *)(actor + 0x88) = *(u16 *)(actor + 0x8a);
        }
        if (actor[0x104] == 3) {
            s32 anim;
            anim_done = 0;
            anim = func_020dd9b4(actor, &anim_done);
            switch (*(u16 *)(actor + 0x8e)) {
            case 0x12d: case 0x12e: case 0x12f: case 0x130:
                if (!(*(u32 *)(*(u8 **)(actor + 0x118) + 0x78) & 0x30) && anim_done)
                    actor_set_anim_state(actor, 0, 0);
                break;
            default:
                if (!(*(u32 *)(*(u8 **)(actor + 0x118) + 0x78) & 0x20)) {
                    if (func_02117d80(anim) == 1 && *(u32 *)(*(u8 **)(actor + 0x118) + 0x6c) == 0) {
                        s32 angle = ((gCameraYaw + 0x8000) % 0x10000) >> 4;
                        s16 dx = gSinCosTable[angle * 2 + 1];
                        s16 dz = gSinCosTable[angle * 2];
                        *(s32 *)(actor + 0) += dx * 30;
                        *(s32 *)(actor + 8) += dz * 30;
                        *(u32 *)(*(u8 **)(actor + 0x118) + 0x6c) = 1;
                    }
                    if (anim_done) actor_set_anim_state(actor, 1, 0);
                }
                break;
            }
        } else if (actor[0x104] != 3 && *(u32 *)(*(u8 **)(actor + 0x118) + 0x6c) != 0) {
            s32 angle = ((gCameraYaw + 0x8000) % 0x10000) >> 4;
            s16 dx = gSinCosTable[angle * 2 + 1];
            s16 dz = gSinCosTable[angle * 2];
            *(s32 *)(actor + 0) -= dx * 6;
            *(s32 *)(actor + 8) -= dz * 6;
            ++*(u32 *)(*(u8 **)(actor + 0x118) + 0x6c);
            if (*(u32 *)(*(u8 **)(actor + 0x118) + 0x6c) > 5) {
                *(u32 *)(*(u8 **)(actor + 0x118) + 0x6c) = 0;
                func_020de0a8(actor);
            }
        }
        if (actor[0xa2] & 1) {
            u16 color;
            actor[0x9c] += 4;
            if (actor[0x9c] > 31) actor[0x9c] = 31;
            if (!(actor[0xa2] & 0x20)) {
                func_0210d27c(0x2b);
                actor[0xa2] |= 0x20;
            }
            color = 31 - actor[0x9c];
            *(u16 *)(actor + 0x88) = color | (color << 5) | (color << 10);
            *(s16 *)(actor + 0x9a) -= 4;
            if (*(volatile s16 *)(actor + 0x9a) <= 1) {
                actor[0xa2] |= 0x10;
                *(s16 *)(actor + 0x9a) = 1;
            }
        }
    }
    for (actor = *(u8 **)(data_02160a6c + 0x70); actor; actor = *(u8 **)(actor + 0x13c)) {
        if (actor[0xa2] & 4) {
            --*(s16 *)(actor + 0x98);
            if (*(volatile s16 *)(actor + 0x98) < 0) *(s16 *)(actor + 0x98) = 0;
            if (*(volatile s16 *)(actor + 0x98) == 0) {
                anim_done = 0;
                func_020dd9b4(actor, &anim_done);
                if (anim_done) {
                    if (*(u32 *)(*(u8 **)(actor + 0x128) + 0x18) & 2)
                        actor_set_anim_state(actor, 13, 0);
                    else func_020de0a8(actor);
                    actor[0xa2] &= 0xfb;
                }
            }
        }
        if (*(u32 *)(actor + 0x80) & 0x80) {
            u32 v;
            v = gLcgState[1] * gLcgState[0] + gLcgState[2];
            gLcgState[0] = v;
            *(u32 *)(actor + 0x3c) = (u16)(((v >> 16) * 6) >> 16);
            v = gLcgState[1] * gLcgState[0] + gLcgState[2];
            gLcgState[0] = v;
            *(u32 *)(actor + 0x44) = (u16)(((v >> 16) * 6) >> 16);
            if (++actor[0xa6] > 10) {
                actor[0xa6] = 0;
                *(u32 *)(actor + 0x3c) = 0;
                *(u32 *)(actor + 0x44) = 0;
                *(u32 *)(actor + 0x80) &= ~0x80;
            }
        }
        if (*(u16 *)(actor + 0x8e) == 0x353) func_020ddf2c(actor);
        else func_020dde88(actor);
    }
    for (actor = *(u8 **)(data_02160a6c + 0x94); actor; actor = *(u8 **)(actor + 0x198)) {
        if (*(u32 *)(*(u8 **)(actor + 0x118) + 0x70)) {
            aux = *(u8 **)(actor + 0x108);
            *(u32 *)(aux + 0x14) |= 1;
            {
            u32 x = *(u32 *)actor, y = *(u32 *)(actor + 4), z = *(u32 *)(actor + 8);
            node = *(u8 **)aux;
            *(u32 *)(node + 0x6c) = x;
            *(u32 *)(node + 0x70) = y;
            *(u32 *)(node + 0x74) = z;
            }
            *(u32 *)(node + 0xf4) = 1;
            func_020f1dd4(aux, 1);
        }
    }
    for (node = *(u8 **)(data_02160a6c + 0xac); node; node = *(u8 **)(node + 0x16c)) {
        aux = *(u8 **)(node + 0x118);
        actor = *(u8 **)(aux + 0xa0);
        if (*(u16 *)(actor + 2)) {
            ++*(s16 *)actor;
            if (*(volatile s16 *)actor > 64) {
                u8 *entry;
                *(s16 *)actor = 0;
                entry = *(u8 **)((u8 *)func_02030630(actor, *(u16 *)(actor + 2)) + 8);
                if (!entry) entry = *(u8 **)(actor + 8);
                *(u16 *)(actor + 2) = *(u16 *)entry;
            }
        } else if (*(u32 *)(aux + 0x78) && (aux = *(u8 **)(actor + 8)) != NULL) {
            *(s16 *)actor = 0;
            *(u16 *)(actor + 2) = *(u16 *)aux;
        }
    }
}

