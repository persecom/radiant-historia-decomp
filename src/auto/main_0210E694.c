/* 36 functions from 0x0210E694 to 0x0210F550 (main), found by ds-decomp. */
#include "common.h"
#include "gx_registers.h"
#include "field_actor_ai.h"

extern s32 data_02155c94[];
extern void func_02124bf8(u32, s32);
extern void func_02124eac(u32, s32);
extern u8 data_02162954[256];
extern void (*data_0215615c)(void *);
extern void func_02005ec0(void *, u32, const char *, char *);
extern int func_020123f0(const u8 *, const u8 *);
extern char data_02162a80[];
extern char data_02162b00[];
extern u16 data_02162a54[];
extern s32 (*data_02156150)(s32, s32, s32);
typedef struct {
    u16 a;
    u16 b;
} UnkPair;
typedef struct {
    u16 x;
    u16 y;
    u16 touch;
    u16 validity;
} UnkTPData;
typedef struct {
    u16 trg;
    u16 rel;
    u16 pad4;
    u16 pad6;
    UnkTPData prev;
    UnkTPData cur;
} UnkTouchState;
extern u8 data_02162910[];
extern u8 data_02162908[];
extern u16 data_021628f8[];
void func_02012210(char *, const char *);
void func_0200dadc(void);
s32 func_0200db50(void *);
void func_0200dbe4(void *);
void func_0200dcd4(s32, s32, void *, s32);
void func_0200e254(s32);
void func_0200e26c(s32);
void func_02008f74(void *, s32, s32);
void func_0200df30(void *);
extern s32 (*data_02156158)(s32, s32, s32);
extern void func_020081c0(void);
extern void func_02002790(void);
extern void func_02002750(void);
extern void *func_02109b14(s32, void *);
extern void *func_0210e8b4(void *, s32, s32, s32);
extern void func_0210c5dc(void *);
extern void (*data_02156154)(u32);
extern s32 data_02162950;
extern s32 func_0210f170(const char *, s32, s32, s32);
extern s32 func_0210f20c(const char *, s32, s32, s32);
extern s32 func_0210f2e4();
extern s32 func_0210f314();
extern void func_0200439c(void);
extern void func_020043f8(void *, u32, s32);
extern void func_02004544(void);
extern void func_02004588(void);
extern void func_020045bc(void *, u32, u32);
extern void func_0200462c(void);
extern void func_021091b4(void);
extern s32 func_0210e93c(void *, u32, const char *, u32 *);
extern void *data_02155c3c;
extern u8 data_02162a74[];
extern void *func_0210ed58(u32, u8);
extern s32 func_02012348(const char *);
extern void *func_0210c518(s32, void *);
extern void func_02008e68(s32, void *, s32);
extern u16 func_0210c060(void *, s32);
extern void func_021167f0(void *, void *);
extern void linked_list_remove(void *, void *);
extern void *data_02162b80;
extern void func_0210f0b0(void);
extern void func_02125448(void *);
extern void func_02124c78(void);
extern void func_02125038(void);
extern void func_0210f344(const char *);
extern void func_0210e3dc(void);
extern s32 func_02120828(s32);
extern void func_0210f38c(void);
extern void *func_0210ec9c(const char *, s32, s32);
extern void *func_0210edac(u32, u8);
void func_0210e694(void) {
    /* Apply firmware touch calibration and start four samples per frame in an eight-entry ring. */
    u8 calibration[8];
    func_0200dadc();
    if (func_0200db50(calibration)) {
        func_0200dbe4(calibration);
    }
    func_0200dcd4(0x64, 4, data_02162910, 8);
    func_0200e254(2);
    func_0200e26c(2);
}

