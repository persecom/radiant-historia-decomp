/* 32 functions from 0x02003D58 to 0x02004CD4 (main), found by ds-decomp. */
#include "common.h"
extern u16 data_0215cd60[];

extern void func_02004d70(u32);
extern u32 data_0215cd40[8];

extern u32 func_020034a8(void);
extern u32 func_020034c8(void);

extern s32 data_02145ba4;
extern u32 func_02003474(void);
extern void func_020085ec(s32, void *, u32, u32, s32);
extern void func_02008e38(void *, u32, u32);
/* Upload main BG1 screen data, using DMA for copies larger than 48 bytes when enabled. */
void func_02003d58(void *source, u32 screenOffset, u32 byteCount) {
    u32 screenBase = func_02003474();
    if (data_02145ba4 != VRAM_UPLOAD_DMA_DISABLED && byteCount > 0x30) {
        func_020085ec(data_02145ba4, source, screenBase + screenOffset, byteCount, 1);
    } else {
        func_02008e38(source, screenBase + screenOffset, byteCount);
    }
}

void func_02003dc8(void *source, u32 characterOffset, u32 byteCount) {
    /* Upload sub-engine BG1 character data, using DMA for copies larger than 48 bytes. */
    u32 characterBase = func_020034a8();
    if (data_02145ba4 != VRAM_UPLOAD_DMA_DISABLED && byteCount > VRAM_UPLOAD_DMA_THRESHOLD) {
        func_020085ec(data_02145ba4, source, characterBase + characterOffset, byteCount, 1);
    } else {
        func_02008e38(source, characterBase + characterOffset, byteCount);
    }
}

void func_02003e38(void *source, u32 characterOffset, u32 byteCount) {
    /* Upload main-engine BG2 character data, using DMA for copies larger than 48 bytes. */
    u32 characterBase = func_020034c8();
    if (data_02145ba4 != VRAM_UPLOAD_DMA_DISABLED && byteCount > VRAM_UPLOAD_DMA_THRESHOLD) {
        func_020085ec(data_02145ba4, source, characterBase + characterOffset, byteCount, 1);
    } else {
        func_02008e38(source, characterBase + characterOffset, byteCount);
    }
}

extern u32 func_020034a8(void);
extern u32 func_020034c8(void);
extern u32 func_02003518(void);
/* Upload sub-engine BG2 character data, using DMA for copies larger than 48 bytes. */
void func_02003ea8(void *source, u32 characterOffset, u32 byteCount) {
    u32 characterBase = func_02003518();
    if (data_02145ba4 != VRAM_UPLOAD_DMA_DISABLED && byteCount > VRAM_UPLOAD_DMA_THRESHOLD) {
        func_020085ec(data_02145ba4, source, characterBase + characterOffset, byteCount, 1);
    } else {
        func_02008e38(source, characterBase + characterOffset, byteCount);
    }
}

extern u32 func_02003558(void);
extern u32 func_020035b0(void);
extern s32 func_020053d0(void);
extern void func_02008840(s32, void *, u32, u32, s32, s32, s32);
extern u32 data_0215cd24[];
extern u32 func_0200547c(void);
extern void func_0200893c(void);
extern void func_02004bdc(u32);
extern u32 func_020054a4(void);
extern void func_02004cd4(u32);
extern void func_02005298(u32);
void func_02003f18(void *source, u32 characterOffset, u32 byteCount) {
    /* Upload main-engine BG3 character data, using DMA for copies larger than 48 bytes. */
    u32 characterBase = func_02003558();
    if (data_02145ba4 != VRAM_UPLOAD_DMA_DISABLED && byteCount > VRAM_UPLOAD_DMA_THRESHOLD) {
        func_020085ec(data_02145ba4, source, characterBase + characterOffset, byteCount, 1);
    } else {
        func_02008e38(source, characterBase + characterOffset, byteCount);
    }
}

