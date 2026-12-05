/* 17 functions from 0x0202FB50 to 0x02030878 (main), found by ds-decomp. */
#include "common.h"
#include "battle_cell_trap.h"

extern u8 *data_02160204;
extern u32 data_02155c3c;
extern void *func_0210c594(s32, u32);
extern void func_021167ac(void *, s32);
extern void func_020305b0(void *, void *);
extern void func_0210c5dc(void *);
extern void linked_list_remove(void *, void *);
extern void func_021167f0(void *, void *);
extern void *func_02030630(u8 *, u16);
extern void *func_0203053c(void);
extern u8 *func_02021f10(s32);
extern u8 *func_0202fa9c(void);
extern void func_0203017c(s32,void *,u16,s32);
extern void *func_021092d8(void *);
extern void func_021093b0(void *);
extern char data_02146204[];
extern char data_0214621c[];
extern char data_02146234[];
extern void func_02005e80(char *, const char *);
extern s32 func_02092ab0(void *, u16);
extern s32 func_02092994(void *, s32);
extern void func_020d85f4(void *);
extern u32 func_020d865c(void *);
/* Load a battle-stat record from _User/_Enemy/_Boss.csv into a new unit blob. */
void *func_0202fb50(u32 id, s32 skip_extra) {
    u16 affinities[10];
    u16 drops[8];
    char path[0x30];
    void *file;
    u8 *unit = NULL;
    u16 i;

    if (id != 0 && id < 9) {
        func_02005e80(path, data_02146204);
    } else if (id > 100 && id < 0xea5f) {
        func_02005e80(path, data_0214621c);
    } else if (id > 0xea60 && id < 0xea60 + 100) {
        func_02005e80(path, data_02146234);
    }

    file = func_021092d8(path);
    if (func_02092ab0(file, (u16)id) != -1) {
        unit = func_0202fa9c();
        unit[0] = 0;
        *(u16 *)(unit + 0x34) = func_02092994(file, 0);
        *(s32 *)(unit + 8) = *(s32 *)(unit + 4) = (s16)func_02092994(file, 0);
        *(s16 *)(unit + 0xc) = func_02092994(file, 0);
        *(s16 *)(unit + 0xe) = *(s16 *)(unit + 0xc);
        *(u16 *)(unit + 0x10) = func_02092994(file, 0);
        *(u16 *)(unit + 0x12) = func_02092994(file, 0);
        *(u16 *)(unit + 0x14) = func_02092994(file, 0);
        *(u16 *)(unit + 0x16) = func_02092994(file, 0);
        *(u16 *)(unit + 0x18) = func_02092994(file, 0);
        *(u16 *)(unit + 0x1a) = func_02092994(file, 0);
        *(u8 *)(unit + 0x36) = func_02092994(file, 0);
        for (i = 0; i < 8; i++) {
            *(u8 *)(unit + 0x37 + i) = func_02092994(file, 0);
        }
        if ((id > 100 && id < 0xea5f) || (id > 0xea60 && id < 0xea60 + 100)) {
            *(u8 *)(unit + 0x3f) = func_02092994(file, 0);
            *(u32 *)(unit + 0x8c) = func_02092994(file, 0);
            *(u16 *)(unit + 0x40) = func_02092994(file, 0);
            *(u16 *)(unit + 0x42) = func_02092994(file, 0);
            *(u16 *)(unit + 0x44) = func_02092994(file, 0);
            *(u16 *)(unit + 0x46) = func_02092994(file, 0);
            *(u16 *)(unit + 0x48) = func_02092994(file, 0);
            *(u16 *)(unit + 0x4a) = func_02092994(file, 0);
            *(u16 *)(unit + 0x4c) = func_02092994(file, 0);
            *(u32 *)(unit + 0x50) = func_02092994(file, 0);
            *(u8 *)(unit + 0x54) = func_02092994(file, 0);
            *(u16 *)(unit + 0x56) = func_02092994(file, 0);
            *(u16 *)(unit + 0x58) = func_02092994(file, 0);
            *(u8 *)(unit + 0x64) = func_02092994(file, 0);
            *(u16 *)(unit + 0x74) = func_02092994(file, 0);
            *(u32 *)(unit + 0x80) = (u16)func_02092994(file, 0);
            if (skip_extra == 0) {
                affinities[0] = func_02092994(file, 0);
                affinities[3] = func_02092994(file, 0);
                affinities[1] = func_02092994(file, 0);
                affinities[4] = func_02092994(file, 0);
                affinities[2] = func_02092994(file, 0);
                affinities[5] = func_02092994(file, 0);
                func_020d85f4(affinities);
                drops[0] = func_02092994(file, 0);
                drops[2] = func_02092994(file, 0);
                drops[1] = func_02092994(file, 0);
                drops[3] = func_02092994(file, 0);
                *(u32 *)(unit + 0x88) = func_020d865c(drops);
            }
        } else {
            func_02092994(file, 0);
            func_02092994(file, 0);
            *(u16 *)(unit + 0x56) = func_02092994(file, 0);
            func_02092994(file, 0);
            func_02092994(file, 0);
        }
        *(s32 *)(unit + 8) = *(s32 *)(unit + 4) = (s16)*(s32 *)(unit + 4);
        *(u16 *)(unit + 0xc) = *(s16 *)(unit + 0xc);
        *(u16 *)(unit + 0xe) = *(s16 *)(unit + 0xc);
        *(s16 *)(unit + 0x28) = *(s16 *)(unit + 0x10) + *(s16 *)(unit + 0x1c);
        *(s16 *)(unit + 0x2a) = *(s16 *)(unit + 0x12) + *(s16 *)(unit + 0x1e);
        *(s16 *)(unit + 0x2c) = *(s16 *)(unit + 0x14) + *(s16 *)(unit + 0x20);
        *(s16 *)(unit + 0x2e) = *(s16 *)(unit + 0x16) + *(s16 *)(unit + 0x22);
        *(s32 *)(unit + 0x30) = *(s16 *)(unit + 0x18);
        *(s32 *)(unit + 0x78) = 0;
        *(s32 *)(unit + 0x70) = 1;
        *(void **)(unit + 0xa0) = func_0203053c();
    }
    if (file != NULL) {
        func_021093b0(file);
    }
    return unit;
}