/* Clear the current touch sample, reset its history, and clear contact edges. */
void func_0210e6f0(void) {
    func_02008f74(data_02162908, 0, FIELD_TOUCH_SAMPLE_BYTES);
    *(FieldTouchHalfwordPair *)&data_021628f8[FIELD_TOUCH_PREVIOUS_X] = *(FieldTouchHalfwordPair *)&data_021628f8[FIELD_TOUCH_CURRENT_X];
    *(FieldTouchHalfwordPair *)&data_021628f8[FIELD_TOUCH_PREVIOUS_CONTACT] = *(FieldTouchHalfwordPair *)&data_021628f8[FIELD_TOUCH_CURRENT_CONTACT];
    data_021628f8[FIELD_TOUCH_RELEASED] = 0;
    data_021628f8[FIELD_TOUCH_PRESSED] = 0;
}

/* Poll calibrated touch input, detect contact edges, and retain the last touched position. */
void func_0210e740(void) {
    u16 previousContact = data_021628f8[10];
    u16 currentContact;
    u32 changedContact;
    func_0200df30(data_02162908);
    currentContact = data_021628f8[10];
    changedContact = currentContact ^ previousContact;
    data_021628f8[0] = currentContact & changedContact;
    data_021628f8[1] = previousContact & changedContact;
    if (currentContact == 0) {
        data_021628f8[8] = data_021628f8[4];
        data_021628f8[9] = data_021628f8[5];
    } else {
        u16 validity;
        *(UnkPair *)&data_021628f8[4] = *(UnkPair *)&data_021628f8[8];
        validity = data_021628f8[11];
        data_021628f8[6] = currentContact;
        data_021628f8[7] = validity;
    }
}

void func_0210e7ac(void) {
    /* Wait for display synchronization, then enable the main and sub displays. */
    func_020081c0();
    func_02002790();
    *(volatile u32 *)GXS_REG_DISPCNT |= 0x10000;
}

/* Disable the main and sub displays, preserving the main display mode for restoration. */
void func_0210e7d0(void) {
    func_02002750();
    *(volatile u32 *)GXS_REG_DISPCNT &= ~GX_DISPLAY_MODE_GRAPHICS_BITS;
}

/* Load a pixel file into texture VRAM and release its temporary resource. */
void *func_0210e7f0(s32 fileName, s32 allocationAddress) {
    s32 byteCount;
    void *pixels;
    void *result;

    pixels = func_02109b14(fileName, &byteCount);
    if (pixels == NULL) {
        return NULL;
    }
    result = func_0210e8b4(pixels, byteCount, fileName, allocationAddress);
    if (pixels != NULL) {
        func_0210c5dc(pixels);
    }
    return result;
}

s32 func_0210e848(const char *fileName, u32 *allocation) {
    /* Load a texture palette file, upload it, and release the source data. */
    u32 byteCount;
    void *paletteData;

    paletteData = func_02109b14((s32)fileName, &byteCount);
    if (paletteData == NULL) {
        data_02156154(allocation[VRAM_ALLOCATION_KEY]);
        return 0;
    }
    func_0210e93c(paletteData, byteCount, fileName, allocation);
    if (paletteData != NULL) {
        func_0210c5dc(paletteData);
    }
    return 1;
}

/* Allocate a texture key and upload its source pixels when the allocation is not shared. */
void *func_0210e8b4(void *pixels, s32 byteCount, s32 contextName, s32 resultAddress) {
    u32 *allocation = (u32 *)resultAddress;
    u32 textureKey;

    if (data_02162950 != 0) {
        byteCount = data_02162950;
    }
    textureKey = func_0210f170((const char *)contextName, byteCount, 0, 0);
    allocation[0] = textureKey;
    if (textureKey == 0) {
        return (void *)0;
    }
    allocation[1] = (u16)textureKey << 3;
    if (!func_0210f2e4(textureKey)) {
        func_0200439c();
        func_020043f8(pixels, allocation[1], byteCount);
        func_02004544();
    }
    func_021091b4();
    return (void *)1;
}

