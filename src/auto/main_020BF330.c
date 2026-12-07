/* 19 functions from 0x020BF330 to 0x020C0284 (main), found by ds-decomp. */
#include "common.h"
#include "number_sprite.h"
#include "battle_popup.h"
#include "event_model_draw.h"
#include "field_camera_effect.h"
extern const Unk_020bfb44 data_02143de0;
extern void func_020c0018(s16, s16, s32, s32, u8, s16);
extern const Unk_020bfb44 data_02143e08;
extern void func_020a3bbc(s32);
extern void func_021098ac(void *);
typedef struct { s32 a,b; u16 c,pad; s32 d,e,f,g; s32 x,y,z,w,speed; u16 kind,h,i,j; s32 timer; u8 *owner; u16 state; u8 rest[10]; } Unk_020bfd78;
extern u32 gLcgState[3];
#define RH_RANDOM(n) ((u16)((((gLcgState[0] = gLcgState[1] * gLcgState[0] + gLcgState[2]) >> 16) * (n)) >> 16))
extern u8 *data_02160244;
extern u8 *func_020ec950(s32);
extern void func_020ec548(void *);

extern void func_021082d0(void);
extern void func_02008f74(void *, s32, u32);
extern void func_02009008(void *, void *, u32);
extern void func_020bf00c(void *, void *, void *, f32);
extern void func_020ec9d0(s32, s32);
extern void func_020eca2c(s32);
extern u32 data_02155bac;
extern u32 data_02155c3c;
extern u8 *func_020ec294(u16, u16, s32, s32);
extern void func_020ec88c(void *, s32, s32);
extern void func_020ec8cc(void *, s32, s32);
extern u8 *func_0210c594(s32, u32);
extern void func_021167ac(void *, s32);
extern void func_0210d9e4(void *);
extern void func_0210db70(void *);
extern void func_02066eac(s32);
extern void func_020bf768(void);
extern void func_020bfb44(void);

typedef struct Unk_020bf65c {
    void (*unk00)(void);
    s32 unk04;
    u8 unk08[0xc];
    void (*unk14)(void);
    s32 unk18;
    u8 unk1c[0xc];
    u8 unk28[0xc];
    s32 unk34;
} Unk_020bf65c;
extern u8 *data_02160214;
extern void func_0210da14(void *);
extern void func_0210dba0(void *);
extern void func_0210c5dc(void *);
extern void func_02066f9c(void);
extern void linked_list_remove(void *, void *);
extern void func_020bff30(void *arg0);
void func_020bf330(void *arg0) {
    func_02008f74(arg0, 0, 0x2c);
}

/* Initialize a linear camera track and place its current result at the start. */
void func_020bf344(u8 *motion, void *start, void *end, s32 durationFrames) {
    *(f32 *)motion = (f32)durationFrames;
    *(f32 *)(motion + FIELD_CAMERA_LINEAR_FRACTION) = 0.0f;
    func_02009008(start, motion + FIELD_CAMERA_LINEAR_START, FIELD_CAMERA_LINEAR_VECTOR_BYTES);
    func_02009008(end, motion + FIELD_CAMERA_LINEAR_END, FIELD_CAMERA_LINEAR_VECTOR_BYTES);
    func_02009008(motion + FIELD_CAMERA_LINEAR_START, motion + FIELD_CAMERA_LINEAR_RESULT_X, FIELD_CAMERA_LINEAR_VECTOR_BYTES);
}

/* Evaluate the linear camera track while its interpolation fraction is at most one. */
s32 func_020bf3a0(u8 *motion, f32 fraction) {
    u8 interpolatedPosition[FIELD_CAMERA_LINEAR_VECTOR_BYTES];
    if (fraction > 1.0f) {
        return 0;
    }
    func_020bf00c(interpolatedPosition, motion + FIELD_CAMERA_LINEAR_START, motion + FIELD_CAMERA_LINEAR_END, fraction);
    func_02009008(interpolatedPosition, motion + FIELD_CAMERA_LINEAR_RESULT_X, FIELD_CAMERA_LINEAR_VECTOR_BYTES);
    return 1;
}

void func_020bf3fc(void) {
    func_021082d0();
}

extern void func_021082ec(void);
void func_020bf408(void) {
    func_021082ec();
}

