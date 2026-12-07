#ifndef SPRITE_DRAW_H
#define SPRITE_DRAW_H
/* Byte offsets in the sprite object passed to the cell renderer. */
enum SpriteDrawLayout {
    SPRITE_DRAW_OBJECT_BYTES = 0x88,
    SPRITE_DRAW_PARAMETERS = 0x5c,
    SPRITE_DRAW_CALLBACK = 0x7c,
    SPRITE_DRAW_RESOURCE = 0x58,
    SPRITE_DRAW_ANGLE = 0x5e,
    SPRITE_DRAW_FIELD_60 = 0x60,
    SPRITE_DRAW_X = 0x64,
    SPRITE_DRAW_Y = 0x68,
    SPRITE_DRAW_Z = 0x6c,
    SPRITE_DRAW_FLAGS = 0x70,
    SPRITE_DRAW_ALPHA = 0x71,
    SPRITE_DRAW_OWNS_RESOURCE = 0x74,
    SPRITE_DRAW_RENDERER_INDEX = 0x78,
    SPRITE_DRAW_UNIT_SCALE = 0x1000
};
/* Cell animation SRT values begin at 0x3c; flags select scale, rotation and translation. */
enum CellDrawLayout {
    CELL_DRAW_CELL = 0x30,
    CELL_DRAW_TRANSFER_HANDLE = 0x38,
    CELL_DRAW_SCALE_X = 0x40, CELL_DRAW_SCALE_Y = 0x44,
    CELL_DRAW_TRANSLATE_X = 0x48, CELL_DRAW_TRANSLATE_Y = 0x4a,
    CELL_DRAW_ANGLE = 0x4c, CELL_DRAW_TRANSFORM_FLAGS = 0x4e,
    CELL_DRAW_APPLY_SCALE = 2, CELL_DRAW_APPLY_ROTATION = 4,
    CELL_DRAW_APPLY_TRANSLATION = 8,
    CELL_DRAW_ACTIVE_TRANSFER_HANDLE = 4
};
/* Renderer surface hooks receive the current 2D affine transform. */
typedef s32 (*CellVisibilityCallback)(s32 cellAddress, void *transform, void *surface);
typedef void (*CellOamCallback)(void *renderer, void *surface, s32 callbackArg1, s32 callbackArg2, void *transform);
enum CellOamHookLayout {
    CELL_SURFACE_AFTER_OAM_CALLBACK = 0x44,
    CELL_TRANSFORM_SCRATCH_X = 0x18, CELL_TRANSFORM_SCRATCH_Y = 0x1c
};
enum CellRendererHookLayout {
    CELL_RENDERER_CURRENT_SURFACE = 0x74,
    CELL_SURFACE_VISIBILITY_CALLBACK = 0x34,
    CELL_SURFACE_BEFORE_CELL_CALLBACK = 0x38,
    CELL_RENDERER_DRAW_ENABLED = 0x30,
    CELL_AFFINE_TRANSFORM_BYTES = 0x18,
    CELL_TRANSFORM_TRANSLATION_X = 0x10, CELL_TRANSFORM_TRANSLATION_Y = 0x14
};
/* Geometry commands reset when beginning a cell-renderer pass. */
enum CellRendererResetConstants {
    CELL_RENDERER_INVALID_MATRIX = 0xfffe,
    CELL_RENDERER_MATRIX_CACHE_BYTES = 0x10,
    CELL_RENDERER_STATE_CACHE_BYTES = 0x100,
    CELL_RENDERER_MATRIX_IDENTITY_REGISTER = 0x04000454,
    CELL_RENDERER_MATRIX_POP_REGISTER = 0x04000444
};
/* Cell hooks receive the renderer, surface, cell, and active affine transform. */
typedef void (*CellDrawCallback)(void *renderer, void *surface, s32 cellAddress, void *transform);
enum { CELL_SURFACE_AFTER_CELL_CALLBACK = 0x3c };
/* End-of-pass state tracked by the cell renderer. */
enum CellRendererEndLayout {
    CELL_RENDERER_DEPTH_STEP = 0x80,
    CELL_RENDERER_END_FLAGS = 0x7c,
    CELL_RENDERER_ACTIVE_SURFACE = 0x74,
    CELL_RENDERER_END_CLEAR_CACHE = 1,
    CELL_RENDERER_END_RELEASE_SURFACE = 2,
    CELL_RENDERER_GEOMETRY_POP_REGISTER = 0x04000448
};
/* Loaded cell/animation files and their associated graphics and palette handles. */
typedef struct SpriteResources {
    void *cellFile;
    void *cellBank;
    void *animationFile;
    void *animationBank;
    void *characterImage;
    void *palette;
} SpriteResources;
/* Base cell renderer initialization and hook slots. */
enum CellRendererInitLayout {
    CELL_RENDERER_BASE_BYTES = 0x48,
    CELL_RENDERER_INITIAL_MODE = 0x10,
    CELL_RENDERER_SUPPORTED_MODES = 0x14,
    CELL_RENDERER_BEFORE_CELL_HOOK = 0x18,
    CELL_RENDERER_AFTER_CELL_HOOK = 0x1c,
    CELL_RENDERER_BEFORE_OAM_HOOK = 0x20,
    CELL_RENDERER_AFTER_OAM_HOOK = 0x24
};
/* Defaults and flag bits in the sprite's embedded draw-parameter block. */
enum SpriteDrawDefaults {
    SPRITE_DRAW_DEFAULT_POSITION = 0x20000,
    SPRITE_DRAW_FLAG_0 = 1, SPRITE_DRAW_FLIP = 2,
    SPRITE_DRAW_VISIBLE = 4, SPRITE_DRAW_OPAQUE_ALPHA = 31
};
/* Shared render-pass state; fc is the current transform stack depth. */
typedef struct CellRendererState {
    u16 f0; /* Number of allocated matrix-cache entries. */
    u16 f2;
    u32 f4; /* Translation-only transform mode. */
    u32 f8; /* Active renderer address. */
    u32 fc; /* Transform stack depth. */
} CellRendererState;
  #endif
/* Actor sprite sources and four-byte animation group records. */
enum ActorSpriteSource {
    ACTOR_SPRITE_WORLD = 0, ACTOR_SPRITE_FIELD_OBJECT = 1,
    ACTOR_SPRITE_FIELD_PLAYER = 2
};
enum ActorSpriteGroupLayout {
    ACTOR_SPRITE_GROUP_MASK = 0, ACTOR_SPRITE_GROUP_FIRST = 2,
    ACTOR_SPRITE_GROUP_BYTES = 4, ACTOR_SPRITE_GROUPS = 0xc,
    SPRITE_CACHE_ANIMATION_GROUPS = 0x10
};