void func_02003f88(void *source, u32 characterOffset, u32 byteCount) {
    /* Upload sub-engine BG3 character data, using DMA for copies larger than 48 bytes. */
    u32 characterBase = func_020035b0();
    if (data_02145ba4 != VRAM_UPLOAD_DMA_DISABLED && byteCount > VRAM_UPLOAD_DMA_THRESHOLD) {
        func_020085ec(data_02145ba4, source, characterBase + characterOffset, byteCount, 1);
    } else {
        func_02008e38(source, characterBase + characterOffset, byteCount);
    }
}

void func_02003ff8(void) {
    /* Expose main BG extended-palette banks through LCDC and cache their upload mapping. */
    s32 paletteBanks = func_020053d0();
    data_0215cd24[BG_EXT_UPLOAD_SAVED_BANKS] = paletteBanks;
    switch (paletteBanks) {
    case VRAM_BANK_E:
        data_0215cd24[BG_EXT_UPLOAD_LCDC_BASE] = VRAM_LCDC_BANK_E_BASE;
        data_0215cd24[BG_EXT_UPLOAD_LOGICAL_OFFSET] = 0;
        break;
    case VRAM_BANK_F:
    case VRAM_BANK_FG:
        data_0215cd24[BG_EXT_UPLOAD_LCDC_BASE] = VRAM_LCDC_BANK_F_BASE;
        data_0215cd24[BG_EXT_UPLOAD_LOGICAL_OFFSET] = 0;
        break;
    case VRAM_BANK_G:
        data_0215cd24[BG_EXT_UPLOAD_LCDC_BASE] = VRAM_LCDC_BANK_G_BASE;
        data_0215cd24[BG_EXT_UPLOAD_LOGICAL_OFFSET] = BG_EXT_PALETTE_BANK_G_OFFSET;
        break;
    case 0:
        break;
    }
}

void func_02004084(void *source, u32 paletteOffset, u32 byteCount) {
    u32 destination = data_0215cd24[BG_EXT_UPLOAD_LCDC_BASE] + paletteOffset - data_0215cd24[BG_EXT_UPLOAD_LOGICAL_OFFSET];
    /* Upload main BG extended palette data through its temporary LCDC mapping. */
    if (data_02145ba4 != -1) {
        func_02008840(data_02145ba4, source, destination, byteCount, 0, 0, 1);
    } else {
        func_02008e38(source, destination, byteCount);
    }
}

/* Finish the main BG extended-palette upload and restore its saved VRAM banks. */
void func_020040f8(void) {
    if (data_02145ba4 != VRAM_UPLOAD_DMA_DISABLED) {
        func_0200893c();
    }
    func_02004bdc(data_0215cd24[BG_EXT_UPLOAD_SAVED_BANKS]);
    data_0215cd24[BG_EXT_UPLOAD_SAVED_BANKS] = 0;
    data_0215cd24[BG_EXT_UPLOAD_LCDC_BASE] = 0;
    data_0215cd24[BG_EXT_UPLOAD_LOGICAL_OFFSET] = 0;
}

/* Expose the main OBJ extended-palette bank through LCDC for an upload. */
void func_02004138(void) {
    u32 savedBanks = func_020053f4();
    data_0215cd24[OBJ_EXT_UPLOAD_SAVED_BANKS] = savedBanks;
    if (savedBanks == 0) {
        return;
    }
    switch (savedBanks) {
        case OBJ_EXT_UPLOAD_BANK_F:
            data_0215cd24[OBJ_EXT_UPLOAD_LCDC_BASE] = VRAM_LCDC_BANK_F_BASE;
            break;
        case OBJ_EXT_UPLOAD_BANK_G:
            data_0215cd24[OBJ_EXT_UPLOAD_LCDC_BASE] = VRAM_LCDC_BANK_G_BASE;
            break;
    }
}

void func_02004180(void *source, u32 paletteOffset, u32 byteCount) {
    /* Upload main OBJ extended palette data through its temporary LCDC mapping. */
    u32 destination = data_0215cd24[1] + paletteOffset;
    if (data_02145ba4 != VRAM_UPLOAD_DMA_DISABLED) {
        func_02008840(data_02145ba4, source, destination, byteCount, 0, 0, 1);
    } else {
        func_02008e38(source, destination, byteCount);
    }
}