void *func_0202ffb0(s32 partyMemberId) {
 /* Create battle stats from a party member, applying equipment bonuses and totals. */
 u8 *battleUnit;
 u8 *partyMember;
 s32 zero=0;
 u16 resistanceIndex;
 partyMember=func_02021f10(partyMemberId);
 if(partyMember) {
 battleUnit=func_0202fa9c();
 battleUnit[0]=0;
 *(u16 *)(battleUnit+0x34)=partyMember[0x43];
 *(s32 *)(battleUnit+4)=*(s16 *)(partyMember+0x10);
 *(s32 *)(battleUnit+8)=(s16)(*(u16 *)(partyMember+0x12)+*(s16 *)(partyMember+0x24));
 *(u16 *)(battleUnit+0xc)=*(u16 *)(partyMember+0x14);
 *(u16 *)(battleUnit+0xe)=*(u16 *)(partyMember+0x16)+*(s16 *)(partyMember+0x26);
*(u16 *)(battleUnit+16)=*(u16 *)(partyMember+24);
*(u16 *)(battleUnit+18)=*(u16 *)(partyMember+26);
*(u16 *)(battleUnit+20)=*(u16 *)(partyMember+28);
*(u16 *)(battleUnit+22)=*(u16 *)(partyMember+30);
*(u16 *)(battleUnit+24)=*(u16 *)(partyMember+32);
*(u16 *)(battleUnit+26)=*(u16 *)(partyMember+34);
*(s8 *)(battleUnit+0x36)=*(s8 *)(partyMember+0x45);
 for(resistanceIndex=0;resistanceIndex<8;resistanceIndex++) *(s8 *)(battleUnit+0x37+resistanceIndex)=*(s8 *)(partyMember+0x46+resistanceIndex);
 func_0203017c(zero,battleUnit,*(u16 *)(partyMember+0x38),zero);
 func_0203017c(zero,battleUnit,*(u16 *)(partyMember+0x3a),zero);
 if(*(u16 *)(partyMember+0x3c)) func_0203017c(zero,battleUnit,*(u16 *)(partyMember+0x3c),zero);
 if(*(u16 *)(partyMember+0x3e)) func_0203017c(0,battleUnit,*(u16 *)(partyMember+0x3e),0);
 if(*(u16 *)(partyMember+0x40)) func_0203017c(0,battleUnit,*(u16 *)(partyMember+0x40),0);
*(s16 *)(battleUnit+40)=*(s16 *)(battleUnit+16)+*(s16 *)(battleUnit+28);
*(s16 *)(battleUnit+42)=*(s16 *)(battleUnit+18)+*(s16 *)(battleUnit+30);
*(s16 *)(battleUnit+44)=*(s16 *)(battleUnit+20)+*(s16 *)(battleUnit+32);
*(s16 *)(battleUnit+46)=*(s16 *)(battleUnit+22)+*(s16 *)(battleUnit+34);
*(s32 *)(battleUnit+0x30)=(s16)(*(s16 *)(battleUnit+0x18)+*(s16 *)(battleUnit+0xa6));
*(s16 *)(battleUnit+0xba)=*(s16 *)(battleUnit+0x1a)+*(s16 *)(battleUnit+0xa8);
*(s32 *)(battleUnit+0x70)=1;
*(u16 *)(battleUnit+0x5a)=*(u16 *)(partyMember+0x34);
*(void **)(battleUnit+0xa0)=func_0203053c();
return battleUnit;
}
return 0;
}

