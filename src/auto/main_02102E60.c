/* 10 functions from 0x02102E60 to 0x02103DC8 (main), found by ds-decomp. */
#include "common.h"
#include "scene_prop_spawn.h"
#include "csv_lookup.h"

extern u8 *data_02160c74;

extern char data_021556b8[];
extern u8 *data_02160200;
extern void func_02005e80(char *, char *, ...);
extern void *func_021092d8(char *);
extern s32 func_021093f0(void *);
extern s32 func_02092994(void *, s32);
extern s32 func_02109444(void *);
extern void func_021093b0(void *);

/* Spawn field objects for the current scene from the chapter-grouped spawn tables, gated by story flags. */
s32 spawn_scene_objects(void)
{
    typedef struct {
        s8 anim_mode;
        u8 pad01[3];
        s32 anim_id;
        u8 anim_value;
        u8 pad09;
        s16 scene;
        s16 angle;
        u16 pad0e;
        s32 x;
        s32 z;
        s8 kind;
        u8 pad19[3];
        s32 required;
        s32 excluded;
        s32 param;
        s32 alternate;
        s8 mode;
        s8 value;
        s8 field2e;
        s8 field2f;
        u32 field30;
    } Entry;
    extern u8 *data_02160204;
    extern u8 *data_02160200;
    extern u8 gSceneSpawnTableEarly[];
    extern u8 gSceneSpawnTableMid[];
    extern u8 gSceneSpawnTableLate[];
    extern void *func_02046f90(u16, u16);
    extern void *func_020e9fe8(void *, u16);
    extern s32 func_020f62f4(s32, s32);
    extern void func_02052240(u8 *);
    extern void func_0205440c(u8 *, s32);
    extern void func_020477dc(void *, s32, s32);
    s32 no_flag;
    u32 one;
    Entry *entry;
    s16 i;
    s32 group;
    s16 count;
    u8 *obj;
    s32 object_id;
    s32 instance;
    s32 scene;
    s32 first_id;
    s32 other_id;
    s32 small_id;
    s32 lower;
    s32 hide_id;
    s32 upper;
    s32 special;
    s32 flag, v, anim;
    u32 mask, type;
    u8 *state;
    u8 *secondary;
    Entry *table;
    i = 0;
    scene = *(u16 *)(data_02160204 + 0x72);
    count = i;
    one = 1;
    group = (scene - 1) / 20 + 1;
    if (group >= 1 && group < 11) {
        entry = (Entry *)gSceneSpawnTableEarly;
    } else if (group >= 11 && group < 21) {
        entry = (Entry *)gSceneSpawnTableMid;
    } else {
        entry = (Entry *)gSceneSpawnTableLate;
    }
    special = 5301;
    no_flag = -1;
    first_id = special - 300;
    small_id = 500 - no_flag;
    other_id = special - 220;
    hide_id = special + 254;
    lower = 6000 - 1000;
    upper = 6000 - 1000;
    do {
        if (scene != entry->scene || data_02160204[0x7a] != 0) {
            goto next_record;
        }
        if (entry->kind == 0) {
            object_id = first_id;
            instance = count + 0x5dd;
        } else if (entry->kind == 1) {
            object_id = special;
            instance = count + 0x672;
        }
        count++;
        *(s32 *)(data_02160200 + 0x168) = entry->param;
        flag = entry->required;
        if (flag != no_flag) {
            mask = one << (flag % 32);
            if ((((u32 *)data_02160200)[flag / 32] & mask) == 0) {
                goto next_record;
            }
        }
        flag = entry->excluded;
        if (flag != no_flag) {
            mask = one << (flag % 32);
            if (((u32 *)data_02160200)[flag / 32] & mask) {
                goto next_record;
            }
        }
        obj = func_02046f90((u16)object_id, (u16)instance);
        if (object_id != 2000) {
            secondary = func_020e9fe8((void *)(special + 700), (u16)(instance + 0xbb9));
            *(s32 *)(secondary + 0x1c) = 0;
            *(s32 *)(secondary + 0x20) = 0;
            *(s32 *)(secondary + 0x24) = 0x32000;
            *(u32 *)(secondary + 0x18) &= ~1U;
        }
        *(u16 *)(obj + 0x92) = (u16)func_020f62f4(entry->angle, one);
        v = func_020f62f4(entry->x, 0);
        *(s32 *)(obj + 0) = v;
        *(s32 *)(obj + 0x18) = v;
        v = func_020f62f4(entry->z, 0);
        *(s32 *)(obj + 8) = v;
        *(s32 *)(obj + 0x20) = v;
        if (entry->anim_mode == 0) {
            anim = entry->anim_id;
            if (anim > 0 && anim <= 100) {
                *(u16 *)(*(u8 **)(obj + 0xb0) + 0xe) = 0;
            } else if (anim > 200 && anim <= 300) {
                *(u16 *)(*(u8 **)(obj + 0xb0) + 0xe) = 5;
            } else if (anim > 300 && anim <= 500) {
                *(u16 *)(*(u8 **)(obj + 0xb0) + 0xe) = one;
            } else if (anim > 500 && anim <= 700) {
                *(u16 *)(*(u8 **)(obj + 0xb0) + 0xe) = 2;
            } else if (anim > 700 && anim <= 800) {
                *(u16 *)(*(u8 **)(obj + 0xb0) + 0xe) = 3;
            } else {
                *(u16 *)(*(u8 **)(obj + 0xb0) + 0xe) = 0;
            }
            *(u16 *)(*(u8 **)(obj + 0xb0) + 0x10) = (u16)entry->anim_id;
            *(u16 *)(*(u8 **)(obj + 0xb0) + 0x12) = entry->anim_value;
        } else if (entry->anim_mode == 1) {
            *(u16 *)(*(u8 **)(obj + 0xb0) + 0xe) = 4;
            *(u16 *)(*(u8 **)(obj + 0xb0) + 0x10) = (u16)entry->anim_id;
            *(u16 *)(*(u8 **)(obj + 0xb0) + 0x12) = one;
        } else {
            *(u16 *)(*(u8 **)(obj + 0xb0) + 0xe) = 5;
            *(u16 *)(*(u8 **)(obj + 0xb0) + 0x10) = (u16)entry->anim_id;
            *(u16 *)(*(u8 **)(obj + 0xb0) + 0x12) = entry->anim_value;
        }
    anim_done:
        *(u16 *)(*(u8 **)(obj + 0xb0) + 0xa) = one;
        func_02052240(obj);
        type = *(u16 *)(obj + 0x8e);
        if (type != special && type != 2000 && type != other_id && type != small_id) {
            object_id = 0;
            if (type > (u32)lower && type < 6000) {
                v = *(u32 *)(obj + 0x80) | 0x400;
                *(u32 *)(obj + 0x80) = v | 2;
            }
        } else {
            switch (entry->mode) {
            default:
            case 0:
                obj[0x9d] = 0;
                *(s32 *)*(u8 **)(obj + 0xb0) = 0;
                break;
            case 1:
                obj[0x9d] = entry->value;
                break;
            case 2:
                *(s32 *)*(u8 **)(obj + 0xb0) = (s32)entry->value * 4096;
                break;
            }
            v = entry->field2e;
            obj[0xce] = (u8)v;
            if ((v & 0xff) == 3) {
                *(u16 *)(*(u8 **)(obj + 0xb0) + 0x14) = (u16)entry->alternate;
                state = data_02160200;
                flag = *(s32 *)(state + 0x168);
                mask = one << (flag % 32);
                if (((u32 *)state)[flag / 32] & mask) {
                    func_0205440c(obj, one);
                } else {
                    flag = entry->alternate;
                    if (flag != no_flag) {
                        mask = one << (flag % 32);
                        if (((u32 *)state)[flag / 32] & mask) {
                            func_0205440c(obj, one);
                        } else {
                            *(u32 *)(obj + 0xac) |= 0x80000;
                            func_0205440c(obj, 0);
                        }
                    }
                    if (data_02160200 != NULL) {
                        *(u16 *)(*(u8 **)(obj + 0xb0) + 0x22) = (u16)*(s32 *)(data_02160200 + 0x168);
                    }
                }
            }
            obj[0xcf] = entry->field2f;
        }
        if (data_02160200 != NULL) {
            *(u16 *)(*(u8 **)(obj + 0xb0) + 0x22) = (u16)*(s32 *)(data_02160200 + 0x168);
        }
        if (*(u16 *)(obj + 0x8e) == hide_id) {
            func_0205440c(obj, 0);
        }
        *(u32 *)(obj + 0x58) = 0x1000;
        type = *(u16 *)(obj + 0x8e);
        if (type > 1000 && type < (u32)upper) {
            func_020477dc(obj, 2, 0);
        } else if (type != 0 && type < 700) {
            func_020477dc(obj, 2, 0);
        } else {
            func_020477dc(obj, 0, 0);
        }
        flag = entry->param;
        mask = one << (flag % 32);
        if (((u32 *)data_02160200)[flag / 32] & mask) {
            func_020477dc(obj, 2, 0);
        }
    next_record:
        i++;
        if (group >= 1 && group < 11) {
            entry = (Entry *)(gSceneSpawnTableEarly + (s32)i * 0x34);
        } else if (group >= 11 && group < 21) {
            entry = (Entry *)(gSceneSpawnTableMid + (s32)i * 0x34);
        } else {
            entry = (Entry *)(gSceneSpawnTableLate + (s32)i * 0x34);
        }
    } while (entry->anim_id != no_flag);
    return 1;
}

