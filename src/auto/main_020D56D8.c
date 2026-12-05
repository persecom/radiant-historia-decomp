/* 10 functions from 0x020D56D8 to 0x020D655C (main), found by ds-decomp. */
#include "common.h"
#include "battle_ui_text_panel.h"
extern u8 *data_02160244;
extern void *func_020c17bc(void *,u16,u16,u8,s16);
extern void func_0206e7a0(u8,void *,void *,u16);
extern s32 func_020d655c(u8 *,u8 *);
typedef struct {s32 x,y,z;u8 f0c,pad0d;u16 f0e;u8 f10,pad11;u16 f12;u8 f14;} CommandEffect;

typedef struct {
    u8 pad_0[0x52];
    s16 unk_52;
} Struct020d64c8;

typedef struct {
    u8 pad_0[0x120];
    void *unk_120;
} Struct020d5fd0;

extern s16 *func_02022494(void *, u32);
extern void *func_02026c60(void *, s32);
extern void func_02026cac(void *);
extern void func_02026c94(void *);
extern u8 *data_02160a74;
extern void func_020b52f4(s32);
extern void func_020b532c(s32);
extern void func_020a5ce4(void *);
extern void func_020a9544(void *);
extern void battle_ui_setup_panel(void *, s32);
extern void func_020a8810(void *, u32);
extern void func_020e24bc(void *, s32, s32, s32, s32);