/* Finish the main OBJ extended-palette upload and restore its saved VRAM bank. */
void func_020041f0(void) {
    if (data_02145ba4 != VRAM_UPLOAD_DMA_DISABLED) {
        func_0200893c();
    }
    func_02004cd4(data_0215cd24[OBJ_EXT_UPLOAD_SAVED_BANKS]);
    data_0215cd24[OBJ_EXT_UPLOAD_SAVED_BANKS] = 0;
    data_0215cd24[OBJ_EXT_UPLOAD_LCDC_BASE] = 0;
}

void func_0200422c(void) {
    data_0215cd24[0] = func_0200547c();
}

/* Upload sub-engine BG extended palettes through LCDC bank H using DMA or a CPU copy. */
void func_02004244(void *source, u32 paletteOffset, u32 byteCount) {
    if (data_02145ba4 != VRAM_UPLOAD_DMA_DISABLED) {
        func_02008840(data_02145ba4, source, paletteOffset + VRAM_LCDC_BANK_H_OFFSET + VRAM_LCDC_BASE, byteCount, 0, 0, 1);
    } else {
        func_02008e38(source, paletteOffset + VRAM_LCDC_BANK_H_OFFSET + VRAM_LCDC_BASE, byteCount);
    }
}

/* Finish palette DMA uploads and restore the sub-engine BG extended palette banks. */
void func_020042ac(void) {
    if (data_02145ba4 != VRAM_UPLOAD_DMA_DISABLED) {
        func_0200893c();
    }
    func_02005298(data_0215cd24[SUB_BG_EXT_UPLOAD_SAVED_BANKS]);
    data_0215cd24[SUB_BG_EXT_UPLOAD_SAVED_BANKS] = 0;
}

void func_020042e4(void) {
    data_0215cd24[6] = func_020054a4();
}

extern s32 func_02005418(void);
extern void func_02005318(u32);
extern u8 data_0213e4a8[];
extern u8 data_0213e4aa[];
extern u8 data_0213e4ac[];
typedef struct { u16 a, b, c; } Entry_0200439c;
/* Upload sub-engine OBJ extended palettes through LCDC bank I using DMA or a CPU copy. */
void func_020042fc(void *source, u32 paletteOffset, u32 byteCount) {
    if (data_02145ba4 != VRAM_UPLOAD_DMA_DISABLED) {
        func_02008840(data_02145ba4, source, VRAM_LCDC_BANK_I_BASE + paletteOffset, byteCount, 0, 0, 1);
    } else {
        func_02008e38(source, VRAM_LCDC_BANK_I_BASE + paletteOffset, byteCount);
    }
}

/* Finish pending sub OBJ extended-palette uploads and restore the saved VRAM banks. */
void func_02004364(void) {
    if (data_02145ba4 != VRAM_UPLOAD_DMA_DISABLED) {
        func_0200893c();
    }
    func_02005318(data_0215cd24[6]);
    data_0215cd24[6] = 0;
}

