/* 38 functions from 0x021078D0 to 0x021088CC (main), found by ds-decomp. */
#include "common.h"
#include "sprite_draw.h"
typedef struct { s32 x, y, z; } Vec_02108258;
extern void func_02002274(void *, void *);
static inline void setvec_02108258(Vec_02108258 *v, Vec_02108258 *w, s32 z, s32 x) { v->x=x; v->z=z; func_02002274(v,w); }
extern char data_021559b0[], data_021559b8[];
extern u8 data_02161198[], data_021612c8[], data_02161230[];
extern u32 data_02162834[];
typedef struct { unsigned char bit0:1; unsigned char flip:1; unsigned char visible:1; unsigned char rest:5; } RenderFlags;

extern void func_021190bc(void *, void *);
extern void func_021190d4(void *, void *);
extern s32 func_021083d8(void *, u32, u32, u32, u32);
extern void *func_02117630(void *, s32);
extern void *func_0210c518(u32, u32);
extern void func_02008e68(s32, void *, u32);
extern void func_021086f8(u8 *);
extern void func_02119000(void *, void *, void *);
extern void func_02108680(void *, s32, s32);
extern u32 data_02155c3c;
extern void *func_0210c594(u32, u32);
extern void func_0210c5dc(void *);
extern u32 data_02162860;
extern s16 gSinCosTable[];

static inline s16 FX_SinIdx(s32 idx) {
    return gSinCosTable[(idx >> 4) * 2];
}

static inline s16 FX_CosIdx(s32 idx) {
    return gSinCosTable[(idx >> 4) * 2 + 1];
}

static inline s32 FX_Mul12(s32 a, s32 b) {
    return (s32)(((s64)a * b + 0x800) >> 12);
}

extern void func_02107d84(u32, u32, u32, u32);
extern void func_02107e4c(void *);
extern void func_02002128(void *, void *, void *);
extern void func_02002274(void *, void *);
extern u32 data_02155984;
extern void func_02008f74(void *, s32, u32);
extern void func_02107cf4(void);
extern u8 data_0215599c[];
extern u8 data_02155988[];
extern u8 data_0216242c[];
extern u8 data_02162360[];
extern void func_0210dae0(void *);
extern void func_0210db40(void *);

extern void func_021254a8(void);
extern u8 data_02161088[28];
extern void func_02118178(void *, s32);
extern u8 data_021610a4[28];
extern void func_0211809c(void *, s32, s32);
extern void func_02119d48(void *);
extern void func_02119c80(void *);
extern void func_02119d38(void *, void *);
extern void func_02107860(void);

extern u32 data_02155984;
extern s32 func_02108258(u32);

#pragma push
#pragma optimization_level 4

#pragma pop
extern void func_0210c35c(void *, u32, u32, u32);
extern void func_0210a76c(void *);
extern void func_0210aa14(void *);

/* Transition the active camera's bob amplitude and set its phase speed. */
void func_0210829c(u32 targetAmplitude, u32 phaseSpeed, u32 durationTicks) {
    u8 *camera = (u8 *)data_02155984;
    func_0210c35c(camera + CAMERA_VIEW_BOB, *(u32 *)(camera + CAMERA_VIEW_BOB), targetAmplitude, durationTicks);
    *(u32 *)((u8 *)data_02155984 + CAMERA_VIEW_BOB_SPEED) = phaseSpeed;
}

extern u8 data_0215599c[];
extern u8 data_02155988[];
extern u8 data_0216242c[];
extern u8 data_02162360[];
extern void func_0210dae0(void *);
extern void func_0210db40(void *);
void *func_021082d0(void) {
    u8 *p = (u8 *)data_02155984;
    if (p != NULL) {
        return p + 0x14;
    }
    return NULL;
}

extern u32 data_02162860;
extern void func_02107d84(u32, u32, u32, u32);
extern void func_02107e4c(void *);
extern void func_02002128(void *, void *, void *);
extern void func_02002274(void *, void *);
void *func_021082ec(void) {
    u8 *p = (u8 *)data_02155984;
    if (p != NULL) {
        return p + 0x20;
    }
    return NULL;
}

