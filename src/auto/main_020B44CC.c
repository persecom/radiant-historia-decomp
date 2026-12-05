/* 23 functions from 0x020B44CC to 0x020B5364 (main), found by ds-decomp. */
#include "common.h"
#include "shop_ui.h"
extern u8 *data_02162880,*data_02160c38,*data_02160244;
extern s32 data_02162820[],data_021601d4;
extern void func_020020f8(void *,void *,void *);
extern void func_020dd9b4(u32,void *);
extern void actor_set_anim_state(u32,u8,s32);
extern s32 func_02117d80(void);
extern void func_020a994c(void *),func_020a98ac(void *);
extern void func_020bb294(void *,s32),func_0210cef8(void),func_0210c9cc(void *);

extern s32 data_02162884, data_02162814;
extern void func_020aad6c(void);
extern s32 func_020aad7c(void);
extern s32 func_020ab024(u8 *);
extern s32 func_020ac0b0(u8 *);
extern s32 func_020aadf8(void);
extern s32 func_020ab140(u8 *, u8 *);
extern void func_020aeda0(void);
extern s32 func_020b3d88(void);
extern void func_020aae98(void);
extern void func_020aaf08(void);
extern void func_020aac90(void);

extern void func_020ec548(void *);
extern void func_020b4c00(u8 *);
extern u8 *func_020b3890(void);
extern void func_02022160(void *);
extern u8 *func_020b3880(void);
extern void func_0210dba0(void *);
extern void func_0210dbe8(void *);
extern void func_0210dac8(void *);
extern void func_0210c5dc(void *);
extern void func_0210e290(s32);
extern void func_0210f138(void);
extern void func_020a2c20(void);
extern void func_0210f6d4(void);
extern void func_020b4440(void);
extern void func_02108ffc(void);
extern void func_020a2e24(void);
extern void func_020bd2cc(void);
extern void func_020bc844(void);
extern void func_020ade0c(void);
extern void *data_021601e0[];
extern void *data_02162858;
extern void *data_02162854;
extern u8 *data_021601e8;
extern void *data_02155c3c;
extern void *func_0210c594(s32, void *);
extern void func_021167ac(void *, s32);
extern u8 *func_020b3fd8(void);
extern void func_020b4150(void);
extern void func_020b41b8(u8);
extern void func_020b40a4(u32, s32 *, s32 *);
extern void func_020b4058(void);
extern u8 *func_020b4044(void);
extern u8 func_020b3be8(u16, s32);
extern void func_020aadd8(void);
extern s32 func_020b3a28(void);
extern void func_020af2c8(s32);
extern u8 *func_020ec294(void *, s32, s32, s32);
extern u8 *func_0210c924(void *, void *);
extern u8 *data_021626e8;
extern u32 data_02162834;
extern char data_02150ccc[];
extern char data_02150cf0[];
extern void func_02002128(u32 *, u32, u8 *);
extern u32 func_02002080(u32, u32);
extern void func_02005e80(char *, const char *, ...);
extern s32 func_020b4b40(char *, void *, u8);
#include "event_motion.h"
#include "gx_registers.h"
typedef EventMotionVector Unk12_020b4d14;
extern void func_020b5364(void);
extern void func_020b4f18(void);
extern void func_0210d9e4(void *);
extern void func_0210dab0(void *);
extern void func_021167f0(void *, void *);
extern void linked_list_remove(void *, void *);
extern void func_0210da14(void *);
extern void func_0210c970(void *);
void func_020b44cc(void) {
    /* Unregister shop tasks, free its work area, and restore shared display state. */
    u8 *shop = func_020b3880();
    func_0210dba0(shop + SHOP_SCENE_DRAW_TASK);
    func_0210dbe8(shop + SHOP_PANEL_DRAW_TASK);
    func_0210dac8(shop);
    if (data_021601e0[1] != NULL) {
        func_0210c5dc(data_021601e0[1]);
    }
    data_021601e0[1] = NULL;
    func_0210e290(0);
    data_02162858 = NULL;
    data_02162854 = NULL;
    func_0210f138();
}