#pragma push
#pragma optimization_level 1
void func_0200439c(void) {
s32 val=func_02005418(); s32 off=val*6;
u16 *pb=(u16 *)data_0213e4aa; u16 *pa=(u16 *)data_0213e4a8;
u32 a=*(volatile u16*)((u8 *)pa+off);
u8 *pc=data_0213e4ac;
u32 b=*(volatile u16*)((u8 *)pb+off);
u32 *dst=data_0215cd40;
u32 c=*(u16*)(pc+off);
dst[5]=val; dst[1]=a<<12;
dst[6]=b<<12; dst[7]=c<<12;
}
#pragma pop
/* Upload bytes across up to two VRAM banks, finishing the first bank before starting the second. */
void func_020043f8(void *source, u32 offset, u32 size) {
    u32 secondBank = data_0215cd40[VRAM_UPLOAD_SECOND_BASE];
    u32 destination;
    if (secondBank == 0) {
        destination = data_0215cd40[VRAM_UPLOAD_FIRST_BASE] + offset;
    } else {
        u32 splitOffset = data_0215cd40[VRAM_UPLOAD_SPLIT_OFFSET];
        if (offset + size < splitOffset) {
            destination = data_0215cd40[VRAM_UPLOAD_FIRST_BASE] + offset;
        } else if (offset >= splitOffset) {
            destination = secondBank + offset - splitOffset;
        } else {
            u32 firstSize = splitOffset - offset;
            u32 firstBank = data_0215cd40[VRAM_UPLOAD_FIRST_BASE];
            if (data_02145ba4 != VRAM_UPLOAD_DMA_DISABLED && firstSize > VRAM_UPLOAD_DMA_THRESHOLD) {
                func_020085ec(data_02145ba4, source, firstBank + offset, firstSize, 1);
            } else {
                func_02008e38(source, firstBank + offset, firstSize);
            }
            if (data_02145ba4 != VRAM_UPLOAD_DMA_DISABLED) {
                func_02008840(data_02145ba4, (u8 *)source + firstSize, secondBank, size - firstSize, 0, 0, 1);
            } else {
                func_02008e38((u8 *)source + firstSize, secondBank, size - firstSize);
            }
            return;
        }
    }
    if (data_02145ba4 != VRAM_UPLOAD_DMA_DISABLED) {
        func_02008840(data_02145ba4, source, destination, size, 0, 0, 1);
    } else {
        func_02008e38(source, destination, size);
    }
}

/* Finish texture DMA uploads, restore texture banks, and clear the temporary mapping. */
void func_02004544(void) {
    if (data_02145ba4 != VRAM_UPLOAD_DMA_DISABLED) {
        func_0200893c();
    }
    func_02004d70(data_0215cd40[VRAM_UPLOAD_SAVED_TEXTURE_BANKS]);
    data_0215cd40[VRAM_UPLOAD_SPLIT_OFFSET] = 0;
    data_0215cd40[VRAM_UPLOAD_SECOND_BASE] = 0;
    data_0215cd40[VRAM_UPLOAD_FIRST_BASE] = 0;
    data_0215cd40[VRAM_UPLOAD_SAVED_TEXTURE_BANKS] = 0;
}

extern s32 func_0200542c(void);
extern void func_02004d70(u32);
extern u32 data_0215cd40[8];
extern u16 data_0213e498[8];
/* Map texture-palette banks to LCDC and cache their mask and upload base address. */
void func_02004588(void) {
    s32 bankMask = func_0200542c();
    data_0215cd40[VRAM_UPLOAD_SAVED_TEXTURE_PALETTE_BANKS] = bankMask;
    data_0215cd40[VRAM_UPLOAD_TEXTURE_PALETTE_BASE] = (u32)data_0213e498[bankMask >> 4] << 12;
}

void func_020045bc(void *source, u32 paletteOffset, u32 byteCount) {
    /* Upload texture palette data to the LCDC mapping saved at begin-load time. */
    u32 destination = data_0215cd40[2] + paletteOffset;
    if (data_02145ba4 != VRAM_UPLOAD_DMA_DISABLED) {
        func_02008840(data_02145ba4, source, destination, byteCount, 0, 0, 1);
    } else {
        func_02008e38(source, destination, byteCount);
    }
}

extern void func_02004ee8(u32);
extern void func_02004d70(u32);
extern s32 func_02005440(void);
/* Finish the texture palette upload and restore its saved VRAM banks. */
void func_0200462c(void) {
    if (data_02145ba4 != VRAM_UPLOAD_DMA_DISABLED) {
        func_0200893c();
    }
    func_02004ee8(data_0215cd40[VRAM_UPLOAD_SAVED_TEXTURE_PALETTE_BANKS]);
    data_0215cd40[VRAM_UPLOAD_SAVED_TEXTURE_PALETTE_BANKS] = 0;
    data_0215cd40[VRAM_UPLOAD_TEXTURE_PALETTE_BASE] = 0;
}

