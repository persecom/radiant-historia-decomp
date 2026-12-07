/* 25 functions from 0x020E9354 to 0x020EA188 (main), found by ds-decomp. */
#include "common.h"
#include "quad_renderer.h"
#include "battle_command.h"
#include "scene_callbacks.h"
extern u8 *data_02160204;
extern u8 **data_02160244;
s32 func_020e586c(void *, u8, u8);
s32 func_02022068(u16);
s32 func_020e55d8(u8, s32);

extern void func_02108594(void *);
extern void func_0210c5dc(void *);
extern void func_020e86c0(s32);
extern void func_021167ac(void *, s32);
extern void func_020e9860(void);
extern void func_0210dae0(void *);
extern void linked_list_remove(void *, void *);
extern void func_021167f0(void *, void *);
extern void func_0210db10(void *);
extern void func_0210eb80(void *);
extern void func_020e9684(void *);
extern u8 *data_02160a74;
extern u8 *data_02160a7c;
extern void func_0210da14(void *);
extern u8 *data_02160a7c;
extern u8 *data_02160a80;
extern u32 data_02155c3c;
extern void *func_0210c594(u32, u32);
extern void func_020ea64c(void);
extern void func_0210db70(void *);
extern void func_0210dbd0(void *);
extern void func_0210dba0(void *);
extern void func_0210dbe8(void *);
extern void func_020ea164(void **);
/* Enter battle state 24 and initialize its two halfword fields. */
void func_020e9354(u16 stateValue) {
    u8 *battle = data_02160a74;
    func_020e86c0(0x18);
    *(u16 *)(battle + 0x148) = 0;
    *(u16 *)(battle + 0x14a) = stateValue;
}

/* Filter configured battle commands by available skills, inventory, combatant status, and battle restrictions. */
void func_020e9384(u8 *combatant) {
u8 *battle=data_02160a74;
*(u16 *)(battle + BATTLE_COMMAND_ENABLED_MASK)=*(u16 *)(battle + BATTLE_COMMAND_CONFIGURED_MASK);
if(*(u16 *)(battle + BATTLE_COMMAND_CONFIGURED_MASK)&BATTLE_COMMAND_SKILLS) {
s32 available=0; u16 candidate;
for(candidate=0;candidate<15;candidate++) if(func_020e586c(combatant,(u8)*(u16 *)(combatant + BATTLE_COMMAND_ACTOR_ID),(u8)candidate)) available=1;
if(!available) *(u16 *)(battle + BATTLE_COMMAND_ENABLED_MASK)&=0xfffd;
}
if(*(u32 *)(*(u8 **)(combatant + BATTLE_COMMAND_ACTOR_DATA) + BATTLE_COMMAND_STATUS_FLAGS)&4) *(u16 *)(battle + BATTLE_COMMAND_ENABLED_MASK)&=0xfffd;
if(*(u16 *)(battle + BATTLE_COMMAND_CONFIGURED_MASK)&BATTLE_COMMAND_ITEMS) {
s32 available=0; u16 candidate;
for(candidate=1;candidate<61;candidate++) if(func_02022068(candidate)) {available=1;break;}
if(!available) *(u16 *)(battle + BATTLE_COMMAND_ENABLED_MASK)&=0xfff7;
}
if(*(u16 *)(battle + BATTLE_COMMAND_CONFIGURED_MASK)&0x40) {
s32 available=0;
if(func_020e55d8((u8)*(u16 *)(combatant + BATTLE_COMMAND_ACTOR_ID),0)) available=1;
if(available) *(u16 *)(battle + BATTLE_COMMAND_ENABLED_MASK)|=0x40;
else *(u16 *)(battle + BATTLE_COMMAND_ENABLED_MASK)&=0xffbf;
}
if(!data_02160204[0x11c]) *(u16 *)(battle + BATTLE_COMMAND_ENABLED_MASK)&=0xffbf;
if((*(u32 *)(*(u8 **)(combatant + BATTLE_COMMAND_ACTOR_DATA) + BATTLE_COMMAND_STATUS_FLAGS)&8) || (*(u32 *)(*(u8 **)(combatant + BATTLE_COMMAND_ACTOR_DATA) + BATTLE_COMMAND_STATUS_FLAGS)&0x10000000)) *(u16 *)(battle + BATTLE_COMMAND_ENABLED_MASK)&=0xfff7;
if(*(u32 *)(*(u8 **)(combatant + BATTLE_COMMAND_ACTOR_DATA) + BATTLE_COMMAND_STATUS_FLAGS)&0x4000000) *(u16 *)(battle + BATTLE_COMMAND_ENABLED_MASK)&=0xfffe;
if(*(u32 *)(*(u8 **)(combatant + BATTLE_COMMAND_ACTOR_DATA) + BATTLE_COMMAND_STATUS_FLAGS)&0x8000000) *(u16 *)(battle + BATTLE_COMMAND_ENABLED_MASK)&=0xfffd;
if((*data_02160244)[0x8c]==1) *(u16 *)(battle + BATTLE_COMMAND_ENABLED_MASK)&=0xff7f;
if(*(s16 *)(data_02160a74+0xc8)>=9) *(u16 *)(battle + BATTLE_COMMAND_ENABLED_MASK)&=0xfffb;
}