void func_020b453c(void) {
    /* Reset main BG3 scrolling and enable all backgrounds and sprites for the shop. */
    *(volatile u32 *)GX_REG_BG3_SCROLL = 0;
    *(volatile u32 *)GX_REG_DISPCNT = (*(volatile u32 *)GX_REG_DISPCNT & ~GX_DISPLAY_PLANES_MASK) | GX_DISPLAY_PLANES_MASK;
}

/* Initialize shop graphics, install display callbacks, and start the shop tasks. */
void func_020b4564(void) {
    func_020a2c20();
    func_0210f6d4();
    data_02162858 = (void *)func_020b453c;
    data_02162854 = (void *)func_020b453c;
    func_020b4440();
    func_02108ffc();
}

void func_020b459c(void) {
    func_02022160(*(void **)(func_020b3890() + 0x258));
}

void func_020b45b0(void) {
    func_020a2e24();
    func_020bd2cc();
    func_020bc844();
    func_020ade0c();
    func_020b44cc();
}

/* Rebuild the shop item list, select its first category item, and refresh equipment preview. */
void func_020b45cc(void) {
    s32 categoryEnd;
    s32 categoryStart;
    u8 *shop = func_020b3880();
    u8 *itemList = func_020b3fd8();
    u8 *selection = func_020b3890();
    func_020b4150();
    func_020b41b8((u8)*(u32 *)(shop + SHOP_MAIN_SELECTED_OPTION));
    func_020b40a4(*(u32 *)(itemList + SHOP_LIST_CATEGORY_FILTER), &categoryEnd, &categoryStart);
    {
        s32 *cursorFields = (s32 *)(itemList + SHOP_LIST_CURSOR_BASE);
        s32 firstItem = categoryStart;
        cursorFields[(SHOP_LIST_FIRST_ITEM - SHOP_LIST_CURSOR_BASE) / 4] = firstItem;
        cursorFields[(SHOP_LIST_SELECTED_ITEM - SHOP_LIST_CURSOR_BASE) / 4] = firstItem;
    }
    func_020b4058();
    *(u8 *)(selection + SHOP_MODE) = func_020b3be8(*(u16 *)(func_020b4044() + SHOP_ITEM_ID), 0);
    func_020aadd8();
    if (func_020b3a28() == 1) {
        func_020af2c8(1);
    } else {
        func_020af2c8(0);
    }
}

/* Advance shop opening, selection, submenu input, and the closing fade. */
void func_020b4670(void) {
u8 *shop=func_020b3880();
s32 result;
func_020b3890();
switch(*(s32 *)(shop+SHOP_PHASE)) {
case SHOP_OPEN_MAIN: func_020aad6c(); *(s32 *)(shop+SHOP_PHASE)=SHOP_WAIT_MAIN; break;
case SHOP_WAIT_MAIN: if(func_020aad7c()==1) *(s32 *)(shop+SHOP_PHASE)=SHOP_MAIN_INPUT; break;
case SHOP_MAIN_INPUT:
result=func_020ab024(shop);
if(result==0) result=func_020ac0b0(shop);
if(result==1) {func_020b45cc(); *(s32 *)(shop+SHOP_PHASE)=SHOP_WAIT_SUBMENU;}
else if(result==3) {*(s32 *)(shop+SHOP_PHASE)=SHOP_FADE_OUT; *(s32 *)(shop+SHOP_DELAY)=8;}
break;
case SHOP_WAIT_SUBMENU: if(func_020aadf8()==1) *(s32 *)(shop+SHOP_PHASE)=SHOP_SUBMENU_INPUT; break;
case SHOP_SUBMENU_INPUT:
result=func_020ab140(shop,shop+SHOP_SUBMENU_STATE);
if(func_020b3a28()==1) func_020af2c8(1); else func_020af2c8(0);
if(result==4) *(s32 *)(shop+SHOP_PHASE)=SHOP_FADE_OUT;
else if(result==3) {func_020aeda0(); *(s32 *)(shop+SHOP_PHASE)=SHOP_OPEN_MAIN;}
if(func_020b3d88()!=0) {func_020aae98();func_020aaf08();}
break;
case SHOP_FADE_OUT:
if(--*(s32 *)(shop+SHOP_DELAY)<0) *(s32 *)(shop+SHOP_DELAY)=0;
data_02162884 = (*(s32 *)(shop+SHOP_DELAY)<<4)/8-16;
data_02162814 = (*(s32 *)(shop+SHOP_DELAY)<<4)/8-16;
if(*(s32 *)(shop+SHOP_DELAY)==0) {func_020aeda0();func_020b459c();*(s32 *)(shop+SHOP_PHASE)=SHOP_COMPLETE;}
break;
case SHOP_COMPLETE: *(s32 *)(shop+SHOP_FINISHED)=1;break;
}
if(*(s32 *)(shop+SHOP_PHASE)>=1 && *(s32 *)(shop+SHOP_PHASE)<=5) func_020aac90();
}