s32 func_020d56d8(u8 *self,u8 *target,s32 arg2,s32 mode){
u8 *state,*cmd,*action;
state=*(u8**)(self+0x128);action=*(u8**)(state+8);
s32 zero=0,two=2;
s32 pos6[3],pos[3];
CommandEffect effect;
s32 pos24[3];
cmd=func_02026c60(*(void**)(self+0x120),mode);
if(cmd){
switch(*(u16*)cmd){
case 6:
pos6[0]=*(s32*)self+*(s32*)(state+0x98);
pos6[1]=*(s32*)(self+4)+*(s32*)(state+0x9c);
pos6[2]=*(s32*)(self+8)+*(s32*)(state+0xa0);
if(*(s32*)(cmd+8)>=19){if(target)func_020c17bc(target+0x1a8,(u16)*(s32*)(cmd+4),9999,(u8)*(s32*)(cmd+8),zero);}
else func_020c17bc(pos6,(u16)*(s32*)(cmd+4),9999,(u8)*(s32*)(cmd+8),zero);
return 0;
case 7:
effect.f0c=two;effect.f0e=zero;effect.f10=zero;effect.f14=zero;effect.x=zero;effect.y=zero;effect.z=zero;effect.f12=zero;
if(*(u32*)(cmd+8)&2)effect.f14=1;else if(*(u32*)(cmd+8)&4)effect.f14=2;else if(*(u32*)(cmd+8)&8)effect.f14=3;{s32 x=0,y=0,z=0;u32 attached=*(u32*)(cmd+8)&1;
if(!attached){
effect.f10=0;
switch(*(s32*)(cmd+4)){case 66:effect.f10=2;break;case 69:effect.f10=2;break;case 130:z=0x18000;x-=0x6000;y=z-0x28000;break;case 210:*(s32*)(cmd+4)=69;y=-0xa000;break;}pos[0]=x+(*(s32*)self+*(s32*)(state+0x98));pos[1]=y+(*(s32*)(self+4)+*(s32*)(state+0x9c));pos[2]=z+(*(s32*)(self+8)+*(s32*)(state+0xa0));if(*(s32*)(cmd+4)!=69) if(target && *(u16*)(target+0x8e)==851)pos[1]+=0x28000;
func_0206e7a0((u8)*(s32*)(cmd+4),pos,&effect,0);
}else if(attached && target){
effect.f0c=0;
switch(*(s32*)(cmd+4)){
case 1012:effect.f0c=2;*(s32*)(cmd+4)=12;
pos[0]=*(s32*)target+0;pos[1]=*(s32*)(target+4)-65536;pos[2]=*(s32*)(target+8);
if(*(u16*)(target+0x8e)==851)pos[1]+=0x28000;
break;
case 2012:effect.f0c=2;*(s32*)(cmd+4)=12;
pos[0]=*(s32*)target+0;pos[1]=*(s32*)(target+4)+65536;pos[2]=*(s32*)(target+8);
if(*(u16*)(target+0x8e)==851)pos[1]+=0x28000;
break;
case 3012:effect.f0c=2;*(s32*)(cmd+12)=12;
pos[0]=*(s32*)target-40960;pos[1]=*(s32*)(target+4)+0;pos[2]=*(s32*)(target+8);
if(*(u16*)(target+0x8e)==851)pos[1]+=0x28000;
break;
case 4012:effect.f0c=2;*(s32*)(cmd+12)=12;
pos[0]=*(s32*)target+40960;pos[1]=*(s32*)(target+4)+0;pos[2]=*(s32*)(target+8);
if(*(u16*)(target+0x8e)==851)pos[1]+=0x28000;
break;
case 1015:effect.f0c=2;*(s32*)(cmd+4)=15;
pos[0]=*(s32*)target+0;pos[1]=*(s32*)(target+4)-24576;pos[2]=*(s32*)(target+8);
if(*(u16*)(target+0x8e)==851)pos[1]+=0x28000;
break;
case 2015:effect.f0c=2;*(s32*)(cmd+4)=15;
pos[0]=*(s32*)target+0;pos[1]=*(s32*)(target+4)+24576;pos[2]=*(s32*)(target+8);
if(*(u16*)(target+0x8e)==851)pos[1]+=0x28000;
break;
case 3015:effect.f0c=2;*(s32*)(cmd+4)=15;
pos[0]=*(s32*)target-40960;pos[1]=*(s32*)(target+4)-40960;pos[2]=*(s32*)(target+8);
if(*(u16*)(target+0x8e)==851)pos[1]+=0x28000;
break;
case 4015:effect.f0c=2;*(s32*)(cmd+4)=15;
pos[0]=*(s32*)target+40960;pos[1]=*(s32*)(target+4)-40960;pos[2]=*(s32*)(target+8);
if(*(u16*)(target+0x8e)==851)pos[1]+=0x28000;
break;
}
if(effect.f0c==0){
s32 v;effect.f10=2;v=func_020d655c(self,action);
if(*(u16*)(target+0x8e)==851){
if(v==0){pos[0]=*(s32*)target;pos[1]=*(s32*)(target+4)+0x28000;pos[2]=*(s32*)(target+8);effect.f0c=2;func_0206e7a0((u8)*(s32*)(cmd+4),pos,&effect,0);}

}else func_0206e7a0((u8)*(s32*)(cmd+4),target,&effect,0);
}else func_0206e7a0((u8)*(s32*)(cmd+4),pos,&effect,0);
}
}
pos[0]=0;pos[1]=0;pos[2]=0;effect.f0c=2;
if(*(s32*)(cmd+12)>-1){
effect.f14=0;if(*(u32*)(cmd+16)&2)effect.f14=1;else if(*(u32*)(cmd+16)&4)effect.f14=2;else if(*(u32*)(cmd+16)&8)effect.f14=3;{s32 x=0,y=0,z=0;u32 attached=*(u32*)(cmd+16)&1;
if(!attached){
effect.f10=0;
if(*(s32*)(cmd+12)==66)effect.f10=2;else if(*(s32*)(cmd+12)==69)effect.f10=2;pos[0]=x+(*(s32*)self+*(s32*)(state+0x98));pos[1]=y+(*(s32*)(self+4)+*(s32*)(state+0x9c));pos[2]=z+(*(s32*)(self+8)+*(s32*)(state+0xa0));if(target && *(u16*)(target+0x8e)==851)pos[1]+=0x28000;
func_0206e7a0((u8)*(s32*)(cmd+12),pos,&effect,0);
}else if(attached && target){
effect.f0c=0;
switch(*(s32*)(cmd+12)){
case 1012:effect.f0c=2;*(s32*)(cmd+12)=12;
pos[0]=*(s32*)target+0;pos[1]=*(s32*)(target+4)-65536;pos[2]=*(s32*)(target+8);
if(*(u16*)(target+0x8e)==851)pos[1]+=0x28000;
break;
case 2012:effect.f0c=2;*(s32*)(cmd+12)=12;
pos[0]=*(s32*)target+0;pos[1]=*(s32*)(target+4)+65536;pos[2]=*(s32*)(target+8);
if(*(u16*)(target+0x8e)==851)pos[1]+=0x28000;
break;
case 3012:effect.f0c=2;*(s32*)(cmd+12)=12;
pos[0]=*(s32*)target-40960;pos[1]=*(s32*)(target+4)+0;pos[2]=*(s32*)(target+8);
if(*(u16*)(target+0x8e)==851)pos[1]+=0x28000;
break;
case 4012:effect.f0c=2;*(s32*)(cmd+12)=12;
pos[0]=*(s32*)target+40960;pos[1]=*(s32*)(target+4)+0;pos[2]=*(s32*)(target+8);
if(*(u16*)(target+0x8e)==851)pos[1]+=0x28000;
break;
case 1015:effect.f0c=2;*(s32*)(cmd+12)=15;
pos[0]=*(s32*)target+0;pos[1]=*(s32*)(target+4)-24576;pos[2]=*(s32*)(target+8);
if(*(u16*)(target+0x8e)==851)pos[1]+=0x28000;
break;
case 2015:effect.f0c=2;*(s32*)(cmd+12)=15;
pos[0]=*(s32*)target+0;pos[1]=*(s32*)(target+4)+24576;pos[2]=*(s32*)(target+8);
if(*(u16*)(target+0x8e)==851)pos[1]+=0x28000;
break;
case 3015:effect.f0c=2;*(s32*)(cmd+12)=15;
pos[0]=*(s32*)target-40960;pos[1]=*(s32*)(target+4)-40960;pos[2]=*(s32*)(target+8);
if(*(u16*)(target+0x8e)==851)pos[1]+=0x28000;
break;
case 4015:effect.f0c=2;*(s32*)(cmd+12)=15;
pos[0]=*(s32*)target+40960;pos[1]=*(s32*)(target+4)-40960;pos[2]=*(s32*)(target+8);
if(*(u16*)(target+0x8e)==851)pos[1]+=0x28000;
break;
}
if(effect.f0c==0){
s32 v;effect.f10=2;v=func_020d655c(self,action);
if(*(u16*)(target+0x8e)==851){
if(v==0){pos[0]=*(s32*)target;pos[1]=*(s32*)(target+4)+0x28000;pos[2]=*(s32*)(target+8);effect.f0c=2;func_0206e7a0((u8)*(s32*)(cmd+4),pos,&effect,0);}
else func_0206e7a0((u8)*(s32*)(cmd+4),target,&effect,0);
}else func_0206e7a0((u8)*(s32*)(cmd+12),target,&effect,0);
}else func_0206e7a0((u8)*(s32*)(cmd+12),pos,&effect,0);
}
}
}
if(*(u32*)(cmd+20)&16)data_02160244[0x14d]=1;
return 0;
case 8:
if(arg2 && *(u8**)((u8*)arg2+0x19c)){
u8 *p=*(u8**)((u8*)arg2+0x19c);
*(u16*)(p+2)|=2;
*(u16*)(p+4)=*(s32*)(cmd+4);*(u16*)(p+6)=*(s32*)(cmd+8);*(u16*)(p+8)=*(s32*)(cmd+12);*(u16*)(p+10)=*(s32*)(cmd+16);
}
return 0;
case 24:{
u8 *obj;
pos24[0]=*(s32*)self+*(s32*)(state+0x98);
pos24[1]=*(s32*)(self+4)+*(s32*)(state+0x9c);
pos24[2]=*(s32*)(self+8)+*(s32*)(state+0xa0);
obj=func_020c17bc(pos24,(u16)*(s32*)(cmd+4),9999,(u8)*(s32*)(cmd+8),(s16)*(s32*)(cmd+12));
if(*(s32*)(cmd+16))*(u16*)(*(u8**)(obj+0x19c)+12)=*(s32*)(cmd+16);
if(*(u32*)(cmd+20)&8)*(u16*)(*(u8**)(obj+0x19c)+2)|=4;
return (s32)obj;
}
}
}
return 0;
}