void func_020e95d0(void) {
    *(u16 *)(data_02160a74 + 0x1b0) = 0;
}

/* Initialize the polygon-group list and register the quad renderer's draw task. */
void func_020e95ec(u8 *renderer) {
    func_021167ac(renderer + 0x14, 0);
    *(void **)(renderer + SCENE_CALLBACK_FUNCTION) = (void *)func_020e9860;
    *(u32 *)(renderer + SCENE_CALLBACK_PRIORITY) = 0x3ec;
    *(void **)(renderer + 8) = renderer;
    func_0210dae0(renderer);
}

/* Release the renderer's polygon group and unregister its render callback. */
void func_020e9620(void *rendererTask) {
    u8 *renderer = (u8 *)rendererTask;
    if (*(void **)(renderer + QUAD_RENDERER_POLYGON_GROUP) != NULL) {
        func_020e9684(*(void **)(renderer + QUAD_RENDERER_POLYGON_GROUP));
        if (*(void **)(renderer + QUAD_RENDERER_POLYGON_GROUP) != NULL) {
            func_0210c5dc(*(void **)(renderer + QUAD_RENDERER_POLYGON_GROUP));
            *(void **)(renderer + QUAD_RENDERER_POLYGON_GROUP) = NULL;
        }
    }
    func_0210db10(rendererTask);
}

void func_020e965c(void *renderer, void *polygonGroup) {
    /* Attach a polygon group to the renderer and initialize its material list. */
    func_021167f0((u8 *)renderer + QUAD_RENDERER_POLYGON_GROUP_LIST, polygonGroup);
    func_021167ac((u8 *)polygonGroup + QUAD_POLYGON_GROUP_MATERIAL_LIST, 0);
    *(void **)((u8 *)polygonGroup + QUAD_POLYGON_GROUP_OWNER) = renderer;
}

void func_020e9684(void *arg0) {
    linked_list_remove((u8 *)*(void **)((u8 *)arg0 + 8) + 0x14, arg0);
}

/* Release a quad material's texture resource and unlink it from its owner. */
void func_020e969c(void *materialObject) {
    u8 *material = (u8 *)materialObject;
    if (*(void **)(material + QUAD_MATERIAL_TEXTURE_RESOURCE) != NULL) {
        func_0210eb80(*(void **)(material + QUAD_MATERIAL_TEXTURE_RESOURCE));
        if (*(void **)(material + QUAD_MATERIAL_TEXTURE_RESOURCE) != NULL) {
            func_0210c5dc(*(void **)(material + QUAD_MATERIAL_TEXTURE_RESOURCE));
            *(void **)(material + QUAD_MATERIAL_TEXTURE_RESOURCE) = NULL;
        }
    }
    linked_list_remove((u8 *)*(void **)(material + QUAD_MATERIAL_OWNER) + QUAD_MATERIAL_OWNER_LIST, materialObject);
}