/* Allocate a named texture palette and upload its data unless it is already shared. */
s32 func_0210e93c(void *paletteData, u32 byteCount, const char *name, u32 *allocation) {
    u32 alignedSize;
    s32 fourColor;
    if (byteCount < TEXTURE_PALETTE_FOUR_COLOR_BYTES) {
        byteCount = TEXTURE_PALETTE_FOUR_COLOR_BYTES;
    } else if (byteCount < TEXTURE_PALETTE_MIN_BYTES) {
        byteCount = TEXTURE_PALETTE_MIN_BYTES;
    }
    alignedSize = (byteCount + 3) & ~3;
    fourColor = (byteCount <= TEXTURE_PALETTE_FOUR_COLOR_BYTES) ? 1 : 0;
    allocation[VRAM_ALLOCATION_KEY] = func_0210f20c(name, alignedSize, fourColor, 0);
    if (allocation[VRAM_ALLOCATION_KEY] == 0) {
        data_02156154(allocation[VRAM_ALLOCATION_KEY]);
        return 0;
    }
    allocation[VRAM_ALLOCATION_BYTE_OFFSET] = (u16)allocation[VRAM_ALLOCATION_KEY] << 3;
    if (!func_0210f314(allocation[VRAM_ALLOCATION_KEY])) {
        func_02004588();
        func_020045bc(paletteData, allocation[VRAM_ALLOCATION_BYTE_OFFSET], alignedSize);
        func_0200462c();
    }
    func_021091b4();
    return 1;
}

/* Allocate a texture key and upload pixels unless the allocation is shared. */
s32 func_0210e9e8(void *pixels, s32 byteCount, s32 contextName, s32 resultAddress) {
    u32 *allocation = (u32 *)resultAddress;
    u32 textureKey;

    if (data_02162950 != 0) {
        byteCount = data_02162950;
    }
    textureKey = func_0210f170((const char *)contextName, byteCount, 0, 0);
    allocation[0] = textureKey;
    if (textureKey == 0) {
        return 0;
    }
    allocation[1] = (u16)textureKey << 3;
    if (!func_0210f2e4(textureKey)) {
        func_0200439c();
        func_020043f8(pixels, allocation[1], byteCount);
        func_02004544();
    }
    return 1;
}

s32 func_0210ea6c(void *paletteData, u32 byteCount, const char *name, u32 *allocation) {
    /* Allocate a named texture palette and upload it unless an existing allocation is shared. */
    u32 alignedSize;
    s32 fourColor;

    if (byteCount < TEXTURE_PALETTE_FOUR_COLOR_BYTES) {
        byteCount = TEXTURE_PALETTE_FOUR_COLOR_BYTES;
    } else if (byteCount < TEXTURE_PALETTE_MIN_BYTES) {
        byteCount = TEXTURE_PALETTE_MIN_BYTES;
    }
    alignedSize = (byteCount + 3) & ~3;
    fourColor = (byteCount <= TEXTURE_PALETTE_FOUR_COLOR_BYTES) ? 1 : 0;
    allocation[VRAM_ALLOCATION_KEY] = func_0210f20c(name, alignedSize, fourColor, 0);
    if (allocation[VRAM_ALLOCATION_KEY] == 0) {
        data_02156154(allocation[VRAM_ALLOCATION_KEY]);
        return 0;
    }
    allocation[VRAM_ALLOCATION_BYTE_OFFSET] = (u16)allocation[VRAM_ALLOCATION_KEY] << 3;
    if (!func_0210f314(allocation[VRAM_ALLOCATION_KEY])) {
        func_02004588();
        func_020045bc(paletteData, allocation[VRAM_ALLOCATION_BYTE_OFFSET], alignedSize);
        func_0200462c();
    }
    return 1;
}

/* Release an uploaded texture allocation and clear its key and VRAM offset. */
void func_0210eb14(void *textureAllocation) {
    u32 *allocation = (u32 *)textureAllocation;
    if (allocation[VRAM_ALLOCATION_BYTE_OFFSET] == 0) {
        return;
    }
    data_02156154(allocation[VRAM_ALLOCATION_KEY]);
    allocation[VRAM_ALLOCATION_KEY] = 0;
    allocation[VRAM_ALLOCATION_BYTE_OFFSET] = 0;
}

