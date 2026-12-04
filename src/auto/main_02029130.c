/* 3 functions from 0x02029130 to 0x02029790 (main), found by ds-decomp. */
#include "common.h"

extern const char *func_020929f4(u8 *, s32);
extern s32 func_02092994(u8 *, s32);
extern s32 func_02026e9c(s32, const char *, char *);
extern char data_0214616c[];
extern s16 func_02026f38(char *);
extern u8 *func_0202e548(u32);
extern char data_02146168[];
extern u32 gLcgState[3];
typedef struct {u32 seed, multiplier, increment;} RandomState_020295f0;
static inline u16 RandomRange_020295f0(u16 max) {
    u32 value;
    gLcgState[0] = gLcgState[1] * gLcgState[0] + gLcgState[2];
    if (!max) {
        value = gLcgState[0] >> 16;
    } else {
        value = ((gLcgState[0] >> 16) * max) >> 16;
    }
    return value;
}
/* Parse battle-script "gr" and return a 3x3 grid cell index (or -1). */
s16 func_02029130(u8 *actor, u8 *parser) {
    const char *word = func_020929f4(parser, 0);
    if (func_02026e9c(2, word, data_02146168) != 0) {
        s16 kind = func_02026f38((char *)word);
        s16 row, col;
        func_02092994(parser, 0);
        row = (s16)func_02092994(parser, 0);
        col = (s16)func_02092994(parser, 0);
        switch (kind) {
        case 1:
            return (row - 1) * 3 + (col - 1);
        case 2: {
            s16 free_cells[3] = {0};
            s16 free_count = 0;
            s16 i;
            for (i = 0; i < 3; i++) {
                s32 cell = (row - 1) * 3 + i;
                u8 occupied = func_0202e548((u8)cell)[0x1c];
                if (occupied == 0) {
                    return (row - 1) * 3 + i;
                }
                if (occupied == 0) {
                    free_cells[free_count++] = cell;
                }
            }
            if (free_count == 0) {
                return -1;
            }
            if (free_count == 1) {
                return free_cells[0];
            }
            {
                s16 roll = RandomRange_020295f0(100);
                if (free_count == 2) {
                    if (roll < 50) {
                        return free_cells[0];
                    }
                    return free_cells[1];
                }
                if (free_count == 3) {
                    if (roll < 30) {
                        return free_cells[0];
                    }
                    if (roll < 60) {
                        return free_cells[1];
                    }
                    return free_cells[2];
                }
            }
            break;
        }
        case 3: {
            s16 free_cells[9] = {0};
            s16 free_count = 0;
            s16 i;
            for (i = 0; i < 9; i++) {
                if (func_0202e548((u8)i)[0x1c] == 0) {
                    free_cells[free_count++] = i;
                }
            }
            if (free_count == 0) {
                return -1;
            }
            if (free_count == 1) {
                return free_cells[0];
            }
            if (free_count >= 2) {
                s16 roll = RandomRange_020295f0(free_count);
                return free_cells[roll];
            }
            break;
        }
        case 4:
            return **(s8 **)(*(u8 **)(actor + 0x128) + 0x54);
        case 5: {
            s16 free_cells[9] = {0};
            s16 free_count = 0;
            s16 i;
            for (i = 0; i < 9; i++) {
                u8 *slot = func_0202e548((u8)i);
                if (slot[0x1c] == 0 && *(u32 *)(slot + 0x10) != 0) {
                    free_cells[free_count++] = i;
                }
            }
            if (free_count == 0) {
                return -1;
            }
            if (free_count == 1) {
                return free_cells[0];
            }
            if (free_count >= 2) {
                s16 roll = RandomRange_020295f0(free_count);
                return free_cells[roll];
            }
            break;
        }
        case 6: {
            s16 free_cells[9] = {0};
            s16 free_count = 0;
            s16 i;
            for (i = 0; i < 9; i++) {
                u8 *slot = func_0202e548((u8)i);
                if (slot[0x1c] == 0 && *(u32 *)(slot + 0x10) != 0) {
                    free_cells[free_count++] = i;
                }
            }
            if (free_count == 0) {
                return -1;
            }
            if (free_count == 1) {
                return (free_cells[0] / 3) * 3 + (col - 1);
            }
            if (free_count >= 2) {
                s16 roll = RandomRange_020295f0(free_count);
                return (free_cells[roll] / 3) * 3 + (col - 1);
            }
            break;
        }
        }
    }
    return -1;
}

/* Read three value/weight pairs and return a weighted random value, or -1. */
s32 func_020295f0(u8 *actor, u8 *parser) {
    s32 defaultValue = 0;
    s16 firstValue = func_02092994(parser, defaultValue);
    s16 firstWeight = func_02092994(parser, defaultValue);
    s16 secondValue = func_02092994(parser, defaultValue);
    s16 secondWeight = func_02092994(parser, defaultValue);
    s16 thirdValue = func_02092994(parser, defaultValue);
    s16 thirdWeight = func_02092994(parser, defaultValue);
    s16 totalWeight = (firstWeight + secondWeight) + thirdWeight;
    s16 roll;
    if (totalWeight > 0) {
        roll = RandomRange_020295f0(totalWeight) + 1;
        if (roll > 0 && roll <= firstWeight) {
            return firstValue;
        }
        if (firstWeight < roll && roll <= (firstWeight + secondWeight)) {
            return secondValue;
        }
        if ((firstWeight + secondWeight) < roll && roll <= ((firstWeight + secondWeight) + thirdWeight)) {
            return thirdValue;
        }
    }
    return -1;
}

#pragma push
#pragma opt_scheduling off
/* Parse a battle-script "fel" command and set its one-based flag in the actor state. */
s32 func_02029704(u8 *actor, u8 *parser) {
    u8 *actorState = *(u8 **)(actor + 0x12c);
    const char *command = func_020929f4(parser, 0);
    if (func_02026e9c(3, command, data_0214616c) != 0) {
        s16 flagIndex;
        func_02092994(parser, 0);
        flagIndex = (s16)func_02092994(parser, 0);
        func_02092994(parser, 0);
        actorState[0x22] |= (u8)(1 << (flagIndex - 1));
        return 0;
    }
    return 1;
}
#pragma pop