/* Enable or disable battle model drawing on both actor draw queues. */
void func_020bf414(s32 enabled) {
    if (enabled != 0) {
        func_020ec9d0(BATTLE_DISPLAY_DRAW_PRIORITY, ACTOR_DRAW_CURRENT_QUEUE);
        func_020ec9d0(BATTLE_DISPLAY_DRAW_PRIORITY, ACTOR_DRAW_ALTERNATE_QUEUE);
    } else {
        func_020eca2c(ACTOR_DRAW_CURRENT_QUEUE);
        func_020eca2c(ACTOR_DRAW_ALTERNATE_QUEUE);
    }
}

/* Create a battle display model in its slot's resource region at the default position. */
u8 *func_020bf458(s32 resourceId, s32 slotIndex) {
    u8 *model;
    data_02155bac = 0;
    model = func_020ec294((u16)resourceId, (u16)(slotIndex + 2), 0x1800, slotIndex * 0x1800);
    data_02155bac = 1;
    *(u16 *)(model + 0x10) = 0;
    *(u32 *)(model + EVENT_MODEL_X) = 0x80000;
    *(u32 *)(model + EVENT_MODEL_Y) = 0x60000;
    *(u32 *)(model + EVENT_MODEL_Z) = 0x28a000;
    func_020ec88c(model, 0, 0);
    func_020ec8cc(model, 0, 1);
    return model;
}

/* Allocate a zeroed battle display slot for a party member, with no model attached. */
void *func_020bf4dc(s32 partySlotIndex) {
    u8 *slot = func_0210c594(BATTLE_DISPLAY_SLOT_BYTES, data_02155c3c);
    *(s32 *)(slot + BATTLE_DISPLAY_SLOT_PARTY_INDEX) = partySlotIndex;
    *(u32 *)(slot + BATTLE_DISPLAY_SLOT_MODEL) = 0;
    return slot;
}

/* Create, position, or remove one of the three battle display models according to its slot state. */
int func_020bf508(u32 slotIndex, int requestedState, int screenX, int screenY, s16 depth) {
    u8 *slot;
    u8 *model;
    int zero = 0;
    if (slotIndex >= BATTLE_DISPLAY_SLOT_COUNT) return zero;
    slot = *(u8 **)(data_02160244 + BATTLE_DISPLAY_SLOTS + slotIndex * 4);
    if (!slot) return zero;
    if (requestedState) *(int *)(slot + BATTLE_DISPLAY_SLOT_STATE) = requestedState;
    if (*(int *)(slot + BATTLE_DISPLAY_SLOT_STATE) == BATTLE_DISPLAY_CREATE) {
        if (!*(void **)(slot + BATTLE_DISPLAY_SLOT_MODEL)) {
            model = func_020bf458(*(int *)(slot + BATTLE_DISPLAY_SLOT_RESOURCE), *(int *)slot - 1);
            *(u32 *)(model + 0x28) |= 4;
            func_020ec8cc(model, 0, 0);
            *(void **)(slot + BATTLE_DISPLAY_SLOT_MODEL) = model;
        }
        *(int *)(slot + BATTLE_DISPLAY_SLOT_STATE) = BATTLE_DISPLAY_UPDATE;
    } else if (*(int *)(slot + BATTLE_DISPLAY_SLOT_STATE) == BATTLE_DISPLAY_REMOVE) {
        model = func_020ec950(*(int *)slot + 1);
        func_020ec8cc(model, zero, zero);
        func_020ec548(model);
        *(int *)(slot + BATTLE_DISPLAY_SLOT_MODEL) = zero;
        *(int *)(slot + BATTLE_DISPLAY_SLOT_STATE) = zero;
    } else if (*(int *)(slot + BATTLE_DISPLAY_SLOT_STATE) == BATTLE_DISPLAY_UPDATE) {
        model = func_020ec950(*(int *)slot + 1);
        if (model) {
            *(int *)(model + 0x14) = screenX << 12;
            *(int *)(model + 0x18) = screenY << 12;
            *(int *)(model + 0x1c) = depth << 12;
            *(*(u8 **)(*(u8 **)model + 8) + EVENT_MODEL_ALPHA) = 31;
            func_020ec8cc(model, 1, 0);
        }
    } else if (*(int *)(slot + BATTLE_DISPLAY_SLOT_STATE) == BATTLE_DISPLAY_RESET) {
        *(int *)(slot + BATTLE_DISPLAY_SLOT_STATE) = zero;
        model = func_020ec950(*(int *)slot + 1);
        if (!model) return zero;
    }
    return 1;
}

