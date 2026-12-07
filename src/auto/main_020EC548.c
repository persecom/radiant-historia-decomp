/* 19 functions from 0x020EC12C to 0x020ED0BC (main), found by ds-decomp. */
#include "common.h"
#include "event_model_draw.h"
extern char data_02151b0c[], data_02151b28[], data_02151b48[];
extern void *func_0210957c(s32);
extern s32 func_02092ab0(void *, s32);
extern u32 func_0210cd20(void *, s32);
extern s32 func_02005e80(char *, const char *, ...);
extern s32 func_02108620(void *, char *, char *, char *, s32);
extern u8 *func_02109f3c(void *);
extern s32 func_021086d4(void *, u16);
typedef struct ECModelFlags { u8 pad[0x70]; u8 unused:1; u8 flip:1; u8 rest:6; } ECModelFlags;
extern s32 data_02162860[];
extern u8 data_021612c8[];
static inline void ECSetPolygonAttr(s32 lights,s32 mode,s32 cull,s32 id,s32 alpha,s32 misc) {
 *(volatile u32 *)0x40004a4=(alpha<<16)|((cull<<6)|(mode<<4)|lights|(id<<24));
}

extern void func_02108594(void *);
extern void func_0210c5dc(void *);
extern u8 *data_02160ab4;
extern void func_020ebc24(u8 *);
extern s32 func_020ebddc(void *, s32);
extern void linked_list_remove(u8 *, u8 *);
extern void func_0210da14(void *);
extern void func_0210dba0(void *);
extern void func_0210dbe8(void *);
extern void func_0210dc70(void *);
void func_020ec548(u8 *arg0);

/* Destroy an event model's resources, unlink its entry, and free the entry. */
void func_020ec548(u8 *modelEntry) {
    if (modelEntry == NULL) return;
    func_020ebc24(*(u8 **)modelEntry);
    linked_list_remove(data_02160ab4 + EVENT_MODEL_LIST, modelEntry);
    if (modelEntry != NULL) {
        func_0210c5dc(modelEntry);
    }
}

void func_020ec88c(u8 *,s32,s32);
void func_020ec8cc(u8 *,s32,u32);
void *func_020ec908(u32);
void func_02119130(void *);
void func_020ec588(void) {
    /* Advance completed event-model animations to their successor or finish the chain. */
    u8 *entry, *object, *successor;
    s32 zero = 0, one = 1;
    *(s32 *)(data_02160ab4 + EVENT_MODEL_CHAIN_FINISHED) = 0;
    entry = *(u8 **)(data_02160ab4 + EVENT_MODEL_LIST);
    if (!entry) return;
    do {
        u32 flags = *(u32 *)(entry + EVENT_MODEL_CHAIN_FLAGS);
        object = *(u8 **)entry;
        if (!(flags & EVENT_MODEL_CHAIN_ENABLED) || !(flags & EVENT_MODEL_CHAIN_ACTIVE)) {
            if (!(flags & EVENT_MODEL_CHAIN_FORCED)) goto advance;
        }
        if (!*(s32 *)(object + EVENT_MODEL_ANIMATION_FINISHED)) goto advance;
        successor = func_020ec908(*(u32 *)(entry + EVENT_MODEL_SUCCESSOR_ID));
        if (successor) {
            *(u32 *)(entry + EVENT_MODEL_CHAIN_FLAGS) &= ~EVENT_MODEL_CHAIN_ACTIVE;
            *(s32 *)(object + EVENT_MODEL_ANIMATION_FINISHED) = zero;
            func_020ec8cc(entry, zero, one);
            func_02119130(*(void **)(object + EVENT_MODEL_RESOURCE));
            *(u32 *)(successor + EVENT_MODEL_CHAIN_FLAGS) |= EVENT_MODEL_CHAIN_ACTIVE;
            func_020ec8cc(successor, one, zero);
            func_020ec88c(successor, zero, zero);
        } else if (*(s32 *)(entry + EVENT_MODEL_SUCCESSOR_ID) != 0 && *(s32 *)(entry + EVENT_MODEL_SUCCESSOR_ID) == -1) {
            *(u32 *)(entry + EVENT_MODEL_CHAIN_FLAGS) &= ~EVENT_MODEL_CHAIN_ACTIVE;
            *(s32 *)(object + EVENT_MODEL_ANIMATION_FINISHED) = 0;
            func_020ec8cc(entry, 0, 1);
            func_02119130(*(void **)(object + EVENT_MODEL_RESOURCE));
            *(s32 *)(data_02160ab4 + EVENT_MODEL_CHAIN_FINISHED) = 1;
        }
advance:
        entry = *(u8 **)(entry + EVENT_MODEL_NEXT);
    } while (entry);
}