extern char data_0214624c[];
extern char data_02146264[];
extern char data_02146278[];
extern void *func_021092d8(void *);
extern s32 func_020f685c(void *, s32);
extern s32 func_02109444(void *);
extern void func_021093b0(void *);
extern void func_021093f0(void *);
/* Add the selected equipment CSV bonuses to either supported stat-record layout. */
void func_0203017c(s32 alternateLayout, void *stats, u16 equipmentId, s32 unused) {
    u8 *alternateStats;
    void *csv;
    u8 *battleStats;
    u16 resistanceIndex;

    csv = NULL;
    alternateStats = NULL;
    battleStats = NULL;

    if (equipmentId == 0) {
        return;
    }

    if (alternateLayout == 0) {
        battleStats = (u8 *)stats;
    } else {
        alternateStats = (u8 *)stats;
    }

    if (equipmentId >= EQUIPMENT_WEAPON_FIRST && equipmentId <= EQUIPMENT_WEAPON_LAST) {
        csv = func_021092d8(data_0214624c);
    } else if (equipmentId >= EQUIPMENT_ARMOR_FIRST && equipmentId <= EQUIPMENT_ARMOR_LAST) {
        csv = func_021092d8(data_02146264);
    } else if (equipmentId >= EQUIPMENT_ACCESSORY_FIRST && equipmentId <= EQUIPMENT_ACCESSORY_LAST) {
        csv = func_021092d8(data_02146278);
    }

    if (csv == NULL) {
        return;
    }

    while (1) {
        if (equipmentId == func_020f685c(csv, 0)) {
            break;
        }
        if (func_02109444(csv) == 0) {
            func_021093b0(csv);
            return;
        }
    }

    func_021093f0(csv);
    func_021093f0(csv);
    func_021093f0(csv);
    func_021093f0(csv);
    func_021093f0(csv);

    if (alternateLayout == 0) {
        func_021093f0(csv);
        func_021093f0(csv);
        *(s16 *)(battleStats + 0x1c) += (s16)func_020f685c(csv, 0);
        *(s16 *)(battleStats + 0x1e) += (s16)func_020f685c(csv, 0);
        *(s16 *)(battleStats + 0x20) += (s16)func_020f685c(csv, 0);
        *(s16 *)(battleStats + 0x22) += (s16)func_020f685c(csv, 0);
        *(s16 *)(battleStats + 0xa6) += (s16)func_020f685c(csv, 0);
        *(s16 *)(battleStats + 0xa8) += (s16)func_020f685c(csv, 0);
        for (resistanceIndex = 0; resistanceIndex < 8; resistanceIndex++) {
            *(s16 *)(battleStats + resistanceIndex * 2 + 0xaa) += (s16)func_020f685c(csv, 0);
        }
        *(s16 *)(battleStats + 0x24) = 0;
    } else {
        *(s16 *)(alternateStats + 0x24) += (s16)func_020f685c(csv, 0);
        *(s16 *)(alternateStats + 0x26) += (s16)func_020f685c(csv, 0);
        *(s16 *)(alternateStats + 0x28) += (s16)func_020f685c(csv, 0);
        *(s16 *)(alternateStats + 0x2c) += (s16)func_020f685c(csv, 0);
        *(s16 *)(alternateStats + 0x2a) += (s16)func_020f685c(csv, 0);
        *(s16 *)(alternateStats + 0x2e) += (s16)func_020f685c(csv, 0);
        *(s16 *)(alternateStats + 0x30) += (s16)func_020f685c(csv, 0);
        *(s16 *)(alternateStats + 0x32) += (s16)func_020f685c(csv, 0);
    }

    if (csv != NULL) {
        func_021093b0(csv);
    }
}