void func_020b485c(void) {
    /* Allocate the shop object manager and its two sliding-model records, then initialize its list. */
    data_021601e8 = func_0210c594(SHOP_OBJECT_MANAGER_BYTES, data_02155c3c);
    *(void **)(data_021601e8 + SHOP_OBJECT_MANAGER_SLIDE_0) = func_0210c594(SHOP_SLIDE_RECORD_BYTES, data_02155c3c);
    *(void **)(data_021601e8 + SHOP_OBJECT_MANAGER_SLIDE_1) = func_0210c594(SHOP_SLIDE_RECORD_BYTES, data_02155c3c);
    func_021167ac(data_021601e8, SHOP_OBJECT_LIST_LINK_OFFSET);
}

/* Destroy every shop object, both sliding models, and their owning manager. */
void func_020b48bc(void) {
    if (data_021601e8 == NULL) return;
    while (*(void **)data_021601e8 != NULL)
        func_020b4c00(*(u8 **)data_021601e8);
    if (*(void **)(data_021601e8 + SHOP_OBJECT_MANAGER_SLIDE_0) != NULL) {
        if (**(void ***)(data_021601e8 + SHOP_OBJECT_MANAGER_SLIDE_0) != NULL)
            func_020ec548(**(void ***)(data_021601e8 + SHOP_OBJECT_MANAGER_SLIDE_0));
        if (*(void **)(data_021601e8 + SHOP_OBJECT_MANAGER_SLIDE_0) != NULL) {
            func_0210c5dc(*(void **)(data_021601e8 + SHOP_OBJECT_MANAGER_SLIDE_0));
            *(void **)(data_021601e8 + SHOP_OBJECT_MANAGER_SLIDE_0) = NULL;
        }
    }
    if (*(void **)(data_021601e8 + SHOP_OBJECT_MANAGER_SLIDE_1) != NULL) {
        if (**(void ***)(data_021601e8 + SHOP_OBJECT_MANAGER_SLIDE_1) != NULL)
            func_020ec548(**(void ***)(data_021601e8 + SHOP_OBJECT_MANAGER_SLIDE_1));
        if (*(void **)(data_021601e8 + SHOP_OBJECT_MANAGER_SLIDE_1) != NULL) {
            func_0210c5dc(*(void **)(data_021601e8 + SHOP_OBJECT_MANAGER_SLIDE_1));
            *(void **)(data_021601e8 + SHOP_OBJECT_MANAGER_SLIDE_1) = NULL;
        }
    }
    if (data_021601e8 != NULL) {
        func_0210c5dc(data_021601e8);
        data_021601e8 = NULL;
    }
}

void *func_020b498c(void *resourceId, s32 side, s32 resourceBlock) {
    /* Create a shop model at the chosen screen edge with its shared height and depth. */
    u8 *model = func_020ec294(resourceId, 0, SHOP_SLIDE_RESOURCE_VALUE, resourceBlock << SHOP_SLIDE_RESOURCE_BLOCK_SHIFT);
    if (side == SHOP_SLIDE_LEFT) {
        *(u32 *)(model + SHOP_SLIDE_MODEL_X) = 0;
        *(u8 *)(*(u8 **)(*(u8 **)model + 8) + SHOP_SLIDE_RESOURCE_DRAW_FLAGS) |= SHOP_SLIDE_RESOURCE_FLAG_2;
    } else if (side == SHOP_SLIDE_RIGHT) {
        *(u32 *)(model + SHOP_SLIDE_MODEL_X) = 0x100000;
    }
    *(u32 *)(model + SHOP_SLIDE_MODEL_Y) = SHOP_SLIDE_INITIAL_Y;
    *(u32 *)(model + SHOP_SLIDE_MODEL_Z) = SHOP_SLIDE_INITIAL_Z;
    return model;
}