void func_0210eb4c(void *paletteAllocation) {
    /* Release a texture-palette key and clear its allocation record. */
    if (*(void **)paletteAllocation == NULL) {
        return;
    }
    data_0215615c(*(void **)paletteAllocation);
    *(void **)paletteAllocation = NULL;
    *(void **)((u8 *)paletteAllocation + 4) = NULL;
}

extern void func_0210eb14(void *);
extern void func_0210eb4c(void *);
void func_0210eb80(u8 *arg0) {
    func_0210eb14(arg0);
    func_0210eb4c(arg0 + 8);
}

/* Format a string into the shared scratch buffer, replacing its previous contents. */
void *func_0210eb98(void *format, ...) {
    char *arguments = (char *)((u32)&format & ~3) + 4;
    func_02005ec0(data_02162954, SHARED_FORMAT_BUFFER_BYTES, format, arguments);
    return data_02162954;
}

extern u32 func_0210ee58(s32, s32, s32);
extern void func_0210eef8(u32);
extern u32 func_0210ef84(s32, s32, s32);
extern void func_0210f024(u32);
/* Initialize VRAM managers and install tracking hooks while saving their original callbacks. */
void func_0210ebd4(void) {
    s32 installCallbacks = 1;
    func_02124bf8(VRAM_HOOK_TEXTURE_SLOTS, installCallbacks);
    func_02124eac(VRAM_HOOK_PALETTE_BYTES, installCallbacks);
    if (*(void **)((u8 *)data_02162a54 + VRAM_HOOK_SAVED_TEXTURE_ALLOC) == NULL) {
        *(void **)((u8 *)data_02162a54 + VRAM_HOOK_SAVED_TEXTURE_ALLOC) = (void *)data_02156150;
        data_02156150 = (s32 (*)(s32, s32, s32))func_0210ee58;
    }
    if (*(void **)((u8 *)data_02162a54 + VRAM_HOOK_SAVED_TEXTURE_FREE) == NULL) {
        *(void **)((u8 *)data_02162a54 + VRAM_HOOK_SAVED_TEXTURE_FREE) = (void *)data_02156154;
        data_02156154 = func_0210eef8;
    }
    if (*(void **)((u8 *)data_02162a54 + VRAM_HOOK_SAVED_PALETTE_ALLOC) == NULL) {
        *(void **)((u8 *)data_02162a54 + VRAM_HOOK_SAVED_PALETTE_ALLOC) = (void *)data_02156158;
        data_02156158 = (s32 (*)(s32, s32, s32))func_0210ef84;
    }
    if (*(void **)((u8 *)data_02162a54 + VRAM_HOOK_SAVED_PALETTE_FREE) == NULL) {
        *(void **)((u8 *)data_02162a54 + VRAM_HOOK_SAVED_PALETTE_FREE) = (void *)data_0215615c;
        data_0215615c = (void (*)(void *))func_0210f024;
    }
}

/* Find a named VRAM allocation, optionally filtering by allocation ordinal and kind. */
void *func_0210ec9c(const char *requestedName, s32 ordinal, s32 kind) {
    const char *name = requestedName;
    u16 nameChecksum;
    u8 *allocation;
    if (*(s8 *)data_02162a80 != 0) {
        name = data_02162a80;
    }
    nameChecksum = func_0210c060((void *)name, func_02012348(name));
    allocation = NULL;
    goto advance;
body:
    if (*(u16 *)(allocation + NAMED_VRAM_NAME_CHECKSUM) == nameChecksum) {
        if (kind == NAMED_VRAM_ANY_KIND || ((ordinal == 0 || *(u16 *)(allocation + NAMED_VRAM_ORDINAL) == ordinal) && *(u8 *)(allocation + NAMED_VRAM_KIND) == kind)) {
            if (func_020123f0(allocation + NAMED_VRAM_NAME, (const u8 *)name) == 0) {
                return allocation;
            }
        }
    }
advance:
    if (allocation == NULL) {
        allocation = *(u8 **)((u8 *)data_02162a54 + NAMED_VRAM_LIST_HEAD);
    } else {
        allocation = *(u8 **)((u8 *)allocation + *(u16 *)((u8 *)data_02162a54 + NAMED_VRAM_LIST_LINK_OFFSET) + 4);
    }
    if (allocation != NULL) {
        goto body;
    }
    return NULL;
}