/* Create the battle popup manager and register its update and draw tasks once. */
void func_020bf65c(void) {
    s32 updatePriority = BATTLE_POPUP_UPDATE_PRIORITY;
    if (data_02160214 != NULL) {
        return;
    }
    data_02160214 = (u8 *)func_0210c594(BATTLE_POPUP_MANAGER_SIZE, data_02155c3c);
    func_021167ac(((BattlePopupManager *)data_02160214)->popups, BATTLE_POPUP_NODE_SIZE);
    ((BattlePopupManager *)data_02160214)->unk34 = 0;
    ((BattlePopupManager *)data_02160214)->update = func_020bf768;
    ((BattlePopupManager *)data_02160214)->updatePriority = updatePriority;
    func_0210d9e4(data_02160214);
    ((BattlePopupManager *)data_02160214)->draw = func_020bfb44;
    ((BattlePopupManager *)data_02160214)->drawPriority = updatePriority - BATTLE_POPUP_DRAW_PRIORITY_DELTA;
    func_0210db70(data_02160214 + BATTLE_POPUP_DRAW_TASK_OFFSET);
    func_02066eac(1);
}

/* Remove all battle popups, unregister their tasks, and release popup and effect managers. */
void func_020bf700(void) {
    while (*(void **)((BattlePopupManager *)data_02160214)->popups != NULL) {
        func_020bff30(*(void **)((BattlePopupManager *)data_02160214)->popups);
    }
    func_0210da14(data_02160214);
    func_0210dba0(data_02160214 + BATTLE_POPUP_DRAW_TASK_OFFSET);
    if (data_02160214 != NULL) {
        func_0210c5dc(data_02160214);
        data_02160214 = NULL;
    }
    func_02066f9c();
}