void func_020b49f0(u8 *slide) {
    /* Slide a shop model toward or away from the center, destroying it after exit. */
    u8 *model = *(u8 **)(slide + SHOP_SLIDE_OBJECT);
    if (model == NULL) {
        return;
    }
    if (slide[SHOP_SLIDE_FLAGS] & SHOP_SLIDE_IN) {
        *(u32 *)(model + SHOP_SLIDE_MODEL_FLAGS) |= 1;
        *(volatile s16 *)(slide + SHOP_SLIDE_DISTANCE) += SHOP_SLIDE_STEP;
        if (*(volatile s16 *)(slide + SHOP_SLIDE_DISTANCE) > SHOP_SLIDE_LIMIT) {
            *(volatile s16 *)(slide + SHOP_SLIDE_DISTANCE) = SHOP_SLIDE_LIMIT;
        }
        if (slide[SHOP_SLIDE_SIDE] == 0) {
            *(s32 *)(model + SHOP_SLIDE_MODEL_X) = *(s16 *)(slide + SHOP_SLIDE_DISTANCE) << 12;
        } else if (slide[SHOP_SLIDE_SIDE] == 1) {
            *(s32 *)(model + SHOP_SLIDE_MODEL_X) = (SHOP_SCREEN_WIDTH - *(s16 *)(slide + SHOP_SLIDE_DISTANCE)) << 12;
        }
    } else if (slide[SHOP_SLIDE_FLAGS] & SHOP_SLIDE_OUT) {
        *(u32 *)(model + SHOP_SLIDE_MODEL_FLAGS) |= 1;
        *(volatile s16 *)(slide + SHOP_SLIDE_DISTANCE) -= SHOP_SLIDE_STEP;
        if (*(volatile s16 *)(slide + SHOP_SLIDE_DISTANCE) < 0) {
            *(volatile s16 *)(slide + SHOP_SLIDE_DISTANCE) = 0;
        }
        if (slide[SHOP_SLIDE_SIDE] == 0) {
            *(s32 *)(model + SHOP_SLIDE_MODEL_X) = *(s16 *)(slide + SHOP_SLIDE_DISTANCE) << 12;
        } else if (slide[SHOP_SLIDE_SIDE] == 1) {
            *(s32 *)(model + SHOP_SLIDE_MODEL_X) = (SHOP_SCREEN_WIDTH - *(s16 *)(slide + SHOP_SLIDE_DISTANCE)) << 12;
        }
        if (*(s16 *)(slide + SHOP_SLIDE_DISTANCE) == 0) {
            func_020ec548(*(void **)(slide + SHOP_SLIDE_OBJECT));
            *(void **)(slide + SHOP_SLIDE_OBJECT) = NULL;
            slide[SHOP_SLIDE_FLAGS] &= 0xfd;
        }
    }
}

void func_020b4af0(void *arg0) {
    if (arg0 != NULL) {
        func_020ec548(arg0);
    }
}

/* Find a shop event task by the parameter supplied when its script was loaded. */
void *func_020b4b04(u16 taskParameter) {
    u8 *task = *(u8 **)data_021601e8;
    while (task != NULL) {
        if (*(u16 *)(task + EVENT_TASK_PARAMETER) == taskParameter) {
            return task;
        }
        task = *(u8 **)(task + EVENT_TASK_NEXT);
    }
    return NULL;
}

s32 func_020b4b40(char *scriptPath, void *taskParameter, u8 scheduleMode) {
    /* Load an event script, attach its task context, and register it for updates. */
    u8 *task = func_0210c594(EVENT_TASK_BYTES, data_02155c3c);
    u8 *script = func_0210c924(scriptPath, (void *)func_020b5364);
    *(u8 **)(task + EVENT_TASK_SCRIPT) = script;
    if (script == NULL) {
        if (task != NULL) {
            func_0210c5dc(task);
        }
        return 0;
    }
    *(void **)(script + SCRIPT_INTERPRETER_CONTEXT) = task;
    *(void **)(task + EVENT_TASK_CALLBACK) = (void *)func_020b4f18;
    *(u32 *)(task + EVENT_TASK_KIND) = EVENT_TASK_KIND_SCRIPT;
    *(void **)(task + EVENT_TASK_CONTEXT) = task;
    if (scheduleMode == 0) {
        func_0210d9e4(task);
    } else if (scheduleMode == 1) {
        func_0210dab0(task);
    }
    *(u8 *)(task + EVENT_TASK_SCHEDULE_MODE) = scheduleMode;
    *(u16 *)(task + EVENT_TASK_PARAMETER) = (u16)(u32)taskParameter;
    func_021167f0(data_021601e8, task);
    return (s32)task;
}