void func_02004668(void) {
    /* Map the clear-image banks to LCDC and save their mask and upload base. */
    s32 bankMask = func_02005440();
    data_0215cd40[CLEAR_IMAGE_SAVED_BANKS] = bankMask;
    switch (bankMask) {
    case VRAM_BANK_B:
    case VRAM_BANK_A | VRAM_BANK_B:
        data_0215cd40[CLEAR_IMAGE_UPLOAD_BASE] = CLEAR_IMAGE_BANK_B_BASE;
        break;
    case VRAM_BANK_D:
    case VRAM_BANK_C | VRAM_BANK_D:
        data_0215cd40[CLEAR_IMAGE_UPLOAD_BASE] = CLEAR_IMAGE_BANK_D_BASE;
        break;
    case VRAM_BANK_A:
        data_0215cd40[CLEAR_IMAGE_UPLOAD_BASE] = CLEAR_IMAGE_BANK_A_BASE;
        break;
    case VRAM_BANK_C:
        data_0215cd40[CLEAR_IMAGE_UPLOAD_BASE] = CLEAR_IMAGE_BANK_C_BASE;
        break;
    }
}

/* Upload clear-image color data to its mapped VRAM bank, using DMA when enabled. */
void func_020046f8(void *source, u32 byteCount) {
    u32 destination = data_0215cd40[CLEAR_IMAGE_UPLOAD_BASE];
    if (data_02145ba4 != VRAM_UPLOAD_DMA_DISABLED) {
        func_02008840(data_02145ba4, source, destination, byteCount, 0, 0, 1);
    } else {
        func_02008e38(source, destination, byteCount);
    }
}

/* Upload clear-image depth data to the bank following the color image. */
void func_02004764(void *source, u32 byteCount) {
    u32 uploadBase = data_0215cd40[CLEAR_IMAGE_UPLOAD_BASE];
    if (data_02145ba4 != VRAM_UPLOAD_DMA_DISABLED) {
        func_02008840(data_02145ba4, source, uploadBase + 0x20000, byteCount, 0, 0, 1);
    } else {
        func_02008e38(source, uploadBase + 0x20000, byteCount);
    }
}

extern void func_02004fc4(u32);
/* Finish the clear-image upload and restore its saved VRAM banks. */
void func_020047d4(void) {
    if (data_02145ba4 != VRAM_UPLOAD_DMA_DISABLED) {
        func_0200893c();
    }
    func_02004fc4(data_0215cd40[CLEAR_IMAGE_SAVED_BANKS]);
    data_0215cd40[CLEAR_IMAGE_SAVED_BANKS] = 0;
    data_0215cd40[CLEAR_IMAGE_UPLOAD_BASE] = 0;
}

/* Map each selected VRAM bank into the LCDC address space. */
void func_02004810(u32 bankMask) {
    if (bankMask & VRAM_BANK_A) {
        *(volatile u8 *)VRAM_CONTROL_A = VRAM_ENABLED_LCDC;
    }
    if (bankMask & VRAM_BANK_B) {
        *(volatile u8 *)VRAM_CONTROL_B = VRAM_ENABLED_LCDC;
    }
    if (bankMask & VRAM_BANK_C) {
        *(volatile u8 *)VRAM_CONTROL_C = VRAM_ENABLED_LCDC;
    }
    if (bankMask & VRAM_BANK_D) {
        *(volatile u8 *)VRAM_CONTROL_D = VRAM_ENABLED_LCDC;
    }
    if (bankMask & VRAM_BANK_E) {
        *(volatile u8 *)VRAM_CONTROL_E = VRAM_ENABLED_LCDC;
    }
    if (bankMask & VRAM_BANK_F) {
        *(volatile u8 *)VRAM_CONTROL_F = VRAM_ENABLED_LCDC;
    }
    if (bankMask & VRAM_BANK_G) {
        *(volatile u8 *)VRAM_CONTROL_G = VRAM_ENABLED_LCDC;
    }
    if (bankMask & VRAM_BANK_H) {
        *(volatile u8 *)VRAM_CONTROL_H = VRAM_ENABLED_LCDC;
    }
    if (bankMask & VRAM_BANK_I) {
        *(volatile u8 *)VRAM_CONTROL_I = VRAM_ENABLED_LCDC;
    }
}