/* Spawn actors and their effects for the current scene, applying story flag and behavior settings. */
s32 func_0210344c(void)
{
    extern u8 *data_02160204;
    extern u8 *data_02160200;
    extern u8 data_02152fa0[];
    extern u8 data_02153388[];
    extern u8 data_02152d48[];
    extern void *func_02046f90(u16, u16);
    extern void *func_020e9fe8(void *, u16);
    extern s32 func_020f62f4(s32, s32);
    extern void func_02052240(u8 *);
    extern void func_0205440c(u8 *, s32);
    extern void func_020477dc(void *, s32, s32);
    s32 noFlag;
    u32 enabled;
    s32 instanceId;
    SceneActorSpawnEntry *entry;
    s16 recordIndex;
    s32 chapterGroup;
    u8 *actor;
    s32 zero;
    s16 sceneActorCount;
    s32 sceneId;
    s32 specialActorId, alternateActorId, actorId, storyFlag, convertedValue;
    u32 flagMask;
    u8 *storyState;
    u8 *effect;
    u8 *sceneState;
    SceneActorSpawnEntry *spawnTable;
    recordIndex = 0;
    sceneState = data_02160204;
    sceneId = *(u16 *)(sceneState + 0x72);
    zero = recordIndex;
    chapterGroup = (sceneId - 1) / 20 + 1;
    sceneActorCount = recordIndex;
    enabled = 1;
    if (sceneState[0x7a] == 1) {
        return 1;
    }
    if (chapterGroup >= 1 && chapterGroup < 11) {
        entry = (SceneActorSpawnEntry *)data_02152fa0;
    } else if (chapterGroup >= 11 && chapterGroup < 21) {
        entry = (SceneActorSpawnEntry *)data_02153388;
    } else {
        entry = (SceneActorSpawnEntry *)data_02152d48;
    }
    specialActorId = 0x14d3;
    noFlag = -1;
    alternateActorId = specialActorId - 10;
    do {
        if (sceneId != entry->scene || data_02160204[0x7a] != 0) {
            goto next_record;
        }
        actorId = entry->id;
        instanceId = sceneActorCount + 0x68b;
        sceneActorCount++;
        *(s32 *)(data_02160200 + 0x168) = entry->param;
        storyFlag = entry->required;
        if (storyFlag != noFlag) {
            flagMask = enabled << (storyFlag % 32);
            if ((((u32 *)data_02160200)[storyFlag / 32] & flagMask) == 0) {
                goto next_record;
            }
        }
        storyFlag = entry->excluded;
        if (storyFlag != noFlag) {
            flagMask = enabled << (storyFlag % 32);
            if (((u32 *)data_02160200)[storyFlag / 32] & flagMask) {
                goto next_record;
            }
        }
        if (entry->id == specialActorId) {
            actor = func_02046f90((u16)actorId, (u16)(instanceId + 0xbb9));
        } else {
            actor = func_02046f90((u16)actorId, (u16)instanceId);
        }
        effect = func_020e9fe8((void *)0x1771, (u16)(instanceId + 0xbb9));
        *(s32 *)(effect + 0x1c) = zero;
        *(s32 *)(effect + 0x20) = zero;
        *(s32 *)(effect + 0x24) = 0x32000;
        *(u32 *)(effect + 0x18) &= ~1U;
        *(u16 *)(actor + 0x92) = (u16)func_020f62f4(entry->angle, enabled);
        convertedValue = func_020f62f4(entry->x, zero);
        *(s32 *)(actor + 0) = convertedValue;
        *(s32 *)(actor + 0x18) = convertedValue;
        convertedValue = func_020f62f4(entry->z, zero);
        *(s32 *)(actor + 8) = convertedValue;
        *(s32 *)(actor + 0x20) = convertedValue;
        if (entry->id == alternateActorId) {
            *(u16 *)(*(u8 **)(actor + 0xb0) + 0xa) = (u16)entry->field24;
        }
        func_02052240(actor);
        switch (entry->mode) {
        default:
        case 0:
            actor[0x9d] = zero;
            *(s32 *)*(u8 **)(actor + 0xb0) = zero;
            break;
        case 1:
            actor[0x9d] = entry->value;
            break;
        case 2:
            *(s32 *)*(u8 **)(actor + 0xb0) = (s32)entry->value * 4096;
            break;
        }
        convertedValue = entry->field22;
        actor[0xce] = (u8)convertedValue;
        if ((convertedValue & 0xff) == 3) {
            *(u16 *)(*(u8 **)(actor + 0xb0) + 0x14) = (u16)entry->alternate;
            *(u16 *)(*(u8 **)(actor + 0xb0) + 0x16) = (u16)entry->required;
            *(u16 *)(*(u8 **)(actor + 0xb0) + 0x18) = (u16)entry->excluded;
            storyState = data_02160200;
            storyFlag = *(s32 *)(storyState + 0x168);
            flagMask = enabled << (storyFlag % 32);
            if (((u32 *)storyState)[storyFlag / 32] & flagMask) {
                func_0205440c(actor, enabled);
            } else {
                storyFlag = entry->alternate;
                if (storyFlag != noFlag) {
                    flagMask = enabled << (storyFlag % 32);
                    if (((u32 *)storyState)[storyFlag / 32] & flagMask) {
                        func_0205440c(actor, enabled);
                    } else {
                        *(u32 *)(actor + 0xac) |= 0x80000;
                        func_0205440c(actor, zero);
                    }
                }
                if (data_02160200 != NULL) {
                    *(u16 *)(*(u8 **)(actor + 0xb0) + 0x22) = (u16)*(s32 *)(data_02160200 + 0x168);
                }
            }
        }
        actor[0xcf] = entry->field23;
        *(u32 *)(actor + 0x58) = 0x1000;
        func_020477dc(actor, zero, zero);
        if (entry->id == specialActorId) {
            *(u16 *)(actor + 0x96) = enabled;
        }
    next_record:
        recordIndex++;
        if (chapterGroup >= 1 && chapterGroup < 11) {
            entry = (SceneActorSpawnEntry *)(data_02152fa0 + (s32)recordIndex * 0x28);
        } else if (chapterGroup >= 11 && chapterGroup < 21) {
            entry = (SceneActorSpawnEntry *)(data_02153388 + (s32)recordIndex * 0x28);
        } else {
            entry = (SceneActorSpawnEntry *)(data_02152d48 + (s32)recordIndex * 0x28);
        }
    } while (entry->id != noFlag);
    return 1;
}