/* Free a quad child group's record array and unlink the group from its owner. */
void func_020e96e0(u8 *childGroup) {
    if (*(void **)(childGroup + QUAD_CHILD_GROUP_RECORDS) != NULL) {
        func_0210c5dc(*(void **)(childGroup + QUAD_CHILD_GROUP_RECORDS));
        *(void **)(childGroup + QUAD_CHILD_GROUP_RECORDS) = NULL;
    }
    linked_list_remove(*(u8 **)(childGroup + 8) + 0x20, childGroup);
}

void func_020e9714(u8 *arg0) {
    linked_list_remove(*(u8 **)(arg0 + 8) + 0x4c, arg0);
}

/* Release material textures, unlink renderer groups, and free the renderer task. */
void func_020e972c(u8 *rendererTask) {
    u8 *renderer = rendererTask;
    if (*(void **)(renderer + QUAD_RENDERER_MATERIALS) != NULL) {
        s32 materialIndex, materialCount = *(s32 *)(renderer + QUAD_RENDERER_MATERIAL_COUNT);
        for (materialIndex = 0; materialIndex < materialCount; materialIndex++) {
            u8 *material = *(u8 **)(renderer + QUAD_RENDERER_MATERIALS) + materialIndex * QUAD_MATERIAL_SIZE;
            func_0210eb80(*(void **)(material + QUAD_MATERIAL_TEXTURE_RESOURCE));
            if (*(void **)(material + QUAD_MATERIAL_TEXTURE_RESOURCE) != NULL) {
                func_0210c5dc(*(void **)(material + QUAD_MATERIAL_TEXTURE_RESOURCE));
                *(void **)(material + QUAD_MATERIAL_TEXTURE_RESOURCE) = NULL;
            }
            func_020e969c(material);
        }
        if (*(void **)(renderer + QUAD_RENDERER_MATERIALS) != NULL) {
            func_0210c5dc(*(void **)(renderer + QUAD_RENDERER_MATERIALS));
            *(void **)(renderer + QUAD_RENDERER_MATERIALS) = NULL;
        }
    }
    if (*(void **)(renderer + QUAD_RENDERER_POLYGON_GROUP) != NULL) {
        func_020e9684(*(void **)(renderer + QUAD_RENDERER_POLYGON_GROUP));
        if (*(void **)(renderer + QUAD_RENDERER_POLYGON_GROUP) != NULL) {
            func_0210c5dc(*(void **)(renderer + QUAD_RENDERER_POLYGON_GROUP));
            *(void **)(renderer + QUAD_RENDERER_POLYGON_GROUP) = NULL;
        }
    }
    func_020e9620(renderer);
    if (renderer != NULL) {
        func_0210c5dc(renderer);
    }
}

void func_020e97ec(u8 *childGroup) {
    /* Unlink every child record, then release the array and its owning group. */
    u8 *group = childGroup;
    s32 childIndex;
    s32 childCount = *(s32 *)(group + QUAD_CHILD_GROUP_COUNT);
    if (*(void **)(group + QUAD_CHILD_GROUP_RECORDS) != NULL) {
        for (childIndex = 0; childIndex < childCount; childIndex++) {
            func_020e9714(*(u8 **)(group + QUAD_CHILD_GROUP_RECORDS) + childIndex * QUAD_CHILD_RECORD_SIZE);
        }
        if (*(void **)(group + QUAD_CHILD_GROUP_RECORDS) != NULL) {
            func_0210c5dc(*(void **)(group + QUAD_CHILD_GROUP_RECORDS));
            *(void **)(group + QUAD_CHILD_GROUP_RECORDS) = NULL;
        }
    }
    func_020e96e0(group);
    if (group != NULL) {
        func_0210c5dc(group);
    }
}