/* Discard queued motion commands while the next command creates an effect. */
void func_020d5fd0(BattleMotionQueueOwner *actor) {
    s32 one = 1;
    s32 zero = 0;
    s32 skippedCommand;
    void *command;

    do {
        skippedCommand = zero;
        command = func_02026c60(actor->motionCommands, one);
        if (command != NULL) {
            switch (*(u16 *)command) {
            case BATTLE_MOTION_SPAWN_OBJECT:
            case BATTLE_MOTION_SPAWN_EFFECT:
            case BATTLE_MOTION_COMMAND_08:
            case BATTLE_MOTION_SPAWN_OBJECT_EXTENDED:
                func_02026cac(actor->motionCommands);
                func_02026c94(actor->motionCommands);
                skippedCommand = one;
                break;
            default:
                break;
            }
        }
    } while (skippedCommand != zero);
}

/* Recreate the battle action-name panel and display the centered trick-name message. */
void func_020d6048(s32 messageId) {
    s32 centered = 1;
    void *panel = *(void **)(data_02160a74 + 0x94);

    func_020b52f4(centered);
    func_020a5ce4(panel);
    func_020a9544(*(void **)panel);
    {
        s32 zero = 0;
        *(u32 *)panel = zero;
        battle_ui_setup_panel(panel, zero);
        func_020a8810(*(void **)((u8 *)panel + BATTLE_TEXT_OBJECT), 0x10);
        func_020e24bc(panel, zero, 7, messageId, centered);
    }
}