/* Spawn the current scene's props, shadows, positions, and configured collision shapes. */
s32 func_02103848(void) {
    extern u8 *data_02160204;
    extern u8 *data_02160200;
    extern u8 data_02152b50[];
    extern void *func_02046f90(u16, u16);
    extern void *func_020e9fe8(void *, u16);
    extern s32 func_020f62f4(s32, s32);
    extern void func_02052240(u8 *);
    extern void func_0205440c(u8 *, s32);
    extern void func_020477dc(void *, s32, s32);
    s32 collisionActorId5301;
    u8 *actor;
    s32 instanceId;
    ScenePropSpawnEntry *entry;
    s16 entryIndex;
    u32 scene;
    s16 spawnCount;
    s32 collisionActorId5081;
    s32 propIdUpperBound, tableEndId, actorTypeId, convertedValue;
    u32 actorType;
    u8 *shadow;
    ScenePropSpawnEntry *unusedTable;
    entryIndex = 0;
    entry = (ScenePropSpawnEntry *)data_02152b50;
    scene = *(u16 *)(data_02160204 + 0x72);
    spawnCount = entryIndex;

    if (data_02160204[0x7a] == 1) return 1;
    unusedTable = entry;
    collisionActorId5081 = 6001 - 0x398;
    collisionActorId5301 = 501 + 0x12c0;
    propIdUpperBound = 6001 - 1;
    tableEndId = 500 - 501;
    do {
        if (scene == entry->scene && data_02160204[0x7a] == 0) {
            instanceId = spawnCount + 0x654;
            spawnCount++;
            actorTypeId = entry->id;
            *(s32 *)(data_02160200 + 0x168) = entry->param;
            actor = func_02046f90((u16)actorTypeId, (u16)instanceId);
            if (actorTypeId != 2000) {
                shadow = func_020e9fe8((void *)6001, (u16)(instanceId + 0xbb9));
                *(s32 *)(shadow + 0x1c) = 0;
                *(s32 *)(shadow + 0x20) = 0;
                *(s32 *)(shadow + 0x24) = 0x32000;
                *(u32 *)(shadow + 0x18) &= ~1U;
            }
            *(u16 *)(actor + 0x92) = (u16)func_020f62f4(entry->angle, 1);
            convertedValue = func_020f62f4(entry->x, 0);
            *(s32 *)(actor + 0) = convertedValue;
            *(s32 *)(actor + 0x18) = convertedValue;
            convertedValue = func_020f62f4(entry->z, 0);
            *(s32 *)(actor + 8) = convertedValue;
            *(s32 *)(actor + 0x20) = convertedValue;
            *(u16 *)(*(u8 **)(actor + 0xb0) + 0xe) = (u16)entry->param;
            *(u16 *)(*(u8 **)(actor + 0xb0) + 0xa) = 1;
            func_02052240(actor);
            actorType = *(u16 *)(actor + 0x8e);
            if (actorType != collisionActorId5301 && actorType != 2000 && actorType != collisionActorId5081 && actorType != 501) {
                if (actorType > 5000 && actorType < (u32)propIdUpperBound) {
                    convertedValue = *(u32 *)(actor + 0x80) | 0x400;
                    *(u32 *)(actor + 0x80) = convertedValue | 2;
                }
            } else {
                switch (entry->collisionMode) {
                default:
                case 0:
                    actor[0x9d] = 0;
                    *(s32 *)*(u8 **)(actor + 0xb0) = 0;
                    break;
                case 1:
                    actor[0x9d] = entry->collisionSize;
                    break;
                case 2:
                    *(s32 *)*(u8 **)(actor + 0xb0) = (s32)entry->collisionSize * 4096;
                    break;
                }
                actor[0xce] = entry->unk16;
                actor[0xcf] = entry->unk17;
            }
            if (data_02160200 != NULL) {
                *(u16 *)(*(u8 **)(actor + 0xb0) + 0x22) = (u16)*(u32 *)(data_02160200 + 0x168);
            }
            func_0205440c(actor, 1);
            *(u32 *)(actor + 0x58) = 0x1000;
            actorType = *(u16 *)(actor + 0x8e);
            if (actorType > 1000 && actorType < 5000) {
                func_020477dc(actor, 2, 0);
            } else if (actorType != 0 && actorType < 700) {
                func_020477dc(actor, 2, 0);
            } else {
                func_020477dc(actor, 0, 0);
            }
        }
        entryIndex++;
        entry = (ScenePropSpawnEntry *)(data_02152b50 + (s32)entryIndex * 0x1c);
    } while (entry->id != tableEndId);
    return 1;
}