/* Reset sprite draw parameters to the default position, unit scale, and full opacity. */
void func_02108308(u8 *parameters) {
    *(u16 *)(parameters + 0) = 0;
    *(u16 *)(parameters + SPRITE_DRAW_ANGLE - SPRITE_DRAW_PARAMETERS) = 0;
    *(u32 *)(parameters + SPRITE_DRAW_FIELD_60 - SPRITE_DRAW_PARAMETERS) = SPRITE_DRAW_UNIT_SCALE;
    *(u32 *)(parameters + SPRITE_DRAW_X - SPRITE_DRAW_PARAMETERS) = SPRITE_DRAW_DEFAULT_POSITION;
    *(u32 *)(parameters + SPRITE_DRAW_Y - SPRITE_DRAW_PARAMETERS) = SPRITE_DRAW_DEFAULT_POSITION;
    *(u32 *)(parameters + SPRITE_DRAW_Z - SPRITE_DRAW_PARAMETERS) = 0;
    parameters[SPRITE_DRAW_FLAGS - SPRITE_DRAW_PARAMETERS] &= ~SPRITE_DRAW_FLAG_0;
    parameters[SPRITE_DRAW_FLAGS - SPRITE_DRAW_PARAMETERS] &= ~SPRITE_DRAW_FLIP;
    parameters[SPRITE_DRAW_FLAGS - SPRITE_DRAW_PARAMETERS] |= SPRITE_DRAW_VISIBLE;
    *(u16 *)(parameters + 0x16) = 0;
    parameters[SPRITE_DRAW_ALPHA - SPRITE_DRAW_PARAMETERS] = SPRITE_DRAW_OPAQUE_ALPHA;
}

void *func_0210835c(void) {
    return func_0210c594(0x18, data_02155c3c);
}

/* Release a sprite's graphics, palette, bank files, and resource bundle. */
void func_02108378(void **resourceBundle) {
    if (resourceBundle == NULL) {
        return;
    }
    func_0210a76c(((SpriteResources *)resourceBundle)->characterImage);
    func_0210aa14(((SpriteResources *)resourceBundle)->palette);
    if (((SpriteResources *)resourceBundle)->cellFile != NULL) {
        func_0210c5dc(((SpriteResources *)resourceBundle)->cellFile);
        ((SpriteResources *)resourceBundle)->cellFile = NULL;
    }
    if (((SpriteResources *)resourceBundle)->animationFile != NULL) {
        func_0210c5dc(((SpriteResources *)resourceBundle)->animationFile);
        ((SpriteResources *)resourceBundle)->animationFile = NULL;
    }
    if (resourceBundle != NULL) {
        func_0210c5dc(resourceBundle);
    }
}

extern void func_02005e80(char *,const char *,...);
extern void *func_0210abb8(void *,char *,void *);
extern void *func_0210ac2c(void *,char *,void *);
extern void func_02108ffc(void);
extern void *func_0210a4cc(void);
extern s32 func_0210a4fc(void *,u32,u32);
extern void *func_0210a6d8(u32);
extern void *func_0210a7b4(void);
extern s32 func_0210a7e4(void *,u32,u32);
extern void *func_0210a984(u32);
s32 func_021083d8(void *resource, u32 cellBaseName, u32 imageBaseName, u32 paletteBaseName, u32 vramType) {
    /* Load sprite cell/animation banks and acquire their graphics and palette resources. */
    u8 *sprite = resource;
    char path[256];
    u32 fileSize;
    void *upload;
    func_02005e80(path, data_021559b0, cellBaseName);
    *(void **)(sprite + 0) = func_0210abb8(sprite + 4, path, &fileSize);
    if (!*(void **)(sprite + 0)) return 0;
    func_02108ffc();
    func_02005e80(path, data_021559b8, cellBaseName);
    *(void **)(sprite + 8) = func_0210ac2c(sprite + 12, path, &fileSize);
    if (!*(void **)(sprite + 8)) return 0;
    func_02108ffc();
    if (vramType) {
        upload = CharacterImage_Create();
        if (!func_0210a4fc(upload, imageBaseName, vramType)) {
            if (upload) func_0210c5dc(upload);
            return 0;
        }
    } else {
        upload = func_0210a6d8(imageBaseName);
        if (!upload) return 0;
    }
    *(void **)(sprite + 0x10) = upload;
    func_02108ffc();
    if (vramType) {
        upload = func_0210a7b4();
        if (!func_0210a7e4(upload, paletteBaseName, vramType)) {
            if (upload) func_0210c5dc(upload);
            return 0;
        }
    } else {
        upload = func_0210a984(paletteBaseName);
        if (!upload) return 0;
    }
    *(void **)(sprite + 0x14) = upload;
    return 1;
}

