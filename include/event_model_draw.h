#ifndef EVENT_MODEL_DRAW_H
#define EVENT_MODEL_DRAW_H
/* Event model list entries retain visibility and 20.12 transform values. */
enum EventModelDrawLayout {
    EVENT_MODEL_FLAGS = 4,
    EVENT_MODEL_ID = 8,
    EVENT_MODEL_X = 0x14,
    EVENT_MODEL_Y = 0x18,
    EVENT_MODEL_Z = 0x1c,
    EVENT_MODEL_SCALE_X = 0x20,
    EVENT_MODEL_SCALE_Y = 0x24,
    EVENT_MODEL_ANIMATION_PAUSED = 0x38,
    EVENT_MODEL_COLOR = 0x3c,
    EVENT_MODEL_CURRENT_STATE = 0x40,
    EVENT_MODEL_NEXT = 0x48,
    EVENT_MODEL_LIST = 0x50,
    EVENT_MODEL_ENABLED = 1,
    EVENT_MODEL_DRAWN = 2,
    EVENT_MODEL_ALPHA = 0x71,
    EVENT_MODEL_FIXED_ONE = 0x1000,
    EVENT_MODEL_FRONT_FACE = 2,
    EVENT_MODEL_BACK_FACE = 1,
    EVENT_MODEL_COLOR_REGISTER = 0x04000480
};
/* Completed event animations can activate a successor, or finish the chain at ID -1. */
enum EventModelChainLayout {
    EVENT_MODEL_CHAIN_FLAGS = 0x28, EVENT_MODEL_SUCCESSOR_ID = 0x2c,
    EVENT_MODEL_CHAIN_FINISHED = 0x60, EVENT_MODEL_ANIMATION_FINISHED = 0x20,
    EVENT_MODEL_RESOURCE = 8, EVENT_MODEL_CHAIN_ENABLED = 1,
    EVENT_MODEL_CHAIN_ACTIVE = 2, EVENT_MODEL_CHAIN_FORCED = 4
};
/* Four scheduler nodes precede the intrusive model list in the manager. */
enum EventModelManagerLayout {
    EVENT_MODEL_MANAGER_BYTES = 0x68,
    EVENT_MODEL_UPDATE_NODE = 0, EVENT_MODEL_DRAW_NODE = 0x14,
    EVENT_MODEL_SECOND_DRAW_NODE = 0x28, EVENT_MODEL_POST_UPDATE_NODE = 0x3c,
    EVENT_MODEL_LIST_LINK_OFFSET = 0x44, EVENT_MODEL_DRAW_PASS = 0x64,
    EVENT_MODEL_UPDATE_PRIORITY = 1014, EVENT_MODEL_DRAW_PRIORITY_DELTA = 12,
    EVENT_MODEL_POST_UPDATE_PRIORITY = 1000
};
/* Two actor draw tasks can join the current or alternate frame-task queue. */
enum ActorDrawTaskLayout {
    ACTOR_DRAW_CURRENT_QUEUE = 0, ACTOR_DRAW_ALTERNATE_QUEUE = 1,
    ACTOR_DRAW_CURRENT_CALLBACK = 0x20, ACTOR_DRAW_CURRENT_PRIORITY = 0x24,
    ACTOR_DRAW_ALTERNATE_CALLBACK = 0xc, ACTOR_DRAW_ALTERNATE_PRIORITY = 0x10
};
/* Battle display models use both actor draw queues at this task priority. */
enum { BATTLE_DISPLAY_DRAW_PRIORITY = 0x3ee };
/* Actor animation wrapper owns a sprite draw object; unresolved fields keep offset names. */
typedef struct ActorSpriteController {
    void *sprite;
    unsigned int unk04;
    unsigned int unk08;
    unsigned short unk0c, unk0e;
    void *unk10;
    unsigned int unk14;
} ActorSpriteController;
enum { ACTOR_SPRITE_CONTROLLER_BYTES = 0x18 };
#endif