void func_020b4c00(u8 *task) {
    /* Unregister an event script task and release its interpreter and task storage. */
    linked_list_remove(data_021601e8, task);
    if (*(u8 *)(task + EVENT_TASK_SCHEDULE_MODE) == 0) {
        func_0210da14(task);
    } else if (*(u8 *)(task + EVENT_TASK_SCHEDULE_MODE) == 1) {
        func_0210dac8(task);
    }
    func_0210c970(*(void **)(task + EVENT_TASK_SCRIPT));
    if (task != NULL) {
        func_0210c5dc(task);
    }
}

/* Build a battle-event or time-move script path and report whether its task loaded. */
s32 func_020b4c60(u32 eventId, u32 eventVariant, u32 scriptId, void *taskParameter, u8 pathKind, u8 scheduleMode) {
    char scriptPath[EVENT_SCRIPT_PATH_BYTES];
    if (pathKind == EVENT_SCRIPT_PATH_BATTLE) {
        func_02005e80(scriptPath, data_02150ccc, eventId, eventVariant, scriptId);
    } else if (pathKind == EVENT_SCRIPT_PATH_TIME_MOVE) {
        func_02005e80(scriptPath, data_02150cf0, scriptId, taskParameter);
    }
    return func_020b4b40(scriptPath, taskParameter, scheduleMode) != 0 ? 1 : 0;
}

/* Set or clear wait flags on the event task attached to the current script interpreter. */
void func_020b4cd8(u32 waitMask, s32 enabled) {
    u8 *task = *(u8 **)(data_021626e8 + SCRIPT_INTERPRETER_CONTEXT);
    if (enabled == 1) {
        *(u32 *)(task + EVENT_TASK_WAIT_FLAGS) |= waitMask;
        return;
    }
    if (enabled == 0) {
        *(u32 *)(task + EVENT_TASK_WAIT_FLAGS) &= ~waitMask;
    }
}

void func_020b4d14(u8 *motion, u32 *targetPosition, u32 duration) {
    /* Divide target displacement by the adjusted duration and retain the target position. */
    u32 currentPosition = *(u32 *)(motion + EVENT_MOTION_POSITION_POINTER);
    u32 frameCount = duration;
    frameCount >>= data_02162834;
    func_02002128(targetPosition, currentPosition, motion + EVENT_MOTION_STEP_X);
    *(u32 *)(motion + EVENT_MOTION_STEP_X) = func_02002080(*(u32 *)(motion + EVENT_MOTION_STEP_X), frameCount);
    *(u32 *)(motion + EVENT_MOTION_STEP_Y) = func_02002080(*(u32 *)(motion + EVENT_MOTION_STEP_Y), frameCount);
    *(u32 *)(motion + EVENT_MOTION_STEP_Z) = func_02002080(*(u32 *)(motion + EVENT_MOTION_STEP_Z), frameCount);
    *(EventMotionVector *)(motion + EVENT_MOTION_TARGET) = *(EventMotionVector *)targetPosition;
}