/* Allocate a cleared sprite with default draw parameters and its rendering callback. */
void *func_0210853c(void) {
    u8 *sprite = (u8 *)func_0210c518(SPRITE_DRAW_OBJECT_BYTES, data_02155c3c);
    func_02008e68(0, sprite, SPRITE_DRAW_OBJECT_BYTES);
    *(u32 *)(sprite + SPRITE_DRAW_RESOURCE) = 0;
    *(u32 *)(sprite + SPRITE_DRAW_RENDERER_INDEX) = 0;
    *(void **)(sprite + SPRITE_DRAW_CALLBACK) = (void *)func_021086f8;
    func_02108308(sprite + SPRITE_DRAW_PARAMETERS);
    return sprite;
}

/* Free a sprite and its resources when the sprite owns them. */
void func_02108594(u8 *sprite) {
    if (sprite == NULL) {
        return;
    }
    if (sprite[SPRITE_DRAW_OWNS_RESOURCE] != 0) {
        func_02108378(*(void ***)(sprite + SPRITE_DRAW_RESOURCE));
    }
    if (sprite != NULL) {
        func_0210c5dc(sprite);
    }
}

s32 func_021085c8(u8 *sprite) {
    /* Initialize the cell animation from the resource bundle and start sequence zero. */
    SpriteResources *resources;
    void *sequence;
    func_02117630((*(SpriteResources **)(sprite + SPRITE_DRAW_RESOURCE))->animationBank, 0);
    resources = *(SpriteResources **)(sprite + SPRITE_DRAW_RESOURCE);
    sequence = func_02117630(resources->animationBank, 0);
    func_02119000(sprite, sequence, resources->cellBank);
    func_02108680(sprite, 0, 1);
    return 1;
}

s32 func_02108620(u8 *sprite, u32 cellBaseName, u32 imageBaseName, u32 paletteBaseName, u32 vramType) {
    /* Load owned sprite resources and initialize the first animation. */
    *(u32 *)(sprite + SPRITE_DRAW_RENDERER_INDEX) = vramType;
    *(void **)(sprite + SPRITE_DRAW_RESOURCE) = func_0210835c();
    if (func_021083d8(*(void **)(sprite + SPRITE_DRAW_RESOURCE), cellBaseName, imageBaseName, paletteBaseName, vramType) == 0) {
        return 0;
    }
    sprite[SPRITE_DRAW_OWNS_RESOURCE] = 1;
    return func_021085c8(sprite);
}

/* Select a sprite animation sequence, optionally restarting its controller. */
void func_02108680(void *sprite, s32 sequenceIndex, s32 restart) {
    u8 *spriteBytes = (u8 *)sprite;
    u16 *sequence = (u16 *)func_02117630(*(void **)(*(u8 **)(spriteBytes + SPRITE_DRAW_RESOURCE) + 0xc), sequenceIndex);
    if (restart != 0) {
        func_021190bc(spriteBytes, sequence);
    } else {
        func_021190d4(spriteBytes, sequence);
    }
    *(u32 *)(spriteBytes + 0xc) = 1;
    *(u16 *)(spriteBytes + SPRITE_DRAW_PARAMETERS) = sequenceIndex;
    *(u16 *)(spriteBytes + 0x72) = sequence[0];
}

extern void *func_02117630(void *, s32);
extern void *func_0210c518(u32, u32);
extern void func_02008e68(s32, void *, u32);
extern void func_021086f8(u8 *);
extern void func_02119000(void *, void *, void *);
extern void func_02108680(void *, s32, s32);
/* Return the cell index stored in the sequence's starting frame. */
u16 func_021086d4(u8 *sprite, s32 sequenceIndex) {
    u8 *sequence = (u8 *)func_02117630((*(SpriteResources **)(sprite + SPRITE_DRAW_RESOURCE))->animationBank, sequenceIndex);
    u16 startFrame = *(u16 *)(sequence + 2);
    return **(u16 **)(*(u8 **)(sequence + 0xc) + (startFrame << 3));
}

