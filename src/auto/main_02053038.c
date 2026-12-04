/* 15 functions from 0x02052328 to 0x0205317C (main), found by ds-decomp. */
#include "common.h"
#include "actor_motion.h"
#include "field_actor_ai.h"

typedef struct {
    s32 x;
    s32 y;
} Vec2_02052844;

extern u8 *data_02160a80;
static inline u8 *find_node_02052844(u16 id) {
    u8 *node = *(u8 **)(data_02160a80 + 0x3c);
    while (node != NULL) {
        if (*(u32 *)(node + 8) == id) {
            return node;
        }
        node = *(u8 **)(node + 0x38);
    }
    return NULL;
}

extern s32 func_020dd9b4(void *, s32 *);
extern s32 func_02117d80();
extern u32 *data_02155984;
extern u8 *data_02160a80;
extern u8 *gFieldMgr;
extern void func_020526f0();
extern void func_020477dc(void *, s32, s32);
extern void *func_02047820(s32);
extern s32 func_020ddc8c(void *, s32);

extern void func_02053824(void *);
extern void func_02052d30(void *);
extern void func_02053038(void *);
extern void func_0205317c(void *);
extern void func_0205366c(void *);
extern void func_02053d90(void *);
extern void func_02053f6c(void *);
extern void func_02053f94(void *);

/* Update proximity-driven actor behavior, handling pursuit, retreat, and blocked movement. */
void func_02053038(void *actor) {
u8 *behavior=*(u8 **)((u8 *)actor+ACTOR_BEHAVIOR);
u16 action=*(u16 *)(behavior+ACTOR_ROAM_ACTION);
if(action==0x16 || action==0xc9) return;
if(func_02054330(actor)) {
if(*(u16 *)(behavior+ACTOR_ROAM_ACTION)>=20) { behavior[FIELD_AI_MODE]=3; return; }
}
if(!func_0205428c(actor)) {
behavior[FIELD_AI_MODE]=1;
func_020477dc(actor,2,1);
return;
}
if(behavior[FIELD_AI_PROXIMITY_LATCH]!=0) return;
switch(*(u16 *)(behavior+ACTOR_ROAM_ACTION)%10) {
case 1: break;
case 2:
if(func_02054800(actor)==1) {
*(u16 *)(behavior+FIELD_AI_PHASE)=0;
if(behavior[FIELD_AI_BEHAVIOR]!=0x47 && behavior[FIELD_AI_BEHAVIOR]!=0x51) {
*(u16 *)(behavior+FIELD_AI_ACTION_LATCH)=0;
behavior[FIELD_AI_MODE]=5;
} else behavior[FIELD_AI_MODE]=3;
}
break;
case 3: func_0205530c(actor); break;
case 4:
if(func_02054a94(actor)==1) {
*(u16 *)(behavior+FIELD_AI_PHASE)=0;
if(behavior[FIELD_AI_BEHAVIOR]!=0x47 && behavior[FIELD_AI_BEHAVIOR]!=0x51) {
*(u16 *)(behavior+FIELD_AI_ACTION_LATCH)=0;
behavior[FIELD_AI_MODE]=5;
} else behavior[FIELD_AI_MODE]=3;
}
break;
default:behavior[FIELD_AI_MODE]=1;break;
}
}