void func_020048a8(s32 bankMask) {
    /* Map the selected banks to main-engine backgrounds and return unused banks to LCDC. */
data_0215cd60[VRAM_ALLOCATION_LCDC]=(data_0215cd60[VRAM_ALLOCATION_LCDC]|data_0215cd60[VRAM_ALLOCATION_MAIN_BG])&~bankMask;
data_0215cd60[VRAM_ALLOCATION_MAIN_BG]=bankMask;
switch(bankMask) {
case 0: break;
case 8: *(volatile u8 *)VRAM_CONTROL_D=VRAM_MAIN_BG_OFFSET_0; break;
case 12: *(volatile u8 *)VRAM_CONTROL_D=VRAM_MAIN_BG_OFFSET_1;
case 4: *(volatile u8 *)VRAM_CONTROL_C=VRAM_MAIN_BG_OFFSET_0; break;
case 14: *(volatile u8 *)VRAM_CONTROL_D=VRAM_MAIN_BG_OFFSET_2;
case 6: *(volatile u8 *)VRAM_CONTROL_C=VRAM_MAIN_BG_OFFSET_1;
case 2: *(volatile u8 *)VRAM_CONTROL_B=VRAM_MAIN_BG_OFFSET_0; break;
case 15: *(volatile u8 *)VRAM_CONTROL_D=VRAM_MAIN_BG_OFFSET_3;
case 7: *(volatile u8 *)VRAM_CONTROL_C=VRAM_MAIN_BG_OFFSET_2;
case 3: *(volatile u8 *)VRAM_CONTROL_B=VRAM_MAIN_BG_OFFSET_1;
case 1: *(volatile u8 *)VRAM_CONTROL_A=VRAM_MAIN_BG_OFFSET_0; break;
case 11: *(volatile u8 *)VRAM_CONTROL_A=VRAM_MAIN_BG_OFFSET_0; *(volatile u8 *)VRAM_CONTROL_B=VRAM_MAIN_BG_OFFSET_1; *(volatile u8 *)VRAM_CONTROL_D=VRAM_MAIN_BG_OFFSET_2; break;
case 13: *(volatile u8 *)VRAM_CONTROL_D=VRAM_MAIN_BG_OFFSET_2;
case 5: *(volatile u8 *)VRAM_CONTROL_A=VRAM_MAIN_BG_OFFSET_0; *(volatile u8 *)VRAM_CONTROL_C=VRAM_MAIN_BG_OFFSET_1; break;
case 9: *(volatile u8 *)VRAM_CONTROL_A=VRAM_MAIN_BG_OFFSET_0; *(volatile u8 *)VRAM_CONTROL_D=VRAM_MAIN_BG_OFFSET_1; break;
case 10: *(volatile u8 *)VRAM_CONTROL_B=VRAM_MAIN_BG_OFFSET_0; *(volatile u8 *)VRAM_CONTROL_D=VRAM_MAIN_BG_OFFSET_1; break;
case 0x70: *(volatile u8 *)VRAM_CONTROL_G=VRAM_MAIN_BG_OFFSET_3;
case 0x30: *(volatile u8 *)VRAM_CONTROL_F=VRAM_MAIN_BG_OFFSET_2;
case 0x10: *(volatile u8 *)VRAM_CONTROL_E=VRAM_MAIN_BG_OFFSET_0; break;
case 0x50: *(volatile u8 *)VRAM_CONTROL_G=VRAM_MAIN_BG_OFFSET_2; *(volatile u8 *)VRAM_CONTROL_E=VRAM_MAIN_BG_OFFSET_0; break;
case 0x60: *(volatile u8 *)VRAM_CONTROL_G=VRAM_MAIN_BG_OFFSET_1;
case 0x20: *(volatile u8 *)VRAM_CONTROL_F=VRAM_MAIN_BG_OFFSET_0; break;
case 0x40: *(volatile u8 *)VRAM_CONTROL_G=VRAM_MAIN_BG_OFFSET_0; break;
}
func_02004810(data_0215cd60[VRAM_ALLOCATION_LCDC]);
}