/* Find a tracked VRAM allocation by its allocator key and texture/palette kind. */
void *func_0210ed58(u32 allocationKey, u8 kind) {
    u8 *allocation = NULL;
    while ((allocation = (allocation != NULL) ? *(u8 **)(allocation + *(u16 *)((u8 *)data_02162a54 + NAMED_VRAM_LIST_LINK_OFFSET) + 4)
                                  : *(u8 **)((u8 *)data_02162a54 + NAMED_VRAM_LIST_HEAD)) != NULL) {
        if (*(u32 *)(allocation + NAMED_VRAM_ALLOCATION_KEY) == allocationKey && *(u8 *)(allocation + NAMED_VRAM_KIND) == kind) {
            return allocation;
        }
    }
    return NULL;
}

/* Track a VRAM allocation under the current resource name and allocation ordinal. */
void *func_0210edac(u32 allocationKey, u8 kind) {
    s32 nameLength = func_02012348(data_02162b00);
    u8 *allocation = func_0210c518(nameLength + 0x1c, data_02155c3c);
    func_02008e68(0, allocation, 0x1c);
    if (allocation != NULL) {
        func_02012210((char *)(allocation + NAMED_VRAM_NAME), data_02162b00);
        *(u16 *)(allocation + NAMED_VRAM_NAME_CHECKSUM) = func_0210c060(allocation + NAMED_VRAM_NAME, nameLength);
        *(u16 *)(allocation + NAMED_VRAM_ORDINAL) = data_02162a54[0];
        *(u32 *)(allocation + 8) = allocationKey;
        *(u16 *)(allocation + 0x14) = 1;
        *(u8 *)(allocation + NAMED_VRAM_KIND) = kind;
        *(u32 *)(allocation + 0x10) = 0;
        func_021167f0(data_02162a74, allocation);
    }
    return allocation;
}

u32 func_0210ee58(s32 byteCount, s32 is4x4Compressed, s32 options) {
    /* Reuse a named texture allocation or allocate and track a new VRAM key. */
    u8 *allocation;
    u32 allocationKey;

    if (data_02162b00[0] == '\0') {
        return (*(u32 (**)(s32, s32, s32))((u8 *)data_02162a54 + VRAM_HOOK_SAVED_TEXTURE_ALLOC))(byteCount, is4x4Compressed, options);
    }
    data_02162a54[0]++;
    allocation = func_0210ec9c(data_02162b00, *(volatile u16 *)&data_02162a54[0], 0);
    if (allocation != NULL) {
        *(u16 *)(allocation + NAMED_VRAM_REFERENCES) += 1;
        return *(u32 *)(allocation + NAMED_VRAM_ALLOCATION_KEY);
    }
    allocationKey = (*(u32 (**)(s32, s32, s32))((u8 *)data_02162a54 + VRAM_HOOK_SAVED_TEXTURE_ALLOC))(byteCount, is4x4Compressed, options);
    if (allocationKey != 0) {
        func_0210edac(allocationKey, 0);
    }
    return allocationKey;
}