extern void func_02107aec(void);
extern void func_0211ad90(void (*)(void));
extern void func_0211a4d4(void *,void *,void *);
extern void func_02119da4(void *);
extern void func_02119f1c(void);
extern void func_0211a178(s32,s32,s32);
extern void func_0211a3ac(s32,s32);
extern void func_0211a26c(s32,s32,s32);
extern void func_02119eb8(void *);
extern void func_0211a128(void);
extern void func_02119e4c(void);
extern void func_02119110(void *,u32);
extern void func_0211ada0(void);
/* Draw a visible sprite with alpha, translation, rotation and optional horizontal flip. */
void func_021086f8(u8 *sprite) {
    void *renderer;
    s32 restoreFlipCallback=0,cullMode=2;
    u8 alpha;
    s32 scaleX;
    switch(*(u32 *)(sprite+SPRITE_DRAW_RENDERER_INDEX)) {
    case 0: renderer=data_021612c8; break;
    case 1: renderer=data_02161230; break;
    case 2: renderer=data_02161198; break;
}
    alpha=sprite[SPRITE_DRAW_ALPHA];
    if(!((RenderFlags *)(sprite+SPRITE_DRAW_FLAGS))->visible || !alpha) return;
    scaleX=SPRITE_DRAW_UNIT_SCALE;
    if(((RenderFlags *)(sprite+SPRITE_DRAW_FLAGS))->flip) {
    scaleX*=-1; cullMode=3; restoreFlipCallback=1;
    func_0211ad90(func_02107aec);
}
    REG_G3_POLYGON_ATTR=(alpha<<16)|(cullMode<<6);
    func_0211a4d4(renderer,*(void **)(*(u8 **)(sprite+SPRITE_DRAW_RESOURCE)+0x10),*(void **)(*(u8 **)(sprite+SPRITE_DRAW_RESOURCE)+0x14));
    func_02119da4(renderer);
    func_02119f1c();
    func_0211a178(*(s32 *)(sprite+SPRITE_DRAW_X),*(s32 *)(sprite+SPRITE_DRAW_Y),*(s32 *)(sprite+SPRITE_DRAW_Z));
    func_0211a3ac(FX_SinIdx(*(u16 *)(sprite+SPRITE_DRAW_ANGLE)),FX_CosIdx(*(u16 *)(sprite+SPRITE_DRAW_ANGLE)));
    func_0211a26c(scaleX,SPRITE_DRAW_UNIT_SCALE,SPRITE_DRAW_UNIT_SCALE);
    func_02119eb8(sprite);
    func_0211a128();
    func_02119e4c();
    func_02119110(sprite,*(u32 *)(sprite+SPRITE_DRAW_FIELD_60)<<data_02162834[0]);
    if(restoreFlipCallback) func_0211ada0();
}

/* Allocate a sprite with default draw parameters and an empty resource bundle. */
void *func_02108844(void) {
    u8 *sprite = (u8 *)func_0210c518(SPRITE_DRAW_OBJECT_BYTES, data_02155c3c);
    func_02008e68(0, sprite, SPRITE_DRAW_OBJECT_BYTES);
    *(u32 *)(sprite + SPRITE_DRAW_RESOURCE) = 0;
    *(u32 *)(sprite + SPRITE_DRAW_RENDERER_INDEX) = 0;
    *(u32 *)(sprite + SPRITE_DRAW_CALLBACK) = 0;
    func_02108308(sprite + SPRITE_DRAW_PARAMETERS);
    *(void **)(sprite + SPRITE_DRAW_RESOURCE) = func_0210835c();
    return sprite;
}

extern u32 data_02155c3c;
extern void *func_0210c594(u32, u32);
extern void func_02008f74(void *, s32, u32);
extern void func_02107cf4(void);
void *func_0210889c(u32 arg0) {
    return func_0210c594(arg0, data_02155c3c);
}

extern void func_0210c5dc(void *);
void func_021088b4(void *arg0) {
    if (arg0 != NULL) {
        func_0210c5dc(arg0);
    }
}

void func_021088c8(void) {
    while (1) {
    }
}