/* Advance battle popup motion and lifetime, then remove finished nodes. */
void func_020bf768(void) {
u8 *popup=*(u8 **)(data_02160214+0x28);
s32 one=1, zero=0;
while(popup) {
*(volatile s16 *)(popup+BATTLE_POPUP_DELAY)-=1;
if(*(volatile s16 *)(popup+BATTLE_POPUP_DELAY)<0) {
*(volatile s16 *)(popup+BATTLE_POPUP_DELAY)=-1;
switch(*(u32 *)(popup+BATTLE_POPUP_KIND)) {
case 1: case 2: case 3: case 4: case 5: case 6: {
u8 *owner=*(u8 **)(popup+BATTLE_POPUP_OWNER);
if(owner) {
*(s32 *)popup=*(s32 *)(owner+0xfc);
if(*(u16 *)(owner+0x8e)==0x353) *(s32 *)(popup+4)=*(s32 *)(owner+0x100)-60;
else *(s32 *)(popup+4)=*(s32 *)(owner+0x100)-20;
*(u16 *)(popup+8)=540;
owner=*(u8 **)(owner+0x118);
if(owner && !*owner) *(u16 *)(popup+BATTLE_POPUP_REVERSE)=zero;
}
*(s32 *)(popup+BATTLE_POPUP_VELOCITY_Y)-=*(s32 *)(popup+BATTLE_POPUP_GRAVITY);
if(!*(u16 *)(popup+BATTLE_POPUP_REVERSE)){
if(*(u32 *)(popup+BATTLE_POPUP_KIND)==1) {
*(s32 *)(popup+BATTLE_POPUP_OFFSET_X)+=*(s32 *)(popup+BATTLE_POPUP_VELOCITY_X);
*(s32 *)(popup+BATTLE_POPUP_OFFSET_Y)-=*(s32 *)(popup+BATTLE_POPUP_VELOCITY_Y);
} else if(*(u32 *)(popup+BATTLE_POPUP_KIND)==4) {
*(s32 *)(popup+BATTLE_POPUP_OFFSET_X)+=*(s32 *)(popup+BATTLE_POPUP_VELOCITY_X);
*(s32 *)(popup+BATTLE_POPUP_OFFSET_Y)-=*(s32 *)(popup+BATTLE_POPUP_VELOCITY_Y);
} else if(*(u32 *)(popup+BATTLE_POPUP_KIND)==2) {
*(s32 *)(popup+BATTLE_POPUP_OFFSET_X)+=*(s32 *)(popup+BATTLE_POPUP_VELOCITY_X);
*(s32 *)(popup+BATTLE_POPUP_OFFSET_Y)-=*(s32 *)(popup+BATTLE_POPUP_VELOCITY_Y)+16;
} else if(*(u32 *)(popup+BATTLE_POPUP_KIND)==6) {
*(s32 *)(popup+BATTLE_POPUP_OFFSET_X)+=*(s32 *)(popup+BATTLE_POPUP_VELOCITY_X);
*(s32 *)(popup+BATTLE_POPUP_OFFSET_Y)-=*(s32 *)(popup+BATTLE_POPUP_VELOCITY_Y)+32;
} else if(*(u32 *)(popup+BATTLE_POPUP_KIND)==5) {
*(s32 *)(popup+BATTLE_POPUP_OFFSET_X)+=*(s32 *)(popup+BATTLE_POPUP_VELOCITY_X);
*(s32 *)(popup+BATTLE_POPUP_OFFSET_Y)-=*(s32 *)(popup+BATTLE_POPUP_VELOCITY_Y)+16;
} else if(*(u32 *)(popup+BATTLE_POPUP_KIND)==3) {
*(s32 *)(popup+BATTLE_POPUP_VELOCITY_X)=zero;
*(s32 *)(popup+BATTLE_POPUP_OFFSET_Y)-=*(s32 *)(popup+BATTLE_POPUP_VELOCITY_Y);
}
} else {
if(*(u32 *)(popup+BATTLE_POPUP_KIND)==3) {*(s32 *)(popup+BATTLE_POPUP_OFFSET_X)=zero;*(s32 *)(popup+BATTLE_POPUP_OFFSET_Y)-=*(s32 *)(popup+BATTLE_POPUP_VELOCITY_Y);}
else {*(s32 *)(popup+BATTLE_POPUP_OFFSET_X)-=*(s32 *)(popup+BATTLE_POPUP_VELOCITY_X);*(s32 *)(popup+BATTLE_POPUP_OFFSET_Y)-=*(s32 *)(popup+BATTLE_POPUP_VELOCITY_Y);}
}
if(*(u32 *)(popup+BATTLE_POPUP_KIND)==3) {
if(++*(u32 *)(popup+BATTLE_POPUP_AGE)>30) {*(u32 *)(popup+BATTLE_POPUP_AGE)=30;*(s32 *)(popup+BATTLE_POPUP_FINISHED)=one;}
} else {
if(++*(u32 *)(popup+BATTLE_POPUP_AGE)>30) {*(u32 *)(popup+BATTLE_POPUP_AGE)=30;*(s32 *)(popup+BATTLE_POPUP_FINISHED)=one;}
}
break;
}
case 7: case 8: case 9: {
u8 *owner;
if(*(u16 *)(popup+BATTLE_POPUP_PHASE)==0) {
*(u32 *)(popup+BATTLE_POPUP_AGE)+=2;
if(*(u32 *)(popup+BATTLE_POPUP_AGE)>30) {*(u16 *)(popup+BATTLE_POPUP_PHASE)=one;*(u32 *)(popup+BATTLE_POPUP_AGE)=zero;*(s32 *)(popup+BATTLE_POPUP_HOLD)=30;}
} else if(*(u16 *)(popup+BATTLE_POPUP_PHASE)==1) {
if(*(u32 *)(popup+BATTLE_POPUP_AGE)) --*(u32 *)(popup+BATTLE_POPUP_AGE);
if(--*(s32 *)(popup+BATTLE_POPUP_HOLD)<0) *(s32 *)(popup+BATTLE_POPUP_FINISHED)=one;
}
owner=*(u8 **)(popup+BATTLE_POPUP_OWNER);
if(owner) {
*(s32 *)(popup+BATTLE_POPUP_OFFSET_X)=zero;*(s32 *)(popup+BATTLE_POPUP_OFFSET_Y)=zero;
if(*(u32 *)(popup+BATTLE_POPUP_KIND)==7) *(s32 *)popup=*(s32 *)(owner+0xfc);
else if(*(u32 *)(popup+BATTLE_POPUP_KIND)==8) *(s32 *)popup=*(s32 *)(owner+0xfc)+16;
else if(*(u32 *)(popup+BATTLE_POPUP_KIND)==9) *(s32 *)popup=*(s32 *)(owner+0xfc)+32;
if(*(u16 *)(popup+BATTLE_POPUP_PHASE)==1) *(s32 *)(popup+4)=*(s32 *)(owner+0x100)-30;
else *(s32 *)(popup+4)=*(s32 *)(owner+0x100)-*(u32 *)(popup+BATTLE_POPUP_AGE);
*(u16 *)(popup+8)=700;
} break;
}
case 10:
*(u32 *)(popup+BATTLE_POPUP_AGE)+=2;
if(*(u32 *)(popup+BATTLE_POPUP_AGE)>40) {*(u32 *)(popup+BATTLE_POPUP_AGE)=40;*(s32 *)(popup+BATTLE_POPUP_FINISHED)=one;}
*(s32 *)(popup+BATTLE_POPUP_OFFSET_X)=zero;*(s32 *)(popup+BATTLE_POPUP_OFFSET_Y)=zero;
*(s32 *)(popup+4)-=2;*(u16 *)(popup+8)=540; break;
case 11: case 12: case 13: case 14: case 15:
*(u32 *)(popup+BATTLE_POPUP_AGE)+=2;
if(*(u32 *)(popup+BATTLE_POPUP_AGE)>40) {*(u32 *)(popup+BATTLE_POPUP_AGE)=40;*(s32 *)(popup+BATTLE_POPUP_FINISHED)=one;}
*(s32 *)(popup+BATTLE_POPUP_OFFSET_X)=zero;*(s32 *)(popup+BATTLE_POPUP_OFFSET_Y)=zero;
{
u8 *owner=*(u8 **)(popup+BATTLE_POPUP_OWNER);
if(owner) {*(s32 *)popup=*(s32 *)(owner+0xfc);*(s32 *)(popup+4)=*(s32 *)(owner+0x100);}
}
*(u16 *)(popup+8)=540;break;
case 16: case 17: case 18: case 19: case 20: case 21:
if(!*(u16 *)(popup+BATTLE_POPUP_PAUSED)) {
*(u32 *)(popup+BATTLE_POPUP_AGE)+=2;
if(*(u32 *)(popup+BATTLE_POPUP_AGE)>40) {*(u32 *)(popup+BATTLE_POPUP_AGE)=40;*(s32 *)(popup+BATTLE_POPUP_FINISHED)=one;}
}
*(s32 *)(popup+BATTLE_POPUP_OFFSET_X)=zero;*(s32 *)(popup+BATTLE_POPUP_OFFSET_Y)=zero;
{
u8 *owner=*(u8 **)(popup+BATTLE_POPUP_OWNER);
if(owner) {*(s32 *)popup=*(s32 *)(owner+0xfc);*(s32 *)(popup+4)=*(s32 *)(owner+0x100);}
}
*(u16 *)(popup+8)=540;break;
}
}
popup=*(u8 **)(popup+BATTLE_POPUP_NEXT);
}
popup=*(u8 **)(data_02160214+0x28);
while(popup) {u8 *next=*(u8 **)(popup+BATTLE_POPUP_NEXT);if(*(s32 *)(popup+BATTLE_POPUP_FINISHED)) func_020bff30(popup);popup=next;}
}

