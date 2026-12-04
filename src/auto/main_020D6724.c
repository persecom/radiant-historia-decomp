/* 6 functions from 0x020D655C to 0x020D708C (main), found by ds-decomp. */
#include "common.h"

extern const char data_021513a8[];
extern u8 *data_02160204;

extern void func_02005e80(char *, const char *, ...);
extern void *func_021092d8(char *);
extern s32 func_02092994(void *, s32);
extern void func_020bd2fc(u32, u16, u8, u8);
extern void func_021093b0(void *);
extern void func_020bd574(void);

/* Initialize the three party slots from debug CSV values or configured overrides. */
void func_020d6724(void) {
    char csvPath[DEBUG_PARTY_PATH_BYTES];
    void *csv;
    u16 slotIndex;
    func_02005e80(csvPath, data_021513a8);
    csv = func_021092d8(csvPath);
    for (slotIndex = 0; slotIndex < DEBUG_PARTY_SLOT_COUNT; slotIndex++) {
        u16 csvCharacter = func_02092994(csv, 0);
        s8 overrideCharacter = data_02160204[slotIndex + DEBUG_PARTY_OVERRIDE_CHARACTERS];
        if (overrideCharacter == 0) {
            if (csvCharacter != 0) {
                func_020bd2fc((u8)slotIndex, 1, (u8)(csvCharacter - 1), 0);
            } else if (csvCharacter == 0) {
                func_020bd2fc((u8)slotIndex, 0, (u8)csvCharacter, 0);
            }
        } else {
            func_020bd2fc((u8)slotIndex, 1, (u8)(overrideCharacter - 1), 0);
        }
    }
    if (csv != NULL) {
        func_021093b0(csv);
    }
    func_020bd574();
}