extern u8 *data_02162880;
extern u8 data_02170248[];
extern const s16 gSinCosTable[];
extern void func_02001134(void *, void *);
extern void func_02002bf4(void *);
extern void func_020029ec(s32, s32);
extern void func_02002028(s32);
extern s32 func_02001ff4(void);
/* Draw visible textured billboard quads and track whether each emitted polygons. */
void func_020e9860(void) {
    s32 billboardMatrix[12];
    s32 inverseScaleX;
    u8 *renderer = data_02162880;
    u32 polygonCountBefore;
    u8 *material;
    u8 *polygonGroup = NULL;

    func_02001134(data_02170248, billboardMatrix);

    while ((polygonGroup = (polygonGroup == NULL ? *(u8 **)(renderer + 0x14) : *(u8 **)(polygonGroup + *(u16 *)(renderer + 0x1e) + 4))) != NULL) {
        if (*(u16 *)(polygonGroup + 0x18) == 0) {
            continue;
        }

        *(volatile u32 *)QUAD_GX_POLYGON_ATTR = *(u32 *)(polygonGroup + 0xc);
        *(volatile u32 *)QUAD_GX_BEGIN = 1;
        material = NULL;

        while ((material = (material == NULL ? *(u8 **)(polygonGroup + 0x10) : *(u8 **)(material + *(u16 *)(polygonGroup + 0x1a) + 4))) != NULL) {
            u8 *quad;
            if (*(u16 *)(material + 0x28) == 0) {
                continue;
            }

            quad = NULL;
            *(volatile u32 *)QUAD_GX_TEXIMAGE_PARAM = *(u32 *)(material + 0x14);
            *(volatile u32 *)QUAD_GX_TEXPLTT_BASE = *(u32 *)(material + 0x18);
            if (*(u16 **)(material + 0x10) != NULL) {
                *(volatile u32 *)QUAD_GX_COLOR = **(u16 **)(material + 0x10);
            } else {
                *(volatile u32 *)QUAD_GX_COLOR = 0x7fff;
            }

            while ((quad = (quad != NULL ? *(u8 **)(quad + *(u16 *)(material + 0x2a) + 4) : *(u8 **)(material + 0x20))) != NULL) {
                if (*(u8 *)(quad + 0x5a) & 1) {
                    u32 polygonCountAfter;
                    while (*(volatile u32 *)QUAD_GX_STATUS & QUAD_GX_BUSY) {}
                    polygonCountBefore = *(volatile u16 *)QUAD_GX_POLYGON_COUNT;
                    *(volatile u32 *)QUAD_GX_MTX_PUSH = 0;
                    billboardMatrix[9] = *(s32 *)(quad + 0xc);
                    billboardMatrix[10] = *(s32 *)(quad + 0x10);
                    billboardMatrix[11] = *(s32 *)(quad + 0x14);
                    func_02002bf4(billboardMatrix);
                    if (*(u16 *)(quad + 0x58) != 0) {
                        s32 sinCosIndex = (*(u16 *)(quad + 0x58) >> 4) << 1;
                        func_020029ec(gSinCosTable[sinCosIndex], gSinCosTable[sinCosIndex + 1]);
                    }
                    if (*(u16 *)(quad + 0x54) == 0) {
                        *(volatile u32 *)QUAD_GX_MTX_SCALE = *(u32 *)(quad + 0x18);
                        *(volatile u32 *)QUAD_GX_MTX_SCALE = *(u32 *)(quad + 0x1c);
                        *(volatile u32 *)QUAD_GX_MTX_SCALE = QUAD_FX_ONE;
                        *(volatile u32 *)QUAD_GX_TEXCOORD = *(u32 *)(quad + 0x20);
                        *(volatile u32 *)QUAD_GX_VTX_16 = *(u32 *)(quad + 0x24);
                        *(volatile u32 *)QUAD_GX_TEXCOORD = *(u32 *)(quad + 0x28);
                        *(volatile u32 *)QUAD_GX_VTX_16 = *(u32 *)(quad + 0x2c);
                        *(volatile u32 *)QUAD_GX_TEXCOORD = *(u32 *)(quad + 0x30);
                        *(volatile u32 *)QUAD_GX_VTX_16 = *(u32 *)(quad + 0x34);
                        *(volatile u32 *)QUAD_GX_TEXCOORD = *(u32 *)(quad + 0x38);
                        *(volatile u32 *)QUAD_GX_VTX_16 = *(u32 *)(quad + 0x3c);
                        *(volatile u32 *)QUAD_GX_MTX_POP = 1;
                        while (*(volatile u32 *)QUAD_GX_STATUS & QUAD_GX_BUSY) {}
                        polygonCountAfter = *(volatile u16 *)QUAD_GX_POLYGON_COUNT;
                    } else {
                        s32 inverseScaleY;
                        u8 *childQuad;
                        func_02002028(*(s32 *)(quad + 0x18));
                        *(volatile u32 *)QUAD_GX_MTX_SCALE = *(u32 *)(quad + 0x18);
                        *(volatile u32 *)QUAD_GX_MTX_SCALE = *(u32 *)(quad + 0x1c);
                        *(volatile u32 *)QUAD_GX_MTX_SCALE = QUAD_FX_ONE;
                        inverseScaleX = func_02001ff4();
                        func_02002028(*(s32 *)(quad + 0x1c));
                        *(volatile u32 *)QUAD_GX_TEXCOORD = *(u32 *)(quad + 0x20);
                        *(volatile u32 *)QUAD_GX_VTX_16 = *(u32 *)(quad + 0x24);
                        *(volatile u32 *)QUAD_GX_TEXCOORD = *(u32 *)(quad + 0x28);
                        *(volatile u32 *)QUAD_GX_VTX_16 = *(u32 *)(quad + 0x2c);
                        *(volatile u32 *)QUAD_GX_TEXCOORD = *(u32 *)(quad + 0x30);
                        *(volatile u32 *)QUAD_GX_VTX_16 = *(u32 *)(quad + 0x34);
                        *(volatile u32 *)QUAD_GX_TEXCOORD = *(u32 *)(quad + 0x38);
                        *(volatile u32 *)QUAD_GX_VTX_16 = *(u32 *)(quad + 0x3c);
                        inverseScaleY = func_02001ff4();
                        *(volatile u32 *)QUAD_GX_MTX_SCALE = inverseScaleX;
                        *(volatile u32 *)QUAD_GX_MTX_SCALE = inverseScaleY;
                        *(volatile u32 *)QUAD_GX_MTX_SCALE = QUAD_FX_ONE;
                        while (*(volatile u32 *)QUAD_GX_STATUS & QUAD_GX_BUSY) {}
                        polygonCountAfter = *(volatile u16 *)QUAD_GX_POLYGON_COUNT;
                        childQuad = *(u8 **)(quad + 0x4c);
                        while (childQuad != NULL) {
                            *(volatile u32 *)QUAD_GX_MTX_PUSH = 0;
                            *(volatile u32 *)QUAD_GX_TEXIMAGE_PARAM = *(u32 *)(childQuad + 0x4c);
                            *(volatile u32 *)QUAD_GX_TEXPLTT_BASE = *(u32 *)(childQuad + 0x50);
                            *(volatile u32 *)QUAD_GX_MTX_TRANSLATE = *(u32 *)(childQuad + 0xc);
                            *(volatile u32 *)QUAD_GX_MTX_TRANSLATE = *(u32 *)(childQuad + 0x10);
                            *(volatile u32 *)QUAD_GX_MTX_TRANSLATE = *(u32 *)(childQuad + 0x14);
                            *(volatile u32 *)QUAD_GX_MTX_SCALE = *(u32 *)(childQuad + 0x18);
                            *(volatile u32 *)QUAD_GX_MTX_SCALE = *(u32 *)(childQuad + 0x1c);
                            *(volatile u32 *)QUAD_GX_MTX_SCALE = QUAD_FX_ONE;
                            *(volatile u32 *)QUAD_GX_TEXCOORD = *(u32 *)(childQuad + 0x20);
                            *(volatile u32 *)QUAD_GX_VTX_16 = *(u32 *)(childQuad + 0x24);
                            *(volatile u32 *)QUAD_GX_TEXCOORD = *(u32 *)(childQuad + 0x28);
                            *(volatile u32 *)QUAD_GX_VTX_16 = *(u32 *)(childQuad + 0x2c);
                            *(volatile u32 *)QUAD_GX_TEXCOORD = *(u32 *)(childQuad + 0x30);
                            *(volatile u32 *)QUAD_GX_VTX_16 = *(u32 *)(childQuad + 0x34);
                            *(volatile u32 *)QUAD_GX_TEXCOORD = *(u32 *)(childQuad + 0x38);
                            *(volatile u32 *)QUAD_GX_VTX_16 = *(u32 *)(childQuad + 0x3c);
                            *(volatile u32 *)QUAD_GX_MTX_POP = 1;
                            childQuad = *(u8 **)(childQuad + 4);
                        }
                        *(volatile u32 *)QUAD_GX_TEXIMAGE_PARAM = *(u32 *)(material + 0x14);
                        *(volatile u32 *)QUAD_GX_TEXPLTT_BASE = *(u32 *)(material + 0x18);
                        *(volatile u32 *)QUAD_GX_MTX_POP = 1;
                    }
                    if ((s32)polygonCountBefore < (s32)polygonCountAfter) {
                        *(u8 *)(quad + 0x5a) |= 2;
                    } else {
                        *(u8 *)(quad + 0x5a) &= 0xfd;
                    }
                } else {
                    *(u8 *)(quad + 0x5a) &= 0xfd;
                }
            }
        }
        *(volatile u32 *)QUAD_GX_END = 0;
    }
}

