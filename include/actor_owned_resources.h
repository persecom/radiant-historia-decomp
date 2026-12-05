#ifndef ACTOR_OWNED_RESOURCES_H
#define ACTOR_OWNED_RESOURCES_H
#include "common.h"

/* Partial actor layout: animation resource and an optionally owned node list. */
typedef struct ActorOwnedResources {
    void *animationResource;
    u8 unk04[0x1c];
    u16 ownsNodes;
    u8 unk22[2];
    void *nodes;
} ActorOwnedResources;

enum { ACTOR_MANAGER_RESOURCE_LIST = 0xf4 };
/* Registry nodes contain an actor pointer followed by previous and next links. */
typedef struct ActorRegistryNode {
    void *actor;
    struct ActorRegistryNode *previous;
    struct ActorRegistryNode *next;
} ActorRegistryNode;
enum {
    ACTOR_REGISTRY_NODE_BYTES = 0xc,
    ACTOR_REGISTRY_HEADER_BYTES = 0xc,
    ACTOR_REGISTRY_LINK_OFFSET = 4
};
#endif