/* Release expired texture tracking and forward the key to the saved VRAM free hook. */
void func_0210eef8(u32 allocationKey) {
    u8 *allocation = func_0210ed58(allocationKey, 0);
    if (allocation != NULL) {
        if (*(s32 *)((u8 *)data_02162a54 + 0x10) != 0) {
            *(u16 *)(allocation + NAMED_VRAM_REFERENCES) -= 1;
        }
        if (*(u16 *)(allocation + NAMED_VRAM_REFERENCES) == 0) {
            linked_list_remove(data_02162a74, allocation);
            if (*(void **)(allocation + 0x10) != NULL) {
                func_0210c5dc(*(void **)(allocation + 0x10));
                *(void **)(allocation + 0x10) = NULL;
            }
            if (allocation != NULL) {
                func_0210c5dc(allocation);
            }
        }
    }
    (*(void (**)(u32))((u8 *)data_02162a54 + VRAM_HOOK_SAVED_TEXTURE_FREE))(allocationKey);
}

u32 func_0210ef84(s32 allocatorArg0, s32 allocatorArg1, s32 allocatorArg2) {
    /* Reuse a named VRAM allocation by ordinal, or allocate and register a new one. */
    u8 *allocation;
    u32 allocationKey;

    if (data_02162b00[0] == '\0') {
        return (*(u32 (**)(s32, s32, s32))((u8 *)data_02162a54 + NAMED_VRAM_ALLOCATE_CALLBACK))(allocatorArg0, allocatorArg1, allocatorArg2);
    }
    data_02162a54[0]++;
    allocation = func_0210ec9c(data_02162b00, *(volatile u16 *)&data_02162a54[0], NAMED_VRAM_KIND_ONE);
    if (allocation != NULL) {
        *(u16 *)(allocation + NAMED_VRAM_REFERENCES) += 1;
        return *(u32 *)(allocation + NAMED_VRAM_ALLOCATION_KEY);
    }
    allocationKey = (*(u32 (**)(s32, s32, s32))((u8 *)data_02162a54 + NAMED_VRAM_ALLOCATE_CALLBACK))(allocatorArg0, allocatorArg1, allocatorArg2);
    if (allocationKey != 0) {
        func_0210edac(allocationKey, NAMED_VRAM_KIND_ONE);
    }
    return allocationKey;
}

/* Release expired palette tracking and forward the key to the saved VRAM free hook. */
void func_0210f024(u32 allocationKey) {
    u8 *allocation = func_0210ed58(allocationKey, NAMED_VRAM_KIND_ONE);
    if (allocation != NULL) {
        if (*(s32 *)((u8 *)data_02162a54 + 0x10) != 0) {
            *(u16 *)(allocation + NAMED_VRAM_REFERENCES) -= 1;
        }
        if (*(u16 *)(allocation + NAMED_VRAM_REFERENCES) == 0) {
            linked_list_remove(data_02162a74, allocation);
            if (*(void **)(allocation + 0x10) != NULL) {
                func_0210c5dc(*(void **)(allocation + 0x10));
                *(void **)(allocation + 0x10) = NULL;
            }
            if (allocation != NULL) {
                func_0210c5dc(allocation);
            }
        }
    }
    (*(void (**)(u32))((u8 *)data_02162a54 + VRAM_HOOK_SAVED_PALETTE_FREE))(allocationKey);
}

/* Discard cached VRAM records and their backup buffers, then reset the VRAM allocators. */
void func_0210f0b0(void) {
    if (data_02162b80 != NULL) {
        func_02125448(data_02162b80);
    }
    while (*(u16 *)((u8 *)data_02162a54 + 0x28) != 0) {
        u8 *allocation = *(u8 **)((u8 *)data_02162a54 + NAMED_VRAM_LIST_HEAD);
        linked_list_remove(data_02162a74, allocation);
        if (*(void **)(allocation + 0x10) != NULL) {
            func_0210c5dc(*(void **)(allocation + 0x10));
            *(void **)(allocation + 0x10) = NULL;
        }
        if (allocation != NULL) {
            func_0210c5dc(allocation);
        }
    }
    func_02124c78();
    func_02125038();
}