/* Allocate fog state and build a 32-entry density ramp in packed words. */
void func_020e9c90(void) {
    u16 densityWord;
    data_02160a7c = (u8 *)func_0210c594(BATTLE_FOG_STATE_BYTES, data_02155c3c);
    *(u32 *)(data_02160a7c + BATTLE_FOG_FLAGS) = 0;
    *(u16 *)(data_02160a7c + BATTLE_FOG_RESET_VALUE) = 0;
    *(u8 *)(data_02160a7c + BATTLE_FOG_TABLE_INDEX) = 0;
    for (densityWord = 0; densityWord < BATTLE_FOG_DENSITY_WORDS; densityWord++) {
        *(u32 *)(data_02160a7c + BATTLE_FOG_DENSITY_TABLE + densityWord * 4) =
            (densityWord * 16) | ((densityWord * 16 + 4) << 8) | ((densityWord * 16 + 8) << 16) | ((densityWord * 16 + 12) << 24);
    }
}

extern void func_0210d9e4(void *);
extern void func_02002ee8(s32, u32, u32, u16);
extern void func_02002f9c(void *);
void func_020e9dc0(void);
void func_020e9e0c(void);
/* Register the battle fog pulse update at the supplied callback priority. */
void func_020e9d0c(void *priority) {
    if (data_02160a7c == NULL) {
        return;
    }
    *(void **)(data_02160a7c + SCENE_CALLBACK_FUNCTION) = (void *)func_020e9e0c;
    *(void **)(data_02160a7c + SCENE_CALLBACK_PRIORITY) = priority;
    func_0210d9e4(data_02160a7c);
}