/* Open a CSV, find the matching first-column key, and return its following 16-bit value. */
s32 func_02103b04(s32 query, void *csvPath)
{
    s32 value;
    CsvReader *csv;
    const char *key;

    if (query == 0)
        return CSV_LOOKUP_NULL_QUERY;

    csv = (void *)func_021092d8(csvPath);

    if (csv == NULL)
        return CSV_LOOKUP_OPEN_FAILED;

    value = 0;

retry:
    key = (const char *)func_02092a40(csv, (void *)value);

    if (key == NULL)
        return CSV_LOOKUP_MISSING_KEY;

    if (func_020123f0((void *)query, (const void *)key) != 0)
        goto advance;

    value = (u16)func_02092994(csv, value);
    goto done;

advance:
    if (func_02109444(csv) != 0)
        goto retry;

    value = CSV_LOOKUP_NOT_FOUND;

done:
    func_021093b0(csv);
    return value;
}

/* Find a key in either leading CSV column and return the following 16-bit value. */
s32 func_02103b90(void *csv, s32 keyColumn, s32 key) {
    s32 field;
    func_0210950c();
    if (key == 0) return -4;
    do {
        if (keyColumn == 1) func_021093f0(csv);
        field = func_02092a40(csv, 0);
        if (field != 0) {
            if (keyColumn == 0) func_021093f0(csv);
            if (func_020123f0(key, field) == 0)
                return (u16)func_02092994(csv, 0);
        }
    } while (func_02109444(csv) != 0);
    return -2;
}

