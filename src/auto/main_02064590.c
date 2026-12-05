/* 11 functions from 0x02064590 to 0x02065298 (main), found by ds-decomp. */
#include "common.h"
void *func_02022ee0(void);
void func_02022f0c(void *, u16, s16, s32);

#include "touch_panel.h"
typedef ScreenTouchSample TouchData_02064aac;

extern u8 *data_02160a6c;
extern char data_02146654[];
extern void *func_021092d8(void *);
extern void func_02005e80(void *, const char *, ...);
extern TouchData_02064aac data_02162908;
extern void *data_02155c3c;
extern u16 data_021628f8;
extern void *func_0210c594(s32, void *);
extern void func_021167ac(void *, s32);
extern void linked_list_remove(void *, void *);
extern void func_02022f60(void **);
extern void func_0210c5dc(void *);

u8 *func_020ddc08(int);
void func_020ddf2c(void *);
void func_020dde88(void *);
/* Sync multi-part field actors (type 0x321+ attachments) to their root: priority, flags, pose, and alpha. */
void func_02064590(void) {
    u8 *actor;
    u8 *root = 0;

    if (!data_02160a6c)
        return;
    actor = *(u8 **)(data_02160a6c + 0xc4);
    if (!actor)
        return;
    do {
        if (*(u32 *)(actor + 0x80) & 2) {
            switch (*(u16 *)(actor + 0x8e)) {
            case 0x321:
            case 0x32b:
            case 0x335:
            case 0x33f:
            case 0x349:
            case 0x35d:
                if (actor[0x192] == 0)
                    *(s32 *)(actor + 0x64) = 100;
                break;
            case 0x322:
            case 0x340:
                if (actor[0x192] == 0)
                    *(s32 *)(actor + 0x64) = 0x104;
                break;
            case 0x323:
            case 0x32d:
            case 0x337:
            case 0x341:
            case 0x34b:
            case 0x35f:
                if (actor[0x192] == 0)
                    *(s32 *)(actor + 0x64) = 0x140;
                break;
            case 0x353:
            case 0x354:
            case 0x355:
                if (actor[0x192] == 0)
                    *(s32 *)(actor + 0x64) = 100;
                break;
            }
            switch (*(u16 *)(actor + 0x8e)) {
            case 0x322:
            case 0x323:
                root = func_020ddc08(0x321);
                break;
            case 0x32d:
                root = func_020ddc08(0x32b);
                break;
            case 0x337:
                root = func_020ddc08(0x335);
                break;
            case 0x340:
            case 0x341:
                root = func_020ddc08(0x33f);
                break;
            case 0x34b:
                root = func_020ddc08(0x349);
                break;
            case 0x354:
            case 0x355:
                root = func_020ddc08(0x353);
                break;
            case 0x35f:
                root = func_020ddc08(0x35d);
                break;
            }
            if (root) {
                func_020ddf2c(root);
                func_020dde88(actor);
            }
            if (root) {
                if (*(u32 *)(root + 0x80) & 0x80)
                    *(u32 *)(actor + 0x80) |= 0x80;
                if (!(*(u32 *)(root + 0x80) & 0x80))
                    *(u32 *)(actor + 0x80) &= ~0x80;
                *(u16 *)(actor + 0x88) = *(u16 *)(root + 0x88);
                *(s16 *)(actor + 0x9a) = *(s16 *)(root + 0x9a);
                *(u32 *)(actor + 84) = *(u32 *)(root + 84);
                *(u32 *)(actor + 88) = *(u32 *)(root + 88);
                *(u32 *)(actor + 0) = *(u32 *)(root + 0);
                *(u32 *)(actor + 4) = *(u32 *)(root + 4);
                *(u32 *)(actor + 8) = *(u32 *)(root + 8);
                *(u32 *)(actor + 60) = *(u32 *)(root + 60);
                *(u32 *)(actor + 68) = *(u32 *)(root + 68);
                *(u32 *)(actor + 104) = *(u32 *)(root + 104);
                *(u32 *)(actor + 112) = *(u32 *)(root + 112);
                actor[0x192] = root[0x192];
            }
        }
        actor = *(u8 **)(actor + 0x144);
        root = 0;
    } while (actor);
}