/* Rebuild the battle message panel and display a centered message at y=7. */
void func_020d60b8(s32 messageId) {
    s32 enabled = 1;
    void *panel = *(void **)(data_02160a74 + BATTLE_TEXT_SEARCH_HELP_PANEL);

    func_020b532c(enabled);
    func_020a5ce4(panel);
    func_020a9544(*(void **)panel);
    {
        s32 zero = 0;
        battle_ui_setup_panel(panel, zero);
        func_020a8810(*(void **)((u8 *)panel + BATTLE_TEXT_PANEL_WINDOW), 0x10);
        func_020e24bc(panel, zero, 7, messageId, enabled);
        func_020b52f4(zero);
    }
}

/* Clear the battle prompt, optionally showing a centered trick-name message. */
void func_020d612c(s32 showPrompt, s32 messageId) {
    s32 zero = 0;
    s32 one = 1;
    void *promptPanel = *(void **)(data_02160a74 + 0x94);
    if (showPrompt == 1) {
        func_020b52f4(one);
    } else {
        func_020b52f4(zero);
    }
    func_020a5ce4(promptPanel);
    func_020a9544(*(void **)promptPanel);
    *(u32 *)promptPanel = zero;
    if (showPrompt != 1) {
        return;
    }
    battle_ui_setup_panel(promptPanel, zero);
    func_020a8810(*(void **)((u8 *)promptPanel + BATTLE_TEXT_OBJECT), 0x10);
    func_020e24bc(promptPanel, zero, 7, messageId, one);
}

/* Clear search help, then optionally display the requested centered help message. */
void func_020d61b8(s32 showHelp, s32 messageId) {
    s32 zero = 0;
    s32 centered = 1;
    void *panel = *(void **)(data_02160a74 + BATTLE_TEXT_SEARCH_HELP_PANEL);
    func_020a5ce4(panel);
    func_020a9544(*(void **)panel);
    *(u32 *)panel = zero;
    if (showHelp != 1) {
        return;
    }
    battle_ui_setup_panel(panel, 0xe);
    func_020a8810(*(void **)((u8 *)panel + BATTLE_TEXT_PANEL_WINDOW), 0x10);
    func_020e24bc(panel, zero, 0x4a, messageId, centered);
}