/* Open a CSV, find the value paired with the requested string key, then release the reader. */
s32 func_02103c2c(s32 keyColumn, s32 key, void *filePath) {
    void *csv = func_021092d8(filePath);
    s32 result;
    if (csv == NULL) {
        return CSV_LOOKUP_OPEN_FAILED;
    }
    result = func_02103b90(csv, keyColumn, key);
    func_021093b0(csv);
    return result;
}

/* Find the script sheet row for the saved group and return its entry and group IDs. */
void *func_02103c6c(void *selection, s32 sheetId) {
    char pathBuffer[SCRIPT_SHEET_PATH_BYTES];
    char *path;
    void *csv;
    u8 wantedGroup;
    if (sheetId < 0) return NULL;
    path = pathBuffer;
    func_02005e80(path, data_021556b8, sheetId);
    csv = func_021092d8(path);
    if (csv == NULL) return NULL;
    wantedGroup = *(u8 *)(data_02160200 + SCRIPT_SHEET_SAVED_GROUP_OFFSET);
    for (;;) {
        u16 groupId;
        func_021093f0(csv);
        groupId = (u16)func_02092994(csv, 0);
        if (groupId == wantedGroup) {
            ((ScriptSheetSelection *)selection)->groupId = groupId;
            ((ScriptSheetSelection *)selection)->entryId = (u16)func_02092994(csv, 0);
            break;
        }
        if (func_02109444(csv) == 0) break;
    }
    if (csv != NULL) func_021093b0(csv);
    return selection;
}

s32 func_02103d30(void) {
    /* Initialize the field sound handle's extra state unless it is absent or already initialized. */
    u8 *soundHandle = data_02160c74;
    if (soundHandle == NULL) {
        return 2;
    }
    if (*(s32 *)(soundHandle + 0x28) != 0) {
        return 1;
    }
    *(s32 *)(soundHandle + 0x28) = 0x4a1;
    *(s32 *)(data_02160c74 + 0x2c) = 0x80;
    return 0;
}

/* Translate a value between the two bases stored in the field sound handle. */
s32 func_02103d78(s32 value)
{
    int translatedValue;
    u8 *destinationBase;
    translatedValue = (value - (*((s32 *)(data_02160c74 + 0x2c)))) + (*((s32 *)(destinationBase = data_02160c74 + 0x28)));
    return translatedValue;
}

extern s32 func_020bdba0(u16);
extern void func_020aa6bc(s32);
/* Queue the flag value only when the corresponding story flag is clear. */
s32 func_02103d98(s32 flagIndex) {
    if (func_020bdba0((u16)flagIndex) != 0) {
        return 0;
    }
    func_020aa6bc(flagIndex);
    return 1;
}