void func_02064a30(void) {
    /* Add each actor's optional resource translation to its display position. */
    u8 *scene = data_02160a6c;
    u8 *actor;
    if (!scene) return;
    actor = *(u8 **)(scene + BATTLE_SCENE_ACTORS_70);
    while (actor) {
        u8 *resource = *(u8 **)(actor + ACTOR_DISPLAY_RESOURCE);
        s32 displayZ;
        if (resource) {
            *(s32 *)(actor + ACTOR_DISPLAY_X) = *(s32 *)actor + *(s32 *)(resource + ACTOR_RESOURCE_OFFSET_X);
            *(s32 *)(actor + ACTOR_DISPLAY_Y) = *(s32 *)(actor + 4) + *(s32 *)(resource + ACTOR_RESOURCE_OFFSET_Y);
            displayZ = *(s32 *)(actor + 8) + *(s32 *)(resource + ACTOR_RESOURCE_OFFSET_Z);
        } else {
            *(s32 *)(actor + ACTOR_DISPLAY_X) = *(s32 *)actor;
            *(s32 *)(actor + ACTOR_DISPLAY_Y) = *(s32 *)(actor + 4);
            displayZ = *(s32 *)(actor + 8);
            goto store_display_z;
        }
store_display_z:
        *(s32 *)(actor + ACTOR_DISPLAY_Z) = displayZ;
        actor = *(u8 **)(actor + BATTLE_ACTOR_NEXT_70);
    }
}

s32 func_02064aac(s32 *rectangle) {
    /* Test whether the current touch lies inside the inclusive screen rectangle. */
    ScreenTouchSample sample = data_02162908;
    if (sample.touch == TP_TOUCH_ON) {
        s32 touchY = sample.y;
        s32 touchX = sample.x;
        s32 inside;
        if (touchX >= rectangle[TOUCH_RECT_LEFT] && touchX <= rectangle[TOUCH_RECT_RIGHT] && touchY >= rectangle[TOUCH_RECT_TOP] && touchY <= rectangle[TOUCH_RECT_BOTTOM]) {
            inside = 1;
        } else {
            inside = 0;
        }
        if (inside) {
            return 1;
        }
    }
    return 0;
}

s32 func_02064b3c(s32 x, s32 y, s32 width, s32 height) {
    /* Test current touch contact against a rectangle given by position and size. */
    s32 rectangle[4] = { 0, 0, 0, 0 };
    rectangle[TOUCH_RECT_LEFT] = x;
    rectangle[TOUCH_RECT_TOP] = y;
    rectangle[TOUCH_RECT_RIGHT] = x + width;
    rectangle[TOUCH_RECT_BOTTOM] = y + height;
    return func_02064aac(rectangle);
}

s32 func_02064b84(s32 x, s32 y, s32 width, s32 height) {
    /* Test for a new touch press inside the inclusive rectangle bounds. */
    s32 rectangle[4] = { 0, 0, 0, 0 };
    rectangle[TOUCH_RECT_LEFT] = x;
    rectangle[TOUCH_RECT_TOP] = y;
    rectangle[TOUCH_RECT_RIGHT] = x + width;
    rectangle[TOUCH_RECT_BOTTOM] = y + height;
    return (func_02064aac(rectangle) != 0 && data_021628f8 != 0) ? 1 : 0;
}

/* Allocate a battle trick container and initialize its intrusive trick list. */
void *func_02064be8(void) {
    u8 *trickList = (u8 *)func_0210c594(BATTLE_TRICK_CONTAINER_BYTES, data_02155c3c);
    func_021167ac(trickList + BATTLE_TRICK_CONTAINER_LIST, BATTLE_TRICK_NODE_LINK_OFFSET);
    return trickList;
}