/* Clear the two UI flags, refresh the help panel, and release its text resource. */
void func_020d622c(void) {
    s32 zero = 0;
    void *helpPanel = *(void **)(data_02160a74 + BATTLE_TEXT_SEARCH_HELP_PANEL);
    func_020b52f4(zero);
    func_020b532c(zero);
    func_020a5ce4(helpPanel);
    func_020a9544(*(void **)helpPanel);
    *(u32 *)helpPanel = zero;
}

extern u8 *data_02160244;
extern u32 gLcgState[3];
extern s32 func_02065840(s32, u8);
extern void func_02095e34(void *);
extern void func_020960f4(void);
extern void func_02026c00(void *);
extern void func_020220b0(u8, s32);
extern void *load_battle_motion(u16, u16);
void func_020d626c(void *actorPtr) {
    /* Resolve the queued action, apply status substitutions, and load the actor's motion script. */
    u8 *actor = (u8 *)actorPtr;
    u8 *actionContext = *(u8 **)(actor + BATTLE_ACTOR_ACTION_CONTEXT);
    s32 zero = 0;
    u8 *queueEntry;
    u8 *actionDefinition;

    if (actionContext[BATTLE_SETUP_OVERRIDE_FLAGS] & 1) {
        u8 *p = *(u8 **)(actionContext + 0x78);
        queueEntry = *(u8 **)(p + 0xc);
        actionDefinition = *(u8 **)(p + 4);
    } else {
        u8 *queueNode = (u8 *)func_02022494(actionContext, zero);
        s16 motionId;
        queueEntry = *(u8 **)(queueNode + 4);
        motionId = *(s16 *)queueNode;
        actionDefinition = *(u8 **)(queueEntry + 8);
        *(s16 *)(actionContext + BATTLE_SETUP_QUEUE_INDEX) = motionId;
        *(u8 **)(actionContext + 8) = actionDefinition;
        *(u8 **)(actionContext + 0xc) = queueEntry;
    }

    if ((*(u8 **)(actor + BATTLE_SETUP_UNIT))[0] == 0 &&
        !(*(u32 *)(actionContext + 0x18) & 8) &&
        !(*(u16 *)(queueEntry + BATTLE_QUEUE_FLAGS) & 1) &&
        !(*(u16 *)(queueEntry + BATTLE_QUEUE_FLAGS) & BATTLE_SETUP_QUEUE_SPECIAL)) {
        if (func_02065840(0, actionDefinition[0]) != 0) {
            *(u32 *)(actionContext + 0x18) &= ~2;
            if (*(u32 **)(queueEntry + 0x28) != NULL) {
                *(u32 *)(actionContext + 0) = **(u32 **)(queueEntry + 0x28);
            }
        }
    }

    {
        u8 *p = *(u8 **)(queueEntry + 0x14);
        if (p != NULL && (p[0x16] & 4) &&
            !(*(u32 *)(*(u8 **)(actor + BATTLE_SETUP_UNIT) + 0x78) & 0x30) &&
            !(*(u16 *)(queueEntry + BATTLE_QUEUE_FLAGS) & BATTLE_SETUP_QUEUE_SPECIAL)) {
            func_02095e34(p);
            func_020960f4();
        }
    }

    if (*(void **)(actor + BATTLE_SETUP_MOTION) != NULL) {
        func_02026c00(*(void **)(actor + BATTLE_SETUP_MOTION));
        *(void **)(actor + BATTLE_SETUP_MOTION) = (void *)zero;
    }

    if ((*(u8 **)(actor + BATTLE_SETUP_UNIT))[0] == 0) {
        u32 flags = *(u32 *)(*(u8 **)(actor + BATTLE_SETUP_UNIT) + 0x78);
        if (flags & 0x20) {
            u8 *queueNode = (u8 *)func_02022494(actionContext, 0);
            actionDefinition = *(u8 **)(data_02160244 + BATTLE_SETUP_FALLBACK_ACTION);
            *(u8 **)(*(u8 **)(queueNode + 4) + 8) = actionDefinition;
            *(u8 **)(actionContext + 8) = actionDefinition;
        } else if (flags & 0x10) {
            u8 *queueNode = (u8 *)func_02022494(actionContext, 0);
            actionDefinition = *(u8 **)(data_02160244 + BATTLE_SETUP_FALLBACK_ACTION);
            *(u8 **)(*(u8 **)(queueNode + 4) + 8) = actionDefinition;
            *(u8 **)(actionContext + 8) = actionDefinition;
        } else if (*(u16 *)(queueEntry + BATTLE_QUEUE_FLAGS) & BATTLE_SETUP_QUEUE_SPECIAL) {
            u8 *queueNode = (u8 *)func_02022494(actionContext, 0);
            actionDefinition = *(u8 **)(data_02160244 + BATTLE_SETUP_FALLBACK_ACTION);
            *(u8 **)(*(u8 **)(queueNode + 4) + 8) = actionDefinition;
            *(u8 **)(actionContext + 8) = actionDefinition;
        } else if (flags & 4) {
            u8 *queueNode = (u8 *)func_02022494(actionContext, 0);
            queueEntry = *(u8 **)(queueNode + 4);
            {
                u32 seed = gLcgState[1] * gLcgState[0] + gLcgState[2];
                u16 roll = (u16)(((seed >> 16) * 100) >> 16);
                actionDefinition = *(u8 **)(queueEntry + 8);
                gLcgState[0] = seed;
                if (roll < 25) {
                    if (actionDefinition[0] == 5) {
                        func_020220b0(actionDefinition[1], 1);
                    }
                    if (actionDefinition[0] == 6) {
                        *(u16 *)(*(u8 **)(actor + BATTLE_SETUP_UNIT) + 0x5a) = 100;
                    }
                    actionDefinition = *(u8 **)(data_02160244 + BATTLE_SETUP_FALLBACK_ACTION);
                    *(u8 **)(queueEntry + 8) = actionDefinition;
                    *(u8 **)(actionContext + 8) = actionDefinition;
                }
            }
        }
    }

    {
        u8 *p = *(u8 **)(actor + BATTLE_SETUP_UNIT);
        if (p[0] == 0) {
            if (*(void **)(actionContext + 8) == NULL) {
                return;
            }
            *(void **)(actor + BATTLE_SETUP_MOTION) = load_battle_motion(*(u16 *)(actor + 0x8c), *(u16 *)(actionDefinition + 0x18));
        } else if (p[0] == 1) {
            u16 motionId = (u16)(((*(u16 *)(p + 0x4c) / 10) * 10) + 1);
            *(void **)(actor + BATTLE_SETUP_MOTION) = load_battle_motion(motionId, *(u16 *)(actionDefinition + 0x18));
        }
    }
}