void func_02030468(u8 *unit, u32 eventCode) {
    /* Apply event-dependent gauge gains, cap at full charge, or spend one full charge. */
    if (unit == NULL) {
        return;
    }
    switch (eventCode) {
        case 1:
            if (data_02160204[BATTLE_GAUGE_ENABLED] != 0) {
                *(s16 *)(unit + BATTLE_UNIT_GAUGE) += 3;
            }
            break;
        case 0:
            if (data_02160204[BATTLE_GAUGE_ENABLED] != 0) {
                *(s16 *)(unit + BATTLE_UNIT_GAUGE) += 2;
            }
            break;
        case 2:
            if (data_02160204[BATTLE_GAUGE_ENABLED] != 0) {
                *(s16 *)(unit + BATTLE_UNIT_GAUGE) += 1;
            }
            break;
        case 5:
            if (data_02160204[BATTLE_GAUGE_ENABLED] != 0) {
                *(s16 *)(unit + BATTLE_UNIT_GAUGE) += 1;
            }
            break;
    }
    if (*(s16 *)(unit + BATTLE_UNIT_GAUGE) > BATTLE_GAUGE_FULL) {
        *(s16 *)(unit + BATTLE_UNIT_GAUGE) = BATTLE_GAUGE_FULL;
    }
    if (eventCode == BATTLE_GAUGE_SPEND_EVENT) {
        *(s16 *)(unit + BATTLE_UNIT_GAUGE) -= BATTLE_GAUGE_FULL;
        if (*(s16 *)(unit + BATTLE_UNIT_GAUGE) < 0) {
            *(s16 *)(unit + BATTLE_UNIT_GAUGE) = 0;
        }
    }
}

s32 func_02030528(u8 *arg0, u32 arg1) {
    return (*(u32 *)(arg0 + 0x78) & arg1) ? 1 : 0;
}

/* Allocate an empty status-icon container with links after each icon's ID. */
void *func_0203053c(void) {
    u8 *statusIcons = (u8 *)func_0210c594(BATTLE_STATUS_ICON_CONTAINER_BYTES, data_02155c3c);
    func_021167ac(statusIcons + BATTLE_STATUS_ICON_LIST, BATTLE_STATUS_ICON_LINK_OFFSET);
    statusIcons[BATTLE_STATUS_ICON_COUNT] = 0;
    return statusIcons;
}

void func_02030574(u8 *statusIcons) {
    /* Remove every status icon and free its owning container. */
    void *iconNode;
    while ((iconNode = *(void **)(statusIcons + BATTLE_STATUS_ICON_LIST)) != NULL) {
        func_020305b0(statusIcons, iconNode);
    }
    if (statusIcons != NULL) {
        func_0210c5dc(statusIcons);
    }
}

void func_020305b0(void *container, void *iconNode) {
    /* Unlink and free a status icon, decrementing its container's icon count. */
    u8 *statusIcons = (u8 *)container;
    if (iconNode == NULL) {
        return;
    }
    statusIcons[BATTLE_STATUS_ICON_COUNT]--;
    linked_list_remove(statusIcons + BATTLE_STATUS_ICON_LIST, iconNode);
    if (iconNode != NULL) {
        func_0210c5dc(iconNode);
    }
}

/* Append a status icon only if its ID is absent, then increment the icon count. */
void func_020305e4(u8 *statusIcons, u16 iconId) {
    u16 *iconNode;
    if (func_02030630(statusIcons, iconId) != NULL) {
        return;
    }
    iconNode = (u16 *)func_0210c594(0xc, data_02155c3c);
    *iconNode = iconId;
    func_021167f0(statusIcons + 8, iconNode);
    statusIcons[4]++;
}

extern void linked_list_remove(void *, void *);
extern void func_021167f0(void *, void *);
extern void *func_02030630(u8 *, u16);
/* Find the first status icon with the requested ID. */
void *func_02030630(u8 *statusIcons, u16 iconId) {
    u8 *icon = *(u8 **)(statusIcons + BATTLE_STATUS_ICON_LIST);
    if (icon != NULL) {
        do {
            if (*(u16 *)icon == iconId) {
                return icon;
            }
            icon = *(u8 **)(icon + BATTLE_STATUS_ICON_NEXT);
        } while (icon != NULL);
    }
    return NULL;
}

void *func_0203065c(u8 *unit, u16 buffId) {
    /* Allocate a zeroed buff record and append it to the unit's buff list. */
    u16 *buff = (u16 *)func_0210c594(0x10, data_02155c3c);
    *buff = buffId;
    func_021167f0(unit + BATTLE_UNIT_BUFF_LIST, buff);
    return buff;
}