/* Remove the battle fog update task from the active frame queue, if allocated. */
void func_020e9d44(void) {
    void *fogTask = data_02160a7c;
    if (fogTask != NULL) {
        func_0210da14(fogTask);
    }
}

/* Toggle command-selection fog and refresh its density table when enabled. */
void func_020e9d64(s32 enabled) {
    u8 *fogState = data_02160a7c;
    if (enabled == 1) {
        func_02002ee8(1, 0, 2, BATTLE_COMMAND_FOG_OFFSET);
        func_020e9dc0();
        *(u32 *)(fogState + BATTLE_COMMAND_FOG_FLAGS) |= BATTLE_COMMAND_FOG_ENABLED;
    } else {
        func_02002ee8(0, 0, 2, BATTLE_COMMAND_FOG_OFFSET);
        *(u32 *)(fogState + BATTLE_COMMAND_FOG_FLAGS) &= ~BATTLE_COMMAND_FOG_ENABLED;
    }
}

/* Upload the current animated density ramp and opaque white fog color when enabled. */
void func_020e9dc0(void) {
    u8 *fogState = data_02160a7c;
    if ((*(u32 *)(fogState + BATTLE_FOG_FLAGS) & BATTLE_FOG_ENABLED) == 0) {
        return;
    }
    *(volatile u32 *)QUAD_GX_FOG_COLOR = BATTLE_FOG_COLOR;
    func_02002f9c((u32 *)(fogState + BATTLE_FOG_DENSITY_TABLE) + *(s8 *)(fogState + BATTLE_FOG_TABLE_INDEX) / 2);
}