void func_020ec6ac(void) {
    /* Advance each event model's animation unless its list entry is paused. */
    u8 *entry = *(u8 **)(data_02160ab4 + EVENT_MODEL_LIST);
    s32 paused = 0;
    s32 advancing = 1;
    s32 advance;
    if (entry == NULL) return;
    while (entry != NULL) {
        advance = advancing;
        if (*(u32 *)(entry + 0x38) != 0) advance = paused;
        func_020ebddc(*(u8 **)(entry + 0x0), advance);
        entry = *(u8 **)(entry + EVENT_MODEL_NEXT);
    }
}

extern void func_0211a4d4(void *,s32,s32);
extern void func_02119da4(void *);
extern void func_02119f1c(void);
extern void func_0211a178(s32,s32,s32);
extern void func_0211a26c(s32,s32,s32);
extern void func_02119eb8(void *);
extern void func_0211a128(void);
extern void func_02119e4c(void);
#pragma optimization_level 0
/* Draw visible event models with per-entry transforms, color, and mirrored face orientation. */
void func_020ec6f8(void) {
 u8 *entry=0;
 u8 *model;
 s32 scale_x;
 s32 visible;
 s32 face_mask;
 s32 flipped=0;
 if(!data_02160ab4) goto done;
 if(data_02162860[0]==0) {
  if(*(s32 *)(data_02160ab4+0x64)!=0) goto draw;
  goto done;
 } else {
  if(*(s32 *)(data_02160ab4+0x64)!=0) goto done;
 }
draw:
 entry=*(u8 **)(data_02160ab4+EVENT_MODEL_LIST);
 while(entry) {
  model=*(u8 **)(*(u8 **)entry+8);
  if((*(u32 *)(entry+EVENT_MODEL_FLAGS)&EVENT_MODEL_ENABLED)==0) {
   *(u32 *)(entry+EVENT_MODEL_FLAGS)&=~EVENT_MODEL_DRAWN;
   visible=0;
  } else {
   *(u32 *)(entry+EVENT_MODEL_FLAGS)|=EVENT_MODEL_DRAWN;
   visible=1;
  }
  if(visible) {
   face_mask=EVENT_MODEL_FRONT_FACE;
   scale_x=*(s32 *)(entry+EVENT_MODEL_SCALE_X);
   flipped=0;
   if(((ECModelFlags *)model)->flip) {
    scale_x=scale_x*-1;
    face_mask=EVENT_MODEL_BACK_FACE;
    flipped=1;
   }
   ECSetPolygonAttr(0,0,face_mask,0,model[EVENT_MODEL_ALPHA],0);
   *(volatile u32 *)EVENT_MODEL_COLOR_REGISTER=*(u16 *)(entry+EVENT_MODEL_COLOR);
   func_0211a4d4(data_021612c8,*(s32 *)(*(u8 **)(model+0x58)+0x10),*(s32 *)(*(u8 **)(model+0x58)+0x14));
   func_02119da4(data_021612c8);
   func_02119f1c();
   func_0211a178(*(s32 *)(entry+EVENT_MODEL_X),*(s32 *)(entry+EVENT_MODEL_Y),*(s32 *)(entry+EVENT_MODEL_Z));
   func_0211a26c(scale_x,*(s32 *)(entry+EVENT_MODEL_SCALE_Y),EVENT_MODEL_FIXED_ONE);
   func_02119eb8(model);
   func_0211a128();
   func_02119e4c();
  }
  entry=*(u8 **)(entry+EVENT_MODEL_NEXT);
 }
done:;
}
#pragma optimization_level 4

void func_020ec88c(u8 *modelEntry, s32 stateIndex, s32 stateArgument) {
    /* Change the model's animation state and cache it only when the change succeeds. */
    if (*(s32 *)(modelEntry + EVENT_MODEL_CURRENT_STATE) == stateIndex) {
        return;
    }
    if (stateArgument == 0) {
        stateArgument = 1;
    }
    if (stateArgument != 0 && func_020ebd5c(*(void **)modelEntry, stateIndex, stateArgument) != 0) {
        *(s32 *)(modelEntry + EVENT_MODEL_CURRENT_STATE) = stateIndex;
    }
}

/* Enable or disable an event model, selecting whether its animation stays paused. */
void func_020ec8cc(u8 *modelEntry, s32 enabled, u32 animationPaused) {
    if (modelEntry == NULL) {
        return;
    }
    if (enabled == 1) {
        *(u32 *)(modelEntry + EVENT_MODEL_ANIMATION_PAUSED) = animationPaused;
        *(u32 *)(modelEntry + EVENT_MODEL_FLAGS) |= EVENT_MODEL_ENABLED;
        return;
    }
    if (enabled == 0) {
        *(u32 *)(modelEntry + EVENT_MODEL_FLAGS) &= ~EVENT_MODEL_ENABLED;
        *(u32 *)(modelEntry + EVENT_MODEL_ANIMATION_PAUSED) = 1;
    }
}