/* Reset named VRAM allocations between the registered before and after callbacks. */
void func_0210f138(void) {
    if (*(void (**)(void))((u8 *)data_02162a54 + NAMED_VRAM_BEFORE_RESET_CALLBACK) != NULL) {
        (*(void (**)(void))((u8 *)data_02162a54 + NAMED_VRAM_BEFORE_RESET_CALLBACK))();
    }
    func_0210f0b0();
    if (*(void (**)(void))((u8 *)data_02162a54 + NAMED_VRAM_AFTER_RESET_CALLBACK) != NULL) {
        (*(void (**)(void))((u8 *)data_02162a54 + NAMED_VRAM_AFTER_RESET_CALLBACK))();
    }
}

/* Allocate a texture with its supplied or overridden tracking name, then clear the context. */
s32 func_0210f170(const char *contextName, s32 byteCount, s32 is4x4Compressed, s32 options) {
    s32 allocationKey;
    if (data_02155c94[NAMED_VRAM_TRACKING_ENABLED_WORD] != 0 && contextName != NULL) {
        if (data_02162a80[0] == '\0') {
            func_02012210(data_02162b00, contextName);
        } else {
            func_02012210(data_02162b00, data_02162a80);
        }
        data_02162a54[NAMED_VRAM_CONTEXT_ORDINAL_HALFWORD] = 0;
    }
    allocationKey = data_02156150(byteCount, is4x4Compressed, options);
    data_02162b00[0] = '\0';
    data_02162a54[NAMED_VRAM_CONTEXT_ORDINAL_HALFWORD] = 0;
    return allocationKey;
}

/* Expose the supplied or override name during the callback, then clear its context. */
s32 func_0210f20c(const char *contextName, s32 arg1, s32 arg2, s32 arg3) {
    s32 result;
    if (data_02155c94[2] != 0 && contextName != NULL) {
        if (data_02162a80[0] == '\0') {
            func_02012210(data_02162b00, contextName);
        } else {
            func_02012210(data_02162b00, data_02162a80);
        }
        data_02162a54[0] = 0;
    }
    result = data_02156158(arg1, arg2, arg3);
    data_02162b00[0] = '\0';
    data_02162a54[0] = 0;
    return result;
}

/* Set the optional allocation context, upload a Nitro 3D resource, and clear the context. */
s32 func_0210f2a8(const char *contextName, s32 resource) {
    s32 uploadSucceeded;
    if (data_02155c94[NAMED_VRAM_TRACKING_ENABLED_WORD] != 0) {
        func_0210f344(contextName);
    }
    func_0210e3dc();
    uploadSucceeded = func_02120828(resource);
    func_0210f38c();
    return uploadSucceeded;
}

/* Report whether a tracked texture allocation has multiple references. */
s32 func_0210f2e4(u32 allocationKey) {
    u8 *allocation = func_0210ed58(allocationKey, 0);
    if (allocation == NULL) {
        return 0;
    }
    return (*(u16 *)(allocation + NAMED_VRAM_REFERENCES) >= 2) ? 1 : 0;
}

/* Report whether a tracked palette allocation has multiple references. */
s32 func_0210f314(u32 allocationKey) {
    u8 *allocation = func_0210ed58(allocationKey, NAMED_VRAM_KIND_ONE);
    if (allocation == NULL) {
        return 0;
    }
    return (*(u16 *)(allocation + NAMED_VRAM_REFERENCES) >= 2) ? 1 : 0;
}

/* Set the VRAM tracking name, honoring the override, and reset its allocation ordinal. */
void func_0210f344(const char *contextName) {
    if (data_02162a80[0] == '\0') {
        func_02012210(data_02162b00, contextName);
    } else {
        func_02012210(data_02162b00, data_02162a80);
    }
    data_02162a54[NAMED_VRAM_CONTEXT_ORDINAL_HALFWORD] = 0;
}