void func_020e9e0c(void) {
    /* Pulse the fog-table index between zero and fifteen while fog is enabled. */
    u8 *fogState = data_02160a7c;
    if (fogState == NULL) {
        return;
    }
    if (*(u32 *)(fogState + BATTLE_FOG_FLAGS) & BATTLE_FOG_ENABLED) {
        u32 descending = *(u32 *)(fogState + BATTLE_FOG_FLAGS) & BATTLE_FOG_DESCENDING;
        if (descending == 0) {
            *(volatile s8 *)(fogState + BATTLE_FOG_TABLE_INDEX) += 1;
            if (*(volatile s8 *)(fogState + BATTLE_FOG_TABLE_INDEX) > BATTLE_FOG_MAX_INDEX) {
                *(volatile s8 *)(fogState + BATTLE_FOG_TABLE_INDEX) = BATTLE_FOG_MAX_INDEX;
                *(u32 *)(fogState + BATTLE_FOG_FLAGS) |= BATTLE_FOG_DESCENDING;
            }
        } else if (descending != 0) {
            *(volatile s8 *)(fogState + BATTLE_FOG_TABLE_INDEX) -= 1;
            if (*(volatile s8 *)(fogState + BATTLE_FOG_TABLE_INDEX) < 0) {
                *(volatile s8 *)(fogState + BATTLE_FOG_TABLE_INDEX) = 0;
                *(u32 *)(fogState + BATTLE_FOG_FLAGS) &= ~BATTLE_FOG_DESCENDING;
            }
        }
    } else {
        *(u16 *)(fogState + BATTLE_FOG_RESET_VALUE) = 0;
        *(u32 *)(fogState + BATTLE_FOG_FLAGS) &= ~BATTLE_FOG_DESCENDING;
    }
}

/* Allocate the field sprite manager, initialize both intrusive lists, and register its draw tasks. */
void func_020e9eb0(void) {
    if (data_02160a80 != NULL) {
        return;
    }
    data_02160a80 = (u8 *)func_0210c594(FIELD_SPRITE_MANAGER_BYTES, data_02155c3c);
    func_021167ac(data_02160a80 + FIELD_SPRITE_MANAGER_SPRITES, FIELD_SPRITE_LIST_LINK);
    func_021167ac(data_02160a80 + FIELD_SPRITE_MANAGER_INSTANCE_LOOKUP, FIELD_SPRITE_LOOKUP_LINK);
    *(void **)(data_02160a80 + FIELD_SPRITE_MANAGER_UPDATE_TASK) = (void *)func_020ea64c;
    *(u32 *)(data_02160a80 + FIELD_SPRITE_UPDATE_PRIORITY) = FIELD_SPRITE_TASK_PRIORITY;
    func_0210db70(data_02160a80 + FIELD_SPRITE_MANAGER_UPDATE_TASK);
    *(void **)(data_02160a80 + FIELD_SPRITE_MANAGER_SECONDARY_TASK) = (void *)func_020ea64c;
    *(u32 *)(data_02160a80 + FIELD_SPRITE_SECONDARY_PRIORITY) = FIELD_SPRITE_TASK_PRIORITY;
    func_0210dbd0(data_02160a80 + FIELD_SPRITE_MANAGER_SECONDARY_TASK);
}