/* Destroy every battle trick and its effect list, then free the list owner. */
void func_02064c18(u8 **trickList) {
    u8 *listOwner = (u8 *)trickList;
    u8 *trick = *(u8 **)(listOwner + 4);
    while (trick != NULL) {
        if (*(u8 **)(trick + BATTLE_TRICK_EFFECT_LIST) != NULL) {
            func_02022f60((void **)*(u32 *)(trick + BATTLE_TRICK_EFFECT_LIST));
            *(u32 *)(trick + BATTLE_TRICK_EFFECT_LIST) = 0;
        }
        linked_list_remove(listOwner + 4, trick);
        if (trick != NULL) {
            func_0210c5dc(trick);
        }
        trick = *(u8 **)(listOwner + 4);
    }
    if (trickList != NULL) {
        func_0210c5dc(trickList);
    }
}

void func_02064c80(u8 *trick) {
    /* Free a battle trick's effect list and then the trick itself. */
    if (trick == NULL) {
        return;
    }
    if (*(u8 **)(trick + BATTLE_TRICK_EFFECT_LIST) != NULL) {
        func_02022f60((void **)*(u32 *)(trick + BATTLE_TRICK_EFFECT_LIST));
        *(u32 *)(trick + BATTLE_TRICK_EFFECT_LIST) = 0;
    }
    if (trick != NULL) {
        func_0210c5dc(trick);
    }
}

/* Find a battle trick by its byte-sized identifier in the container's list. */
void *func_02064cb8(u8 *trickContainer, s32 trickId) {
    u8 *trick = *(u8 **)(trickContainer + BATTLE_TRICK_CONTAINER_LIST);
    while (trick != NULL) {
        if (trick[1] == trickId) {
            return trick;
        }
        trick = *(u8 **)(trick + ITEM_TRICK_NEXT);
    }
    return NULL;
}

/* Load one indexed UserTrick.csv record, attach its effects, and optionally append it to the battle list. */
void *func_02064ce4(u8 *list, u16 recordKind, s32 trickIndex, u16 ownerId) {
    char path[64];
    void *csv;
    u8 *trick = 0;
    s32 foundKind, foundIndex;
    u16 effectId;
    s16 effectVariant;
    s32 extraEffectCode;
    func_02005e80(path,data_02146654);
    csv=func_021092d8(path);
    foundKind=func_02092ab0(csv,recordKind);
    if(foundKind!=-1) {
        foundIndex=func_02092994(csv,0);
        while(foundIndex!=trickIndex) {
            func_02109444(csv);
            foundKind=func_02092ab0(csv,recordKind);
            if(foundKind==-1) break;
            foundIndex=(u16)func_02092994(csv,0);
        }
    }
    if(foundKind==recordKind && foundIndex==trickIndex) {
        trick=(u8 *)func_0210c594(BATTLE_TRICK_SIZE,data_02155c3c);
        *(u8 *)(trick+0)=func_02092994(csv,0);
        *(u16 *)(trick+2)=func_02092994(csv,0);
        *(u16 *)(trick+4)=func_02092994(csv,0);
        *(u8 *)(trick+6)=func_02092994(csv,0);
        *(u8 *)(trick+7)=func_02092994(csv,0);
        *(u16 *)(trick+22)=func_02092994(csv,0);
        *(u16 *)(trick+24)=func_02092994(csv,0);
        *(u8 *)(trick+26)=func_02092994(csv,0);
        *(u16 *)(trick+28)=func_02092994(csv,0);
        *(u8 *)(trick+20)=func_02092994(csv,0);
        *(u32 *)(trick+8)=func_02092994(csv,0);
        effectId=func_02092994(csv,0);
        effectVariant=func_02092994(csv,0);
        extraEffectCode=(u16)func_02092994(csv,0);
        *(u8 *)(trick+30)=func_02092994(csv,0);
        *(u8 *)(trick+36)=func_02092994(csv,0);
        *(u16 *)(trick+56)=func_02092994(csv,0);
        *(u8 *)(trick+58)=func_02092994(csv,0);
        *(u16 *)(trick+32)=func_02092994(csv,0);
        *(u16 *)(trick+34)=func_02092994(csv,0);
        *(u16 *)(trick+38)=func_02092994(csv,0);
        *(u8 *)(trick+40)=func_02092994(csv,0);
        trick[1]=trickIndex;
        *(u16 *)(trick+60)=ownerId;
        if(list)func_021167f0(list+4,trick);
        {
            void *effects=func_02022ee0();
            *(void **)(trick+BATTLE_TRICK_EFFECT_LIST)=effects;
            func_02022f0c(effects,effectId,effectVariant,0);
        }
        if(extraEffectCode)func_02022f0c(*(void **)(trick+BATTLE_TRICK_EFFECT_LIST),(u8)(extraEffectCode/10)+210,(u8)(extraEffectCode%10),5);
    }
    if(csv)func_021093b0(csv);
    return trick;
}