/* Apply an event expression, storing comparison results in the event accumulator. */
void func_020b4d84(s32 *destination, u32 operator, s32 operand) {
s32 *event_variables = *(s32 **)(data_021626e8 + 0x10);
switch(operator) {
case SCRIPT_OPERATOR_ADD: *destination += operand; break;
case SCRIPT_OPERATOR_SUBTRACT: *destination -= operand; break;
case SCRIPT_OPERATOR_MULTIPLY: *destination *= operand; break;
case SCRIPT_OPERATOR_DIVIDE: *destination /= operand; break;
case SCRIPT_OPERATOR_REMAINDER: *destination %= operand; break;
case SCRIPT_OPERATOR_ASSIGN: *destination = operand; break;
case SCRIPT_OPERATOR_AND: *destination &= operand; break;
case SCRIPT_OPERATOR_OR: *destination |= operand; break;
case SCRIPT_OPERATOR_XOR: *destination ^= operand; break;
case SCRIPT_OPERATOR_COMPLEMENT: *destination = ~operand; break;
case SCRIPT_OPERATOR_EQUAL: event_variables[EVENT_EXPRESSION_ACCUMULATOR_WORD] = *destination == operand; break;
case SCRIPT_OPERATOR_NOT_EQUAL: event_variables[EVENT_EXPRESSION_ACCUMULATOR_WORD] = *destination != operand; break;
case SCRIPT_OPERATOR_GREATER: event_variables[EVENT_EXPRESSION_ACCUMULATOR_WORD] = *destination > operand; break;
case SCRIPT_OPERATOR_GREATER_EQUAL: event_variables[EVENT_EXPRESSION_ACCUMULATOR_WORD] = *destination >= operand; break;
case SCRIPT_OPERATOR_LESS: event_variables[EVENT_EXPRESSION_ACCUMULATOR_WORD] = *destination < operand; break;
case SCRIPT_OPERATOR_LESS_EQUAL: event_variables[EVENT_EXPRESSION_ACCUMULATOR_WORD] = *destination <= operand; break;
}
}