/* Destroy all managed field sprites, unregister both callbacks, and free the sprite manager. */
void func_020e9f44(void) {
    if (data_02160a80 == NULL) {
        return;
    }
    while (*(void **)(data_02160a80 + FIELD_SPRITE_MANAGER_INSTANCE_LOOKUP) != NULL) {
        linked_list_remove(data_02160a80 + FIELD_SPRITE_MANAGER_INSTANCE_LOOKUP, *(void **)(data_02160a80 + FIELD_SPRITE_MANAGER_INSTANCE_LOOKUP));
    }
    while (*(void **)(data_02160a80 + FIELD_SPRITE_MANAGER_SPRITES) != NULL) {
        void **sprite = *(void ***)(data_02160a80 + FIELD_SPRITE_MANAGER_SPRITES);
        linked_list_remove(data_02160a80 + FIELD_SPRITE_MANAGER_SPRITES, sprite);
        func_020ea164(sprite);
    }
    func_0210dba0(data_02160a80 + FIELD_SPRITE_MANAGER_UPDATE_TASK);
    func_0210dbe8(data_02160a80 + FIELD_SPRITE_MANAGER_SECONDARY_TASK);
    if (data_02160a80 != NULL) {
        func_0210c5dc(data_02160a80);
        data_02160a80 = NULL;
    }
}

extern void *func_020ea100(void);
extern void func_020ea188(void *, u32, s32);
extern void func_020ea5d4(void *, s32);
/* Create a world or field sprite and register its optional instance lookup link. */
u8 *func_020e9fe8(u32 resourceId, u32 instanceId) {
    u8 *sprite;
    if (resourceId > 0x1b58 && resourceId < 0x1b5c) {
        sprite = func_020ea100();
        func_020ea188(sprite, resourceId, 0);
    } else if (resourceId > 0x1770 && resourceId < 0x1786) {
        sprite = func_020ea100();
        func_020ea188(sprite, resourceId, 1);
    } else {
        return NULL;
    }
    *(u32 *)(sprite + 0x4) = resourceId;
    *(u32 *)(sprite + 0x8) = instanceId;
    func_020ea5d4(sprite, 0);
    func_021167f0(data_02160a80 + 0x3c, sprite);
    if (instanceId > 0xbb8 && instanceId < 0xfa0) {
        func_021167f0(data_02160a80 + 0x48, sprite);
    }
    return sprite;
}

/* Find a field sprite by instance ID, returning NULL if the manager is absent. */
u32 *func_020ea0b8(s32 instanceId) {
    u8 *manager = data_02160a80;
    u32 *sprite;
    if (manager == NULL) {
        return NULL;
    }
    sprite = *(u32 **)(manager + FIELD_SPRITE_MANAGER_INSTANCE_LOOKUP);
    while (sprite != NULL) {
        if (*(s32 *)((u8 *)sprite + FIELD_SPRITE_INSTANCE_ID) == instanceId) {
            return sprite;
        }
        sprite = *(u32 **)((u8 *)sprite + FIELD_SPRITE_LOOKUP_NEXT);
    }
    return NULL;
}

extern void *func_0210853c(void);
extern void func_021091b4(void *);
void *func_020ea100(void) {
    /* Allocate a visible, opaque field sprite with unit scale and a new animation object. */
    FieldSprite *sprite = (FieldSprite *)func_0210c594(FIELD_SPRITE_BYTES, data_02155c3c);
    sprite->frameParts = 0;
    sprite->animationPaused = 0;
    sprite->drawFlags = FIELD_SPRITE_VISIBLE;
    sprite->x = 0;
    sprite->y = 0;
    sprite->z = 0;
    sprite->scaleX = QUAD_FX_ONE;
    sprite->scaleY = QUAD_FX_ONE;
    sprite->alpha = FIELD_SPRITE_OPAQUE;
    sprite->animation = func_0210853c();
    func_021091b4(sprite->animation);
    return sprite;
}

/* Destroy the wrapped sprite and free its owning wrapper. */
void func_020ea164(void **spriteWrapper) {
    func_02108594(*spriteWrapper);
    if (spriteWrapper != NULL) {
        func_0210c5dc(spriteWrapper);
    }
}
