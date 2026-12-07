/* 12 functions from 0x02066D84 to 0x02067744 (main), found by ds-decomp. */
#include "common.h"
#include "billboard_render.h"
typedef struct { u32 ids[6]; } IdList6_6713c;
typedef struct { u32 ids[18]; } IdList18_6713c;
extern const IdList6_6713c data_0213fc8c;
extern const IdList18_6713c data_0213fca4;
extern const u32 data_0213fc74;
extern u8 data_021477a0[];
extern void *func_02067354(void *,s32);
extern u8 data_02147f84[], data_02147fa0[];
extern u8 *func_02109c60(void *, u32 *);
extern void func_0210fe1c(void *,u32,void *,s32);
extern void *func_02013858(void *,const void *,u32);
extern void func_0210e9e8(void *,s32,u32,void *);
extern void func_0210ea6c(void *,s32,u32,void *);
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

#pragma opt_common_subs off
/* Load a particle texture group, or one texture selected directly by ID. */
void func_0206713c(s32 groupOrTextureId, s32 loadSingleTexture) {
    u8 textureIndex;
    if (loadSingleTexture == 0) {
        switch (groupOrTextureId) {
        case 1:
            func_02067354(data_021477a0, 101);
            break;
        case 8: {
            IdList6_6713c textureIds = data_0213fc8c;
            for (textureIndex = 0; textureIndex < 6; textureIndex++)
                func_02067294(data_021477a0 + textureIds.ids[textureIndex] * PARTICLE_TEXTURE_SPEC_SIZE, textureIds.ids[textureIndex]);
            break;
        }
        case 2: {
            IdList18_6713c textureIds = data_0213fca4;
            for (textureIndex = 0; textureIndex < 18; textureIndex++) {
                func_02067294(data_021477a0 + textureIds.ids[textureIndex] * PARTICLE_TEXTURE_SPEC_SIZE, textureIds.ids[textureIndex]);
                func_021091b4();
            }
            break;
        }
        case 18: {
            const u32 textureIds[1] = {74};
            func_02067294(data_021477a0 + textureIds[0] * PARTICLE_TEXTURE_SPEC_SIZE, textureIds[0]);
            break;
        }
        }
    } else func_02067294(data_021477a0 + groupOrTextureId * PARTICLE_TEXTURE_SPEC_SIZE, groupOrTextureId);
}
#pragma opt_common_subs reset
void *func_02067294(void *textureSpec, u32 textureId) {
    /* Load a particle texture and its palette, then register the texture by ID. */
    void *result;
    u8 *textureRecord;
    u8 *listNode;
    void *paletteName;

    textureRecord = func_0210c594(PARTICLE_TEXTURE_RECORD_SIZE, data_02155c3c);
    listNode = func_0210c594(PARTICLE_TEXTURE_NODE_SIZE, data_02155c3c);
    paletteName = *(void **)((u8 *)textureSpec + 4);
    if (paletteName == NULL) {
        result = func_0203be60(textureRecord, *(void **)textureSpec, *(void **)textureSpec);
    } else {
        result = func_0203be60(textureRecord, *(void **)textureSpec, paletteName);
    }
    if (result != NULL) {
        *(s32 *)(textureRecord + 0x10) = *(s32 *)((u8 *)textureSpec + 0x8);
        *(s32 *)(textureRecord + 0x14) = *(s32 *)((u8 *)textureSpec + 0xc);
        *(s32 *)(textureRecord + 0x18) = *(s32 *)((u8 *)textureSpec + 0x10);
        *(void **)listNode = textureRecord;
        *(u16 *)(listNode + 0x4) = textureId;
        func_021167f0(data_021600e8 + 0x3c, listNode);
    } else {
        if (textureRecord != NULL) {
            func_0210c5dc(textureRecord);
        }
        if (listNode != NULL) {
            func_0210c5dc(listNode);
        }
    }
    return result;
}