void *func_02022ee0(void);
void func_02022f0c(void *, u16, s16, s32);
/* Load an indexed trick from an open CSV, attach effects, and optionally append it to a list. */
void *func_02064fd0(u8 *list, u16 recordKind, s32 trickIndex, u16 ownerId, void *csv) {
    u8 *trick = 0;
    s32 foundKind, foundIndex;
    u16 effectId;
    s16 effectVariant;
    s32 extraEffectCode;
    ((u32 *)csv)[2]=((u32 *)csv)[0];
    foundKind=func_02092ab0(csv,recordKind);
    if(foundKind!=-1) {
        foundIndex=func_02092994(csv,0);
        while(foundIndex!=trickIndex) {
            func_02109444(csv);
            foundKind=func_02092ab0(csv,recordKind);
            if(foundKind==-1) break;
            foundIndex=(u16)func_02092994(csv,0);
        }
    }
    if(foundKind==recordKind && foundIndex==trickIndex) {
        trick=(u8 *)func_0210c594(BATTLE_TRICK_SIZE,data_02155c3c);
        *(u8 *)(trick+0)=func_02092994(csv,0);
        *(u16 *)(trick+2)=func_02092994(csv,0);
        *(u16 *)(trick+4)=func_02092994(csv,0);
        *(u8 *)(trick+6)=func_02092994(csv,0);
        *(u8 *)(trick+7)=func_02092994(csv,0);
        *(u16 *)(trick+22)=func_02092994(csv,0);
        *(u16 *)(trick+24)=func_02092994(csv,0);
        *(u8 *)(trick+26)=func_02092994(csv,0);
        *(u16 *)(trick+28)=func_02092994(csv,0);
        *(u8 *)(trick+20)=func_02092994(csv,0);
        *(u32 *)(trick+8)=func_02092994(csv,0);
        effectId=func_02092994(csv,0);effectVariant=func_02092994(csv,0);extraEffectCode=(u16)func_02092994(csv,0);
        *(u8 *)(trick+30)=func_02092994(csv,0);
        *(u8 *)(trick+36)=func_02092994(csv,0);
        *(u16 *)(trick+56)=func_02092994(csv,0);
        *(u8 *)(trick+58)=func_02092994(csv,0);
        *(u16 *)(trick+32)=func_02092994(csv,0);
        *(u16 *)(trick+34)=func_02092994(csv,0);
        *(u16 *)(trick+38)=func_02092994(csv,0);
        *(u8 *)(trick+40)=func_02092994(csv,0);
        trick[BATTLE_TRICK_INDEX]=trickIndex;*(u16 *)(trick+BATTLE_TRICK_OWNER_ID)=ownerId;
        if(list)func_021167f0(list+4,trick);
        {void *effects=func_02022ee0();*(void **)(trick+BATTLE_TRICK_EFFECT_LIST)=effects;func_02022f0c(effects,effectId,effectVariant,0);}
        if(extraEffectCode)func_02022f0c(*(void **)(trick+BATTLE_TRICK_EFFECT_LIST),(u8)(extraEffectCode/10)+210,(u8)(extraEffectCode%10),5);
    }
    return trick;
}

