#ifndef WORLD_FOG_H
#define WORLD_FOG_H
/* World fog groups link through offset four and use signed CSV group IDs. */
enum WorldFogGroupLookupLayout {
    WORLD_FOG_GROUP_NEXT = 4,
    WORLD_FOG_GROUP_ID = 0x14
};
#endif