/* Draw active battle popup numbers and the special popup glyph. */
void func_020bfb44(void) {
NumberSpriteQuad draw = data_02143de0;
s32 zero=0;
u8 *popup=*(u8 **)(data_02160214+0x28);
while(popup) {
if(*(s16 *)(popup+BATTLE_POPUP_DELAY)<0) {
switch(*(u32 *)(popup+BATTLE_POPUP_KIND)) {
case 1: case 3: case 4: case 5: case 6:
func_020c0018((s16)(*(s32 *)popup+(*(s32 *)(popup+BATTLE_POPUP_OFFSET_X)>>12)),(s16)(*(s32 *)(popup+4)+(*(s32 *)(popup+BATTLE_POPUP_OFFSET_Y)>>12)),*(s32 *)(popup+0x14),1,1,zero); break;
case 2:
func_020c0018((s16)(*(s32 *)popup+(*(s32 *)(popup+BATTLE_POPUP_OFFSET_X)>>12)),(s16)(*(s32 *)(popup+4)+(*(s32 *)(popup+BATTLE_POPUP_OFFSET_Y)>>12)),*(s32 *)(popup+0x14),5,1,zero); break;
case 7: case 9:
func_020c0018((s16)*(s32 *)popup,(s16)*(s32 *)(popup+4),*(s32 *)(popup+0x14),2,1,zero);break;
case 8:
func_020c0018((s16)*(s32 *)popup,(s16)((s16)*(s32 *)(popup+4)+10),*(s32 *)(popup+0x14),4,1,zero);break;
case 10:
*(volatile u32 *)0x40004a4=0x1f0080;
func_020a3bbc(5);
draw.v[NUMBER_QUAD_TEXTURE_X]=80;draw.v[NUMBER_QUAD_TEXTURE_WIDTH]=26;draw.v[NUMBER_QUAD_TEXTURE_HEIGHT]=11;draw.v[NUMBER_QUAD_WIDTH]=26;draw.v[NUMBER_QUAD_HEIGHT]=11;draw.v[NUMBER_QUAD_TEXTURE_Y]=zero;
draw.v[NUMBER_QUAD_X]=*(s32 *)popup+(*(s32 *)(popup+BATTLE_POPUP_OFFSET_X)>>12)-14;
draw.v[NUMBER_QUAD_Y]=*(s32 *)(popup+4)+(*(s32 *)(popup+BATTLE_POPUP_OFFSET_Y)>>12)-21;
draw.v[NUMBER_QUAD_Z]=*(s16 *)(popup+8);
func_021098ac(&draw);break;
case 0:case 11:case 12:case 13:case 14:case 15:case 16:case 17:case 18:case 19:case 20:case 21:break;
}
}
popup=*(u8 **)(popup+BATTLE_POPUP_NEXT);
}
}