/* Clear the named VRAM allocation context and restart its allocation ordinal. */
void func_0210f38c(void) {
    data_02162b00[0] = '\0';
    data_02162a54[NAMED_VRAM_CONTEXT_ORDINAL_HALFWORD] = 0;
}

s32 func_0210f3ac(const char *resourceName, s32 resourceData, s32 kind) {
    /* Replace a named VRAM entry's owned resource data, releasing the previous allocation. */
    u8 *allocation = func_0210ec9c(resourceName, 0, kind);
    if (allocation == NULL) {
        return 0;
    }
    if (*(void **)(allocation + NAMED_VRAM_RESOURCE_DATA) != NULL) {
        func_0210c5dc(*(void **)(allocation + NAMED_VRAM_RESOURCE_DATA));
        *(void **)(allocation + NAMED_VRAM_RESOURCE_DATA) = NULL;
    }
    *(s32 *)(allocation + NAMED_VRAM_RESOURCE_DATA) = resourceData;
    return 1;
}

/* Find a named VRAM allocation of the requested kind and return its resource data. */
void *func_0210f3ec(void *resourceName, s32 kind) {
    void *allocation = func_0210ec9c((const char *)resourceName, 0, kind);
    if (allocation == NULL) {
        return NULL;
    }
    return *(void **)((u8 *)allocation + NAMED_VRAM_RESOURCE_DATA);
}

/* Apply texture-slot and palette-byte capacities, then reset tracked VRAM allocations. */
void func_0210f410(u16 textureSlots, u32 paletteBytes) {
    *(u16 *)data_02155c94 = textureSlots;
    data_02155c94[NAMED_VRAM_PALETTE_CAPACITY_WORD] = paletteBytes;
    func_02124bf8(textureSlots, 0);
    func_02124eac(paletteBytes, 0);
    func_0210f138();
}

extern void func_020048a8(s32);
extern void func_02004aac(s32);
extern void func_02004bdc(s32);
extern void func_02004cd4(s32);
extern void func_02004d70(s32);
extern void func_02004ee8(s32);
extern void func_02004fc4(s32);
extern void func_0200518c(s32);
extern void func_02005228(s32);
extern void func_02005298(s32);
extern void func_02005318(s32);
extern void func_020050c4(s32);
extern void func_02005168(s32);
extern void func_02002920(void *,s32,s32,s32,s32);
extern void func_0210e290(s32);
void func_0210f448(void) {
    /* Release VRAM mappings, reset scroll and effects, hide sprites, and disable frame capture. */
    s32 disabled = 0, hiddenSprite = GX_HIDDEN_SPRITE_WORD, oamBytes = GX_OAM_BYTES;
    func_020048a8(disabled);
    func_02004aac(disabled);
    func_02004bdc(disabled);
    func_02004cd4(disabled);
    func_02004d70(disabled);
    func_02004ee8(disabled);
    func_02004fc4(disabled);
    func_0200518c(disabled);
    func_02005228(disabled);
    func_02005298(disabled);
    func_02005318(disabled);
    func_020050c4(disabled);
    func_02005168(disabled);
    *(volatile u32 *)GX_REG_BG3_OFFSET = disabled;
    *(volatile u32 *)GXS_REG_BG2_OFFSET = disabled;
    *(volatile u32 *)GXS_REG_BG3_OFFSET = disabled;
    *(volatile u16 *)GX_DISPLAY_3D_CONTROL &= GX_RESET_FOG_MASK;
    *(volatile u16 *)GX_DISPLAY_3D_CONTROL &= GX_RESET_EDGE_MASK;
    func_02002920((void *)GX_REG_BLEND_CONTROL, GX_RESET_BLEND_PLANES, GX_RESET_BLEND_PLANES, GX_RESET_BLEND_COEFFICIENT, disabled);
    func_02008e68(hiddenSprite, (void *)GX_OAM_MAIN, oamBytes);
    func_02008e68(hiddenSprite, (void *)GX_OAM_SUB, oamBytes);
    func_0210e290(disabled);
}