extern u8 *data_02160244;
extern void func_0202e874(void *);
/* Find the first buff record with the requested ID in a unit's buff list. */
void *func_02030698(u8 *unit, u16 buffId) {
    u8 *buff = *(u8 **)(unit + BATTLE_UNIT_BUFF_LIST);
    if (buff != NULL) {
        do {
            if (*(u16 *)buff == buffId) {
                return buff;
            }
            buff = *(u8 **)(buff + BATTLE_BUFF_NEXT);
        } while (buff != NULL);
    }
    return NULL;
}

/* Remove and free a unit's buff record with the requested ID, if present. */
void func_020306c4(u8 *unit, u16 buffId) {
    void *buff = func_02030698(unit, buffId);
    if (buff == NULL) {
        return;
    }
    linked_list_remove(unit + BATTLE_UNIT_BUFF_LIST, buff);
    if (buff != NULL) {
        func_0210c5dc(buff);
    }
}

/* Update a unit's buff adjustments, creating the keyed buff record if necessary. */
void func_020306f8(u8 *unit, u16 buffId, s16 percentAdjustment, s16 flatAdjustment, s16 unk_06) {
    u8 *buff = (u8 *)func_02030698(unit, buffId);
    if (buff != NULL) {
        *(s16 *)(buff + BATTLE_BUFF_PERCENT) = percentAdjustment;
        *(s16 *)(buff + BATTLE_BUFF_FLAT) = flatAdjustment;
        *(s16 *)(buff + BATTLE_BUFF_UNK_06) = unk_06;
        return;
    }
    buff = (u8 *)func_0203065c(unit, buffId);
    *(s16 *)(buff + BATTLE_BUFF_PERCENT) = percentAdjustment;
    *(s16 *)(buff + BATTLE_BUFF_FLAT) = flatAdjustment;
    *(s16 *)(buff + BATTLE_BUFF_UNK_06) = unk_06;
}

/* Clear expired grid traps, or traps whose owner state field 0x70 is zero. */
void func_02030748(s32 cleanupMode) {
    u16 cellIndex;
    if (cleanupMode == CELL_TRAP_TICK_DURATION) {
        for (cellIndex = 0; cellIndex < CELL_TRAP_PLAYER_GRID_CELLS; cellIndex++) {
            u8 *cell = *(u8 **)(data_02160244 + cellIndex * 4 + CELL_TRAP_GRID_CELLS);
            if ((cell[CELL_TRAP_FLAGS] & CELL_TRAP_ACTIVE) && !(cell[CELL_TRAP_FLAGS] & CELL_TRAP_PERSISTENT)) {
                *(s16 *)(cell + CELL_TRAP_DURATION) -= 1;
                if (*(s16 *)(cell + CELL_TRAP_DURATION) < 0) {
                    func_0202e874(cell);
                }
            }
        }
    } else if (cleanupMode == CELL_TRAP_CHECK_OWNER) {
        for (cellIndex = 0; cellIndex < CELL_TRAP_PLAYER_GRID_CELLS; cellIndex++) {
            u8 *cell = *(u8 **)(data_02160244 + cellIndex * 4 + CELL_TRAP_GRID_CELLS);
            u8 *owner = *(u8 **)(cell + CELL_TRAP_OWNER);
            if (owner != NULL) {
                u8 *ownerState = *(u8 **)(owner + CELL_TRAP_OWNER_STATE);
                if (*(u32 *)(ownerState + CELL_TRAP_OWNER_STATE_FIELD_70) == 0) {
                    func_0202e874(cell);
                }
            }
        }
    }
}

/* Test whether a player-grid cell contains an active trap owned by the party. */
s32 func_02030808(u32 cellIndex) {
    if (cellIndex <= CELL_TRAP_PLAYER_GRID_CELLS - 1) {
        u8 *cell = *(u8 **)(data_02160244 + cellIndex * 4 + CELL_TRAP_GRID_CELLS);
        if ((cell[CELL_TRAP_FLAGS] & CELL_TRAP_ACTIVE) && !(cell[CELL_TRAP_FLAGS] & CELL_TRAP_ENEMY_OWNER)) {
            return 1;
        }
    }
    return 0;
}

s32 func_02030844(u32 cellIndex) {
    /* Test whether a player-grid cell contains any active trap. */
    if (cellIndex <= CELL_TRAP_PLAYER_GRID_CELLS - 1) {
        u8 *cell = *(u8 **)(data_02160244 + cellIndex * 4 + CELL_TRAP_GRID_CELLS);
        if (cell[CELL_TRAP_FLAGS] & CELL_TRAP_ACTIVE) {
            return 1;
        }
    }
    return 0;
}