/* Map selected VRAM banks to main-engine OBJ memory and return released banks to LCDC. */
void func_02004aac(s32 bankMask) {
 data_0215cd60[VRAM_STATE_LCDC]=(data_0215cd60[VRAM_STATE_LCDC]|data_0215cd60[VRAM_STATE_MAIN_OBJ])&~bankMask;
 data_0215cd60[VRAM_STATE_MAIN_OBJ]=bankMask;
 switch(bankMask) {
 case 0: break;
 case VRAM_BANK_A|VRAM_BANK_B: *(volatile u8 *)0x04000241=0x8a;
 case VRAM_BANK_A: *(volatile u8 *)0x04000240=0x82; break;
 case VRAM_BANK_B: *(volatile u8 *)0x04000241=0x82; break;
 case VRAM_BANK_E|VRAM_BANK_F|VRAM_BANK_G: *(volatile u8 *)0x04000246=0x9a;
 case VRAM_BANK_E|VRAM_BANK_F: *(volatile u8 *)0x04000245=0x92;
 case VRAM_BANK_E: *(volatile u8 *)0x04000244=0x82; break;
 case VRAM_BANK_E|VRAM_BANK_G: *(volatile u8 *)0x04000246=0x92; *(volatile u8 *)0x04000244=0x82; break;
 case VRAM_BANK_F|VRAM_BANK_G: *(volatile u8 *)0x04000246=0x8a;
 case VRAM_BANK_F: *(volatile u8 *)0x04000245=0x82; break;
 case VRAM_BANK_G: *(volatile u8 *)0x04000246=0x82; break;
 }
 func_02004810(data_0215cd60[VRAM_STATE_LCDC]);
}

extern u16 data_0215cd60[];
/* Map the selected VRAM banks as main BG extended palettes and return displaced banks to LCDC. */
void func_02004bdc(u32 banks) {
    data_0215cd60[VRAM_STATE_LCDC] = (data_0215cd60[VRAM_STATE_LCDC] | data_0215cd60[VRAM_STATE_MAIN_BG_EXT_PALETTE]) & ~banks;
    data_0215cd60[VRAM_STATE_MAIN_BG_EXT_PALETTE] = banks;
    switch ((s32)banks) {
    case 0:
        *(volatile u32 *)GX_MAIN_DISPLAY_CONTROL &= ~GX_BG_EXT_PALETTE_ENABLE; break;
    case VRAM_BANK_E:
        *(volatile u32 *)GX_MAIN_DISPLAY_CONTROL |= GX_BG_EXT_PALETTE_ENABLE;
        *(volatile u8 *)GX_VRAM_CONTROL_E = VRAM_BG_EXT_PALETTE_SLOT_0; break;
    case VRAM_BANK_G:
        *(volatile u32 *)GX_MAIN_DISPLAY_CONTROL |= GX_BG_EXT_PALETTE_ENABLE;
        *(volatile u8 *)GX_VRAM_CONTROL_G = VRAM_BG_EXT_PALETTE_SLOT_1; break;
    case VRAM_BANK_FG:
        *(volatile u8 *)GX_VRAM_CONTROL_G = VRAM_BG_EXT_PALETTE_SLOT_1;
    case VRAM_BANK_F:
        *(volatile u8 *)GX_VRAM_CONTROL_F = VRAM_BG_EXT_PALETTE_SLOT_0;
        *(volatile u32 *)GX_MAIN_DISPLAY_CONTROL |= GX_BG_EXT_PALETTE_ENABLE; break;
    }
    func_02004810(data_0215cd60[VRAM_STATE_LCDC]);
}