/* Upload particle textures and palettes from the packed archive into the texture list. */
void *func_02067354(void *textureSpecs,s32 textureCount) {
u32 archiveSize;
u8 skipHeader[PARTICLE_ARCHIVE_HEADER_SIZE], payloadHeader[PARTICLE_ARCHIVE_HEADER_SIZE];
u8 *archive;
s32 textureIndex;
u16 textureId=0;
u8 *cursor,*textureRecord,*listNode;
u32 *spec;
archive=func_02109c60(data_02147f84,&archiveSize);
func_0210fe1c(archive,archiveSize,data_02147fa0,1);
cursor=archive;
for(textureIndex=0;textureIndex<textureCount;textureIndex=(s16)(textureIndex+1)) {
textureRecord=func_0210c594(PARTICLE_TEXTURE_RECORD_SIZE,data_02155c3c);
listNode=func_0210c594(PARTICLE_TEXTURE_NODE_SIZE,data_02155c3c);
if(textureIndex!=0) {
func_02013858(skipHeader,cursor,PARTICLE_ARCHIVE_HEADER_SIZE);
cursor=cursor+PARTICLE_ARCHIVE_HEADER_SIZE+((*(s32 *)(skipHeader+PARTICLE_ARCHIVE_SIZE_OFFSET)+63)/64)*64;
}
func_02013858(payloadHeader,cursor,PARTICLE_ARCHIVE_HEADER_SIZE);
if(cursor+PARTICLE_ARCHIVE_HEADER_SIZE==0) return 0;
spec=(u32 *)((u8 *)textureSpecs+(u32)textureIndex*PARTICLE_TEXTURE_SPEC_SIZE);
func_0210e9e8(cursor+PARTICLE_ARCHIVE_HEADER_SIZE,*(s32 *)(payloadHeader+PARTICLE_ARCHIVE_SIZE_OFFSET),spec[0],textureRecord);
func_02013858(skipHeader,cursor,PARTICLE_ARCHIVE_HEADER_SIZE);
cursor=cursor+PARTICLE_ARCHIVE_HEADER_SIZE+((*(s32 *)(skipHeader+PARTICLE_ARCHIVE_SIZE_OFFSET)+63)/64)*64;
func_02013858(payloadHeader,cursor,PARTICLE_ARCHIVE_HEADER_SIZE);
if(spec[1]==0) {
if(cursor+PARTICLE_ARCHIVE_HEADER_SIZE==0) return 0;
func_0210ea6c(cursor+PARTICLE_ARCHIVE_HEADER_SIZE,*(s32 *)(payloadHeader+PARTICLE_ARCHIVE_SIZE_OFFSET),spec[0],textureRecord+8);
} else {
if(cursor+PARTICLE_ARCHIVE_HEADER_SIZE==0) return 0;
func_0210ea6c(cursor+PARTICLE_ARCHIVE_HEADER_SIZE,*(s32 *)(payloadHeader+PARTICLE_ARCHIVE_SIZE_OFFSET),spec[1],textureRecord+8);
}
*(u32 *)(textureRecord+16)=spec[2];
*(u32 *)(textureRecord+20)=spec[3];
*(u32 *)(textureRecord+24)=spec[4];
*(void **)listNode=textureRecord;
*(u16 *)(listNode+4)=textureId;
func_021167f0(data_021600e8+60,listNode);
textureId++;
}
if(archive) func_0210c5dc(archive);
}

/* Bind a particle texture and its palette by ID, then set the vertex color to white. */
void func_0206753c(u16 textureId) {
    u8 *particles;
    u8 *textureNode;

    particles = data_021600e8;
    if (particles == NULL) return;
    textureNode = *(u8 **)(particles + PARTICLE_TEXTURE_LIST);
    if (textureNode == NULL) return;
    for (;;) {
        if (*(u16 *)(textureNode + TEXTURE_RESOURCE_NODE_ID) == textureId) {
            u8 *texture = *(u8 **)textureNode;
            *(volatile u32 *)GX_TEXIMAGE_PARAM_ADDR = (*(u32 *)(texture + TEXTURE_RESOURCE_VRAM_OFFSET) >> 3) | (*(u32 *)(texture + TEXTURE_RESOURCE_FORMAT) << 26) |
                                          0x40000000 | (*(u32 *)(texture + TEXTURE_RESOURCE_WIDTH_SHIFT) << 20) |
                                          (*(u32 *)(texture + TEXTURE_RESOURCE_HEIGHT_SHIFT) << 23) | 0x20000000;
            *(volatile u32 *)GX_TEXPLTT_BASE_ADDR = *(u32 *)(texture + TEXTURE_PALETTE_VRAM_OFFSET) >> (4 - (*(u32 *)(texture + TEXTURE_RESOURCE_FORMAT) == 2));
            *(volatile u32 *)GX_COLOR_ADDR = BILLBOARD_COLOR_WHITE;
            return;
        }
        textureNode = *(u8 **)(textureNode + TEXTURE_RESOURCE_NODE_NEXT);
        if (textureNode == NULL) return;
    }
}