/* Find the disabled event-model entry with the requested ID. */
void *func_020ec908(u32 modelId) {
    u8 *entry = *(u8 **)(data_02160ab4 + EVENT_MODEL_LIST);
    while (entry != NULL) {
        if (*(u32 *)(entry + EVENT_MODEL_ID) == modelId && (*(u32 *)(entry + EVENT_MODEL_FLAGS) & EVENT_MODEL_ENABLED) == 0) {
            return entry;
        }
        entry = *(u8 **)(entry + EVENT_MODEL_NEXT);
    }
    return NULL;
}

extern u8 data_02160ad8[];
extern u8 data_02160ac4[];
extern u8 data_02160ab8[];
extern void *data_02155c3c;
extern void func_0210db10(void *);
extern void func_0210db58(void *);
extern void func_0210dae0(void *);
extern void func_0210db40(void *);
extern void func_020ed0bc(void);
extern void *func_0210c594(s32, void *);
extern void *func_0210853c(void);
void *func_020ec950(u32 lookupValue) {
    /* Find the first event-model entry whose unresolved field 0x0c matches. */
    u8 *entry = *(u8 **)(data_02160ab4 + EVENT_MODEL_LIST);
    while (entry != NULL) {
        if (*(u32 *)(entry + 0xc) == lookupValue) {
            return entry;
        }
        entry = *(u8 **)(entry + EVENT_MODEL_NEXT);
    }
    return NULL;
}

void func_020ec98c(u32 arg0) {
    *(u32 *)(data_02160ab4 + 0x64) = arg0;
}

extern s32 func_02117d80(void *);
extern s32 func_020ebd5c(void *, s32, s32);
/* Return bit 1 for finished animation and bit 0 for the requested current frame. */
u32 func_020ec9a0(u8 *model, s32 expectedFrameIndex) {
    s32 animationFinished = *(s32 *)(model + EVENT_MODEL_ANIMATION_FINISHED);
    void *animation = *(void **)(model + EVENT_MODEL_RESOURCE);
    u32 status = 0;
    if (animationFinished != 0) {
        status |= 2;
    }
    if (expectedFrameIndex == func_02117d80(animation)) {
        status |= 1;
    }
    return status;
}

/* Queue actor rendering at the requested priority on either draw queue. */
void func_020ec9d0(u32 priority, s32 queueSelection) {
    if (queueSelection == ACTOR_DRAW_CURRENT_QUEUE) {
        *(void **)(data_02160ab8 + ACTOR_DRAW_CURRENT_CALLBACK) = (void *)func_020ed0bc;
        *(u32 *)(data_02160ab8 + ACTOR_DRAW_CURRENT_PRIORITY) = priority;
        func_0210dae0(data_02160ad8);
    } else if (queueSelection == ACTOR_DRAW_ALTERNATE_QUEUE) {
        *(void **)(data_02160ab8 + ACTOR_DRAW_ALTERNATE_CALLBACK) = (void *)func_020ed0bc;
        *(u32 *)(data_02160ab8 + ACTOR_DRAW_ALTERNATE_PRIORITY) = priority;
        func_0210db40(data_02160ac4);
    }
}

/* Remove the actor-rendering task from the selected draw queue. */
void func_020eca2c(s32 queueSelection) {
    if (queueSelection == ACTOR_DRAW_CURRENT_QUEUE) {
        func_0210db10(data_02160ad8);
    } else if (queueSelection == ACTOR_DRAW_ALTERNATE_QUEUE) {
        func_0210db58(data_02160ac4);
    }
}

/* Allocate an actor sprite controller and its owned sprite draw object. */
void *func_020eca60(void) {
    u8 *controller = (u8 *)func_0210c594(ACTOR_SPRITE_CONTROLLER_BYTES, data_02155c3c);
    ((ActorSpriteController *)controller)->unk08 = 1;
    ((ActorSpriteController *)controller)->unk0c = 0xffff;
    ((ActorSpriteController *)controller)->unk10 = 0;
    ((ActorSpriteController *)controller)->sprite = func_0210853c();
    return controller;
}

void func_020ecaa4(void **controller) {
    /* Destroy the actor controller's sprite draw object, then free the controller. */
    func_02108594(*controller);
    if (controller != NULL) {
        func_0210c5dc(controller);
    }
}

#pragma optimization_level 3