extern void func_021167f0(void *,void *);
/* Enqueue a popup with randomized motion and a short delay when attached to a combatant. */
void func_020bfd78(s32 screenX, s32 screenY, u16 reverse, s32 kind, s32 value, u8 *owner, u16 key, u16 paused) {
    BattlePopup *popup = (BattlePopup *)func_0210c594(0x4c, data_02155c3c);
    s32 zero = 0;
    popup->screenX = screenX; popup->screenY = screenY;
    popup->depth = zero;
    popup->kind = kind; popup->age = zero;
    popup->value = value; popup->hold = zero;
    popup->offsetX = RH_RANDOM(0x1800) - 0xc00;
    popup->offsetY = RH_RANDOM(0x2000) - 0x1000;
    popup->velocityX = RH_RANDOM(0xc00) + 0x2800;
    popup->velocityY = RH_RANDOM(0x1000) + 0x2800;
    popup->gravity = RH_RANDOM(200) + 700;
    popup->finished = zero; popup->key = key; popup->phase = zero; popup->paused = paused;
    popup->owner = owner;
    popup->reverse = reverse; popup->delay = 1;
    {
        u8 *combatant = popup->owner;
        if (combatant) {
            u8 *display = *(u8 **)(combatant + 0x128);
            (*(s16 *)(display + 0xaa))++;
            if (**(u8 **)(combatant + BATTLE_ACTOR_UNIT) == 0) popup->screenY += 10;
            popup->delay = 3;
        }
    }
    func_021167f0(data_02160214 + 0x28, popup);
    (*(s32 *)(data_02160214 + 0x34))++;
}

/* Unlink a battle popup, decrement the active count, and free its storage. */
void func_020bff30(void *popup) {
    *(u32 *)&((BattlePopupManager *)data_02160214)->unk34 -= 1;
    linked_list_remove(((BattlePopupManager *)data_02160214)->popups, popup);
    if (popup != NULL) {
        func_0210c5dc(popup);
    }
}

/* Find the first battle popup with the requested key and pause state. */
void *func_020bff74(u16 key, u16 paused) {
    u8 *popup = *(u8 **)((BattlePopupManager *)data_02160214)->popups;
    while (popup != NULL) {
        if (((BattlePopup *)popup)->key == key && ((BattlePopup *)popup)->paused == paused) {
            return popup;
        }
        popup = *(u8 **)(popup + BATTLE_POPUP_NEXT);
    }
    return NULL;
}

