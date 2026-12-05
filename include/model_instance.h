#ifndef MODEL_INSTANCE_H
#define MODEL_INSTANCE_H
#include "common.h"

/* A model instance owns five animation-object arrays and five resource arrays. */
enum ModelInstanceLayout {
    MODEL_INSTANCE_MODEL = 0x54,
    MODEL_INSTANCE_TEXTURE = 0x58,
    MODEL_INSTANCE_ANIMATION_A = 0xfc,
    MODEL_INSTANCE_ANIMATION_B = 0x100,
    MODEL_INSTANCE_MODEL_RESOURCE = 0x118,
    MODEL_INSTANCE_RESOURCE_11C = 0x11c,
    MODEL_INSTANCE_RESOURCE_120 = 0x120,
    MODEL_INSTANCE_RESOURCE_124 = 0x124,
    MODEL_INSTANCE_ANIMATION_COUNT = 0x13c,
    MODEL_INSTANCE_ANIMATION_OBJECTS_0 = 0x140,
    MODEL_INSTANCE_ANIMATION_OBJECTS_1 = 0x144,
    MODEL_INSTANCE_ANIMATION_OBJECTS_2 = 0x148,
    MODEL_INSTANCE_ANIMATION_OBJECTS_3 = 0x14c,
    MODEL_INSTANCE_ANIMATION_OBJECTS_4 = 0x150,
    MODEL_INSTANCE_ANIMATION_RESOURCES_0 = 0x154,
    MODEL_INSTANCE_ANIMATION_RESOURCES_1 = 0x158,
    MODEL_INSTANCE_ANIMATION_RESOURCES_2 = 0x15c,
    MODEL_INSTANCE_ANIMATION_RESOURCES_3 = 0x160,
    MODEL_INSTANCE_ANIMATION_RESOURCES_4 = 0x164
};
/* Nitro model-set blocks contain an embedded resource dictionary. */
enum ModelSetLayout {
    MODEL_SET_DICTIONARY = 8, MODEL_SET_COUNT = 9,
    MODEL_SET_ENTRY_TABLE_OFFSET = 14,
    RESOURCE_DICTIONARY_ENTRY_HEADER_SIZE = 4
};
/* Model update flags occupy a halfword; removal is deferred until list update. */
typedef struct {
    u16 active : 1;
    u16 reserved : 7;
    u16 removed : 1;
    u16 rest : 7;
} ModelInstanceFlags;
enum ModelInstanceUpdateLayout {
    MODEL_INSTANCE_FLAGS = 0x1a4,
    MODEL_INSTANCE_UPDATE_CALLBACK = 0x1a8,
    MODEL_INSTANCE_LIST_LINK_OFFSET = 10,
    MODEL_INSTANCE_LIST_NEXT = 4
};
/* Main-arena heap and allocator used by model-instance resources. */
enum ModelResourceHeapConstants {
    MODEL_RESOURCE_HEAP_ALIGNMENT = 16,
    MODEL_RESOURCE_HEAP_ALIGNMENT_MASK = 15,
    MODEL_RESOURCE_ALLOCATOR_ALIGNMENT = 4,
    MODEL_RESOURCE_ALLOCATOR_OFFSET = 0x10
};

/* Animation slots A and B have independent playback-active bits in the shared flags. */
enum ModelInstanceAnimationFlags {
    MODEL_INSTANCE_ANIMATION_A_ACTIVE = 8,
    MODEL_INSTANCE_ANIMATION_B_ACTIVE = 0x10,
    MODEL_INSTANCE_ANIMATION_FLAGS_FROM_B = 0xa4
};

#endif
/* Model draw registry: list header followed by its scheduler task. */
enum ModelDrawRegistryLayout {
    MODEL_DRAW_LIST_HEADER_BYTES = 0xc,
    MODEL_DRAW_INSTANCE_LINK = 4,
    /* Registry entries hold an instance pointer followed by two intrusive links. */
    MODEL_DRAW_ENTRY_BYTES = 0xc,
    MODEL_DRAW_TASK_CALLBACK = 0xc,
    MODEL_DRAW_TASK_PRIORITY = 0x10
};