/* Advance the event script after its waits complete, or destroy the finished task. */
void func_020b4f18(void){
    u8 *task=data_02162880;
    s32 one=1,zero=0;
    u8 *script;
    func_020b49f0(*(u8 **)(data_021601e8+12));
    func_020b49f0(*(u8 **)(data_021601e8+16));
    script=*(u8 **)(task + EVENT_TASK_SCRIPT);
    if(*(s32 *)(script+8)!=0)goto cleanup;
    if(*(u32 *)(task + EVENT_TASK_WAIT_FLAGS)&4)return;
    if(*(s32 *)(task + EVENT_TASK_DELAY)){
        *(s32 *)(task + EVENT_TASK_DELAY)-=data_02162820[0];
        if(*(s32 *)(task + EVENT_TASK_DELAY)>0)return;
        *(s32 *)(task + EVENT_TASK_DELAY)=zero;
    }
    if(*(u32 *)(task + EVENT_TASK_WAIT_FLAGS)&1){
        if((*(u32 *)(data_02160c38+44)|*(u32 *)(data_02160c38+48)|*(u32 *)(data_02160c38+52))!=0)return;
        *(u32 *)(task + EVENT_TASK_WAIT_FLAGS)&=~1;
    }
    if(*(u32 *)(task + EVENT_TASK_WAIT_FLAGS)&2){
        if((*(u32 *)(task + EVENT_TASK_MOVE_STEP_X)|*(u32 *)(task + EVENT_TASK_MOVE_STEP_Y)|*(u32 *)(task + EVENT_TASK_MOVE_STEP_Z))!=0){
            s32 *position=*(s32 **)(task + EVENT_TASK_MOVE_POSITION);
            s32 signsBefore,signsAfter;
            signsBefore=((*(s32 *)(task + EVENT_TASK_MOVE_TARGET_X)-position[0])>=0)|(((*(s32 *)(task + EVENT_TASK_MOVE_TARGET_Y)-position[1])>=0)<<1)|(((*(s32 *)(task + EVENT_TASK_MOVE_TARGET_Z)-position[2])>=0)<<2);
            func_020020f8(position,task + EVENT_TASK_MOVE_STEP_X,position);
            {
                s32 *updatedPosition=*(s32 **)(task + EVENT_TASK_MOVE_POSITION);
                signsAfter=((*(s32 *)(task + EVENT_TASK_MOVE_TARGET_X)-updatedPosition[0])>=0)|(((*(s32 *)(task + EVENT_TASK_MOVE_TARGET_Y)-updatedPosition[1])>=0)<<1)|(((*(s32 *)(task + EVENT_TASK_MOVE_TARGET_Z)-updatedPosition[2])>=0)<<2);
                if(signsBefore==signsAfter)return;
                updatedPosition[0]=*(s32 *)(task + EVENT_TASK_MOVE_TARGET_X);updatedPosition[1]=*(s32 *)(task + EVENT_TASK_MOVE_TARGET_Y);updatedPosition[2]=*(s32 *)(task + EVENT_TASK_MOVE_TARGET_Z);
                *(s32 *)(task + EVENT_TASK_MOVE_STEP_X)=zero;*(s32 *)(task + EVENT_TASK_MOVE_STEP_Y)=zero;*(s32 *)(task + EVENT_TASK_MOVE_STEP_Z)=zero;return;
            }
        }
        *(u32 *)(task + EVENT_TASK_WAIT_FLAGS)&=~2;
    }
    if(*(u32 *)(task + EVENT_TASK_WAIT_FLAGS)&8){
        s32 animationReady=0;u32 actor=*(u32 *)(task + EVENT_TASK_ACTOR);
        func_020dd9b4(actor,&animationReady);
        if(!animationReady)return;
        actor_set_anim_state(actor,task[EVENT_TASK_ANIM_STATE],zero);
        *(u32 *)(task + EVENT_TASK_WAIT_FLAGS)&=~8;
    }
    if(*(u32 *)(task + EVENT_TASK_WAIT_FLAGS)&16){
        s32 animationReady=0; s32 atStart=0;
        func_020dd9b4(*(u32 *)(task + EVENT_TASK_ACTOR),&animationReady);
        if(func_02117d80()==0)atStart=1;
        if(task[EVENT_TASK_ANIM_STATE]==atStart)return;
        *(u32 *)(task + EVENT_TASK_WAIT_FLAGS)&=~16;
    }
    if(*(u32 *)(task + EVENT_TASK_WAIT_FLAGS)&32){if(!(*(u32 *)(*(u8 **)(data_021601e8+20)+0x108)&4))return;*(u32 *)(task + EVENT_TASK_WAIT_FLAGS)&=~32;}
    if(*(u32 *)(task + EVENT_TASK_WAIT_FLAGS)&64){if(!(*(u32 *)(*(u8 **)(data_021601e8+20)+0x108)&4))return;*(u32 *)(task + EVENT_TASK_WAIT_FLAGS)&=~64;}
    if(*(u32 *)(task + EVENT_TASK_WAIT_FLAGS)&128){if(!(*(u32 *)(data_02160244+0x7c)&4))return;*(u32 *)(task + EVENT_TASK_WAIT_FLAGS)&=~128;}
    if((*(u32 *)(task + EVENT_TASK_WAIT_FLAGS)&256) && data_021601d4){
        u8 *message=*(u8 **)(data_021601e8+20);
        *(s32 *)(message+256)+=1;
        if(*(s32 *)(message+16)){
            func_020a994c(message+76);func_020bb294(message,one);
            *(u32 *)(message+264)&=~8;
            if(*(s32 *)(message+220)==0){data_021601d4=0;func_020b4cd8(256,0);}
            else{func_020a98ac(message+76);*(u32 *)(message+264)&=~4;*(u16 *)(message+268)&=0xffbf;func_020b4cd8(32,one);data_021601d4=zero;func_0210cef8();}
        }
    }
    func_0210c9cc(script);return;
    cleanup:func_020b4c00(task);
}

void func_020b52e0(u32 arg0) {
    *(u32 *)(data_021601e8 + 0x14) = arg0;
}

/* Enable or disable centered presentation for the shared event message. */
void func_020b52f4(s32 centered) {
    u8 *message = *(u8 **)(data_021601e8 + SHOP_OBJECT_MANAGER_MESSAGE);
    if (centered != 0) {
        *(u32 *)(message + EVENT_MESSAGE_FLAGS) |= EVENT_MESSAGE_CENTERED;
    } else if (centered == 0) {
        *(u32 *)(message + EVENT_MESSAGE_FLAGS) &= ~EVENT_MESSAGE_CENTERED;
    }
}

/* Set or clear presentation flag 0x20 on the shared event message. */
void func_020b532c(u32 enabled) {
    u8 *message = *(u8 **)(data_021601e8 + SHOP_OBJECT_MANAGER_MESSAGE);
    volatile u32 *messageFlags = (volatile u32 *)(message + EVENT_MESSAGE_FLAGS);
    if (enabled != 0) {
        *messageFlags |= 0x20;
        return;
    }
    if (enabled == 0) {
        *messageFlags &= ~0x20;
    }
}