void func_020d64c8(Struct020d64c8 *arg0) {
    s16 *p = func_02022494(arg0, 0);
    arg0->unk_52 = *p;
}

void func_020d64e4(void *actor) {
 /* Resolve the action once, select its startup animation when allowed, and reset startup counters. */
 u8 *actionContext=*(u8 **)((u8 *)actor+BATTLE_ACTOR_ACTION_CONTEXT);
 s32 suppressAnimation;
 u8 *queueEntry;
 if (!(*(u16 *)(actionContext+0x22)&1)) {
  *(u16 *)(actionContext+0x22)|=1;
  func_020d626c(actor);
 }
 suppressAnimation=*(u32 *)(actionContext+0x18)&8;
 queueEntry=*(u8 **)(actionContext+0xc);
 if (!(*(u32 *)(*(u8 **)((u8 *)actor+BATTLE_SETUP_UNIT)+0x78)&0x30) &&
     !(*(u16 *)(queueEntry+BATTLE_QUEUE_FLAGS)&BATTLE_SETUP_QUEUE_SPECIAL) && !suppressAnimation)
  actor_set_anim_state(actor,0x12,0);
 *(u32 *)(actionContext+0x24)=0x14;
 *(u16 *)(actionContext+0x1c)=0;
 *(u32 *)(actionContext+0x14)=0;
}