/* Allocate an effect, initialize its state, and create its empty particle list. */
void *func_020675e4(u8 effectId, u16 spawnGroup) {
    u8 *effect = func_0210c594(FX_EFFECT_BYTES, data_02155c3c);
    *(u32 *)(effect + 0x0) = 0;
    *(u32 *)(effect + 0x4) = 0;
    *(u32 *)(effect + 0x8) = 0;
    *(u32 *)(effect + 0xc) = 0;
    *(u32 *)(effect + 0x10) = 0;
    *(u32 *)(effect + 0x14) = 0;
    *(u8 *)(effect + FX_EFFECT_ID) = effectId;
    *(u16 *)(effect + FX_EFFECT_SPAWN_GROUP) = spawnGroup;
    *(u16 *)(effect + 0x1c) = 0;
    *(u16 *)(effect + FX_EFFECT_PARAMETER) = 0;
    *(u16 *)(effect + 0x26) = 0;
    *(u32 *)(effect + 0x2c) = 0;
    *(u16 *)(effect + 0x30) = 0;
    *(u16 *)(effect + 0x32) = 0;
    *(u16 *)(effect + 0x34) = 0;
    *(u16 *)(effect + 0x36) = 0;
    *(u8 *)(effect + FX_EFFECT_FLAGS) = 0;
    *(u32 *)(effect + 0x44) = 1;
    *(u32 *)(effect + 0x48) = 0;
    *(u32 *)(effect + FX_EFFECT_ATTACHMENT) = 0;
    func_021167ac(effect + FX_EFFECT_PARTICLES, FX_EFFECT_PARTICLE_LINK);
    return effect;
}

void func_02067674(void) {
    /* Allocate a zeroed child particle and initialize it to full opacity. */
    u8 *particle = func_0210c594(BILLBOARD_PARTICLE_BYTES, data_02155c3c);
    particle[BILLBOARD_PARTICLE_ALPHA] = BILLBOARD_PARTICLE_ALPHA_OPAQUE;
}

/* Find the first child particle with the requested ID. */
void *fx_get_child_by_id(u8 *effect, u16 childId) {
    u8 *child = *(u8 **)(effect + FX_BURST_CHILDREN);
    while (child != NULL) {
        if (*(u16 *)(child + FX_BURST_CHILD_ID) == childId) {
            return child;
        }
        child = *(u8 **)(child + FX_BURST_CHILD_NEXT);
    }
    return NULL;
}

/* Request that the first effect matching an effect ID and actor ID stop. */
void func_020676c4(u8 effectId, u16 actorId) {
    u8 *effect = *(u8 **)(data_021600e8 + BILLBOARD_ACTIVE_EFFECTS);
    while (effect != NULL) {
        if (*(u16 *)(effect + FX_EFFECT_ACTOR_ID) == actorId && *(u8 *)(effect + FX_EFFECT_ID) == effectId) {
            *(u32 *)(effect + BILLBOARD_EFFECT_STOP_REQUEST) = 1;
            return;
        }
        effect = *(u8 **)(effect + BILLBOARD_EFFECT_NEXT);
    }
}

/* Detach every active effect that references the specified attachment. */
void func_02067708(u32 attachment) {
    u8 *particles = data_021600e8;
    u8 *effect;
    if (particles == NULL) {
        return;
    }
    effect = *(u8 **)(particles + BILLBOARD_ACTIVE_EFFECTS);
    while (effect != NULL) {
        if (*(u32 *)(effect + FX_EFFECT_ATTACHMENT) == attachment) {
            *(u32 *)(effect + FX_EFFECT_ATTACHMENT) = 0;
        }
        effect = *(u8 **)(effect + BILLBOARD_EFFECT_NEXT);
    }
}