extern u8 *data_02160214;
extern void func_0210da14(void *);
extern void func_0210dba0(void *);
extern void func_0210c5dc(void *);
extern void func_02066f9c(void);
extern void linked_list_remove(void *, void *);
void func_020bff30(void *arg0);
void func_020bffb8(u32 ownerAddress) {
    /* Detach active battle popups from the specified owner. */
    u8 *manager = data_02160214;
    u8 *popup;
    if (manager == NULL) {
        return;
    }
    popup = *(u8 **)((BattlePopupManager *)manager)->popups;
    while (popup != NULL) {
        if (*(u32 *)&((BattlePopup *)popup)->owner == ownerAddress) {
            *(u32 *)&((BattlePopup *)popup)->owner = 0;
        }
        popup = *(u8 **)(popup + BATTLE_POPUP_NEXT);
    }
}

void func_020bfff4(s32 popupKey) {
    /* Mark the paused battle popup with this key as finished, if it exists. */
    u8 *popup = func_020bff74((u16)popupKey, 1);
    if (popup != NULL) {
        *(u32 *)&((BattlePopup *)popup)->finished = 1;
    }
}

/* Draw decimal digits right to left using the selected number texture and size. */
void func_020c0018(s16 x, s16 y, s32 number, s32 textureKind, u8 style, s16 scale) {
    NumberSpriteQuad quad = data_02143e08;
    s32 divisor;
    s16 digitIndex;
    s32 glyphSize;
    s16 width, height;
    *(volatile u32 *)0x40004a4 = 0x1f0080;
    if (textureKind == 0) {
        func_020a3bbc(1);
    } else if (textureKind == 1) {
        func_020a3bbc(5);
    } else if (textureKind == 2) {
        func_020a3bbc(6);
    } else if (textureKind == 3) {
        func_020a3bbc(112);
    } else if (textureKind == 4) {
        func_020a3bbc(7);
    } else if (textureKind == 5) {
        func_020a3bbc(8);
    }
    if (style == 0) {
        width = 8;
        height = 10;
        glyphSize = 0;
    } else if (style == 4) {
        quad.v[NUMBER_QUAD_TEXTURE_X] = 0;
        quad.v[NUMBER_QUAD_TEXTURE_Y] = 0;
        width = scale * 3 + 15;
        height = scale * 3 + 16;
        glyphSize = 5;
    } else if (number < 100) {
        width = 8;
        height = 10;
        glyphSize = 0;
    } else if (number < 500) {
        quad.v[NUMBER_QUAD_TEXTURE_X] = 140;
        quad.v[NUMBER_QUAD_TEXTURE_Y] = 0;
        width = 11;
        height = 14;
        glyphSize = 1;
    } else {
        quad.v[NUMBER_QUAD_TEXTURE_X] = 0;
        quad.v[NUMBER_QUAD_TEXTURE_Y] = 0;
        width = 14;
        height = 19;
        glyphSize = 2;
    }
    if (scale == 0) {
        quad.v[NUMBER_QUAD_TEXTURE_WIDTH] = width;
        quad.v[NUMBER_QUAD_TEXTURE_HEIGHT] = height;
    } else {
        quad.v[NUMBER_QUAD_TEXTURE_WIDTH] = 15;
        quad.v[NUMBER_QUAD_TEXTURE_HEIGHT] = 16;
    }
    quad.v[NUMBER_QUAD_WIDTH] = width;
    quad.v[NUMBER_QUAD_HEIGHT] = height;
    divisor = 1;
    digitIndex = 0;
    do {
        s16 digit;
        if (divisor == 1) {
            digit = number % 10;
        } else {
            digit = (number / divisor) % 10;
        }
        if (glyphSize == 0 || glyphSize == 2) {
            quad.v[NUMBER_QUAD_TEXTURE_X] = digit * width;
        } else if (glyphSize == 1) {
            quad.v[NUMBER_QUAD_TEXTURE_X] = digit * width + 140;
            quad.v[NUMBER_QUAD_TEXTURE_Y] = 0;
        } else if (glyphSize == 5) {
            quad.v[NUMBER_QUAD_TEXTURE_X] = digit * 15;
        }
        quad.v[NUMBER_QUAD_X] = x - digitIndex * width;
        quad.v[NUMBER_QUAD_Y] = y;
        func_021098ac(&quad);
        digitIndex++;
        divisor = (s16)divisor * 10;
        if (number < divisor) {
            divisor = -1;
        }
    } while (divisor > 0);
}

