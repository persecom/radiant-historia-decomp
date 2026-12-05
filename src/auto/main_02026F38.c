/* 4 functions from 0x02026F38 to 0x020279B8 (main), found by ds-decomp. */
#include "common.h"
extern u8 data_0216007c[];
extern char data_021460f4[],data_02146110[],data_02146114[],data_02146118[],data_0214611c[],data_02146120[];
extern char data_02146124[],data_02146128[],data_02146130[],data_02146138[],data_0214613c[];
extern char data_02146140[],data_02146144[],data_02146148[],data_0214614c[],data_02146150[];
extern char data_02146154[],data_02146158[];
extern u32 gLcgState[3];
extern s32 _s32_div_f(s32, s32);
extern s32 func_02026e9c(s32, char *, char *);
extern s32 func_02092994(u8 *, s32);
extern s32 func_0202af90(u16, s16, s16, u8 *);
extern s32 func_02029790(u16, s16, s16, u8 *);
extern s32 func_0202a5a4(u16, s16, s16, u8 *);
extern s32 func_0202aa68(u16, s16, s16, u8 *);
extern s32 func_0202aec4(u16, s16, s16, u8 *);
void *func_021092d8(void *);
char *func_020929f4(void *,int);
int func_02092a28(void *,void *);
void func_021093f0(void *);
s32 func_020274c0(u8 *, u8 *);
int func_020279b8(void *,void *,void *);
int func_02029704(void *,void *);
int func_02028420(void *,void *);
int func_020295f0(void *,void *);
int func_02029130(void *,void *);
int func_02109444(void *);
void func_021093b0(void *);
u8 *func_02064cb8(void *,int);
void func_02065298(void *,u16,int,int,int);

extern u8 *data_02160a6c;
extern char data_021460f0[];
extern void func_02005e80(char *, const char *, ...);

extern u8 *data_02160a6c;
extern char data_021460f0[];
extern void func_02005e80(char *, const char *, ...);
/* Extract decimal digits from a battle AI token, ignoring all other characters. */
s16 func_02026f38(char *token) {
    u8 index;
    s16 value;
    u8 tokenCopy[BATTLE_BRAIN_TOKEN_BUFFER_SIZE];
    for (index = 0; index < BATTLE_BRAIN_TOKEN_BUFFER_SIZE; index++) tokenCopy[index] = 0;
    value = 0;
    func_02005e80((char *)tokenCopy, data_021460f0, token);
    for (index = value; index < BATTLE_BRAIN_TOKEN_BUFFER_SIZE; index++) {
        s8 character = tokenCopy[index];
        if (character >= '0' && character <= '9') {
            value = (s16)(value * 10 + (character - '0'));
        }
    }
    return value;
}

/* Advance each actor's battle AI counter, wrapping after thirty. */
void func_02026fbc(void) {
    void *actor = *(void **)(data_02160a6c + BATTLE_SCENE_ACTORS_B8);
    if (actor == NULL) return;
    do {
        void *brain = *(void **)((u8 *)actor + BATTLE_ACTOR_SCRIPT);
        u16 *counter = (u16 *)((u8 *)brain + BATTLE_BRAIN_CYCLIC_COUNTER);
        *counter = *counter + 1;
        if (*counter > BATTLE_BRAIN_COUNTER_MAX) *counter = 0;
        actor = *(void **)((u8 *)actor + BATTLE_ACTOR_NEXT_B8);
    } while (actor != NULL);
}

/* Run actor's BtlBrain CSV script (fom/mif/skl/fol) to create or update an AI action. */
void func_02027004(u8 *actor, u8 *action) {
    void *skill = 0;
    char *word;
    int grid_cell;
    u8 *ctx = *(u8 **)(actor + 0x12c);
    int skill_id;
    int do_update, do_create;
    int zero;
    u8 *brain_state;
    char path[32];

    if (action)
        *(u8 **)(ctx + 0x1c) = action;
    brain_state = data_0216007c;
    do_update = 0;
    ctx[0x22] = 0;
    *(s16 *)brain_state = 1;
    do_create = 0;
    if (*(u16 *)ctx) {
        func_02005e80(path, data_021460f4, *(u16 *)ctx);
        *(void **)(ctx + 4) = func_021092d8(path);
        do {
            word = func_020929f4(*(void **)(ctx + 4), 0);
            if (!word)
                break;
            if (func_02092a28(word, data_02146110) && (**(u16 **)(data_0216007c + 4) & 2)) { /* "fom" */
                func_021093f0(*(void **)(ctx + 4));
                func_020274c0(actor, *(void **)(ctx + 4));
                break;
            } else if (func_02092a28(word, data_02146114) && !(*(u32 *)(ctx + 0x10) & 1) && (**(u16 **)(data_0216007c + 4) & 1)) { /* "mif" */
                func_021093f0(*(void **)(ctx + 4));
                if (!func_020274c0(actor, *(void **)(ctx + 4)))
                    goto next;
                if (!func_020274c0(actor, *(void **)(ctx + 4)))
                    goto next;
                if (!func_020274c0(actor, *(void **)(ctx + 4)))
                    goto next;
                if (!func_020279b8(actor, *(void **)(ctx + 4), action))
                    goto next;
                do_create = 1;
                break;
            } else if (func_02092a28(word, data_02146118) && (**(u16 **)(data_0216007c + 4) & 1)) { /* "skl" */
                func_021093f0(*(void **)(ctx + 4));
                if (!func_020274c0(actor, *(void **)(ctx + 4)))
                    goto next;
                if (!func_020274c0(actor, *(void **)(ctx + 4)))
                    goto next;
                if (!func_020274c0(actor, *(void **)(ctx + 4)))
                    goto next;
                if (!func_02029704(actor, *(void **)(ctx + 4)))
                    goto next;
                skill = (void *)func_02028420(actor, *(void **)(ctx + 4));
                if (skill) {
                    skill_id = func_020295f0(actor, *(void **)(ctx + 4));
                    if (skill_id >= 0) {
                        if (skill_id == 14)
                            (*(u8 **)(data_0216007c + 4))[0x40] = 1;
                    }
                set_update:
                    do_update = 1;
                    break;
                } else {
                    grid_cell = func_02029130(actor, *(void **)(ctx + 4));
                    if (grid_cell == -1)
                        goto next;
                    action[0x43] = grid_cell;
                    skill_id = func_020295f0(actor, *(void **)(ctx + 4));
                    goto set_update;
                }
            } else if (func_02092a28(word, data_0214611c) && (**(u16 **)(data_0216007c + 4) & 4)) { /* "fol" */
                *(void **)(ctx + 0x18) = *(void **)(action + 8);
                func_021093f0(*(void **)(ctx + 4));
                if (!func_020274c0(actor, *(void **)(ctx + 4)))
                    goto next;
                if (!func_020274c0(actor, *(void **)(ctx + 4)))
                    goto next;
                if (!func_020274c0(actor, *(void **)(ctx + 4)))
                    goto next;
                if (!func_02029704(actor, *(void **)(ctx + 4)))
                    goto next;
                if (**(u8 **)(ctx + 0x18) != 1) {
                    if ((*(u8 **)(ctx + 0x18))[7] != 8) {
                        skill = func_02028420(actor, *(void **)(ctx + 4));
                        skill_id = func_020295f0(actor, *(void **)(ctx + 4));
                        if ((*(u8 **)(ctx + 0x18))[1] == skill_id)
                            break;
                        if (!skill)
                            goto next;
                    } else {
                        grid_cell = func_02029130(actor, *(void **)(ctx + 4));
                        skill_id = func_020295f0(actor, *(void **)(ctx + 4));
                        if ((*(u8 **)(ctx + 0x18))[1] == skill_id)
                            break;
                        if (grid_cell == -1)
                            goto next;
                    }
                    goto set_update;
                } else {
                    if (func_020279b8(actor, *(void **)(ctx + 4), action))
                        break;
                }
            } else
                func_02092a28(word, data_02146120); /* "not" */
        next:
            ++*(s16 *)data_0216007c;
        } while (func_02109444(*(void **)(ctx + 4)));
    }
    zero = 0;
    if (*(void **)(ctx + 4)) {
        func_021093b0(*(void **)(ctx + 4));
        *(void **)(ctx + 4) = (void *)zero;
    }
    if (do_create) {
        *(void **)(action + 4) = skill;
        if (!func_02064cb8(*(void **)(actor + 0x11c), 1))
            func_02065298(*(void **)(actor + 0x11c), *(u16 *)(*(u8 **)(actor + 0x118) + 0x4c), 1, 1, zero);
        *(u8 **)(action + 8) = func_02064cb8(*(void **)(actor + 0x11c), 1);
        *(u32 *)(ctx + 0x10) |= 1;
        if ((*(u8 **)(action + 8))[0x14] == 1)
            *(u16 *)(action + 0xe) |= 2;
        else
            *(u16 *)(action + 0xe) &= 0xfffd;
    }
    if (do_update) {
        *(void **)(action + 4) = skill;
        *(u8 **)(action + 8) = func_02064cb8(*(void **)(actor + 0x11c), (u16)skill_id);
        if ((*(u8 **)(action + 8))[0x14] == 1)
            *(u16 *)(action + 0xe) |= 2;
        else
            *(u16 *)(action + 0xe) &= 0xfffd;
    }
    if (do_create || do_update)
        *(u16 *)(action + 0xe) |= 0x100;
}

/* Evaluate one battle-script condition word (not/felT/felF/hp/tr/ar/cr/st/rad/ff/fc/ac) against actor. */
s32 func_020274c0(u8 *actor, u8 *parser) {
    s32 zero = 0;
    u8 *ctx = *(u8 **)(actor + 0x12c);
    char *word = func_020929f4(parser, zero);
    s16 arg_a, arg_b;
    s16 kind;

    if (func_02026e9c(3, word, data_02146124)) { /* "not" */
        func_021093f0(parser);
        func_021093f0(parser);
        func_021093f0(parser);
        return 1;
    } else if (func_02026e9c(4, word, data_02146128)) { /* "felT": flag bit set */
        func_021093f0(parser);
        arg_a = (s16)func_02092994(parser, zero);
        func_02092994(parser, zero);
        if (ctx[0x22] & (1 << (arg_a - 1))) return 1;
        goto fail;
    } else if (func_02026e9c(4, word, data_02146130)) { /* "felF": flag bit clear */
        func_021093f0(parser);
        arg_a = (s16)func_02092994(parser, zero);
        func_02092994(parser, zero);
        if (!(ctx[0x22] & (1 << (arg_a - 1)))) return 1;
        goto fail;
    } else if (func_02026e9c(2, word, data_02146138)) { /* "hp": HP% in [lo,hi] */
        s32 hp_pct;
        func_021093f0(parser);
        arg_a = (s16)func_02092994(parser, zero);
        arg_b = (s16)func_02092994(parser, zero);
        {
            u8 *stats = *(u8 **)(actor + 0x118);
            hp_pct = (*(s32 *)(stats + 4) * 100) / *(s32 *)(stats + 8);
        }
        if (hp_pct < arg_a || hp_pct > arg_b) goto fail;
        return 1;
    } else if (func_02026e9c(2, word, data_0214613c)) { /* "tr": turn / timeline */
        kind = func_02026f38(word);
        func_021093f0(parser);
        arg_a = (s16)func_02092994(parser, zero);
        arg_b = (s16)func_02092994(parser, zero);
        return func_0202af90((u16)kind, arg_a, arg_b, actor);
    } else if (func_02026e9c(2, word, data_02146140)) { /* "ar": battle-grid area */
        kind = func_02026f38(word);
        func_021093f0(parser);
        arg_a = (s16)func_02092994(parser, zero);
        arg_b = (s16)func_02092994(parser, zero);
        return func_02029790((u16)kind, arg_a, arg_b, actor);
    } else if (func_02026e9c(2, word, data_02146144)) { /* "cr": creature/status */
        kind = func_02026f38(word);
        func_021093f0(parser);
        arg_a = (s16)func_02092994(parser, zero);
        arg_b = (s16)func_02092994(parser, zero);
        return func_0202a5a4((u16)kind, arg_a, arg_b, actor);
    } else if (func_02026e9c(2, word, data_02146148)) { /* "st": always false */
        goto fail;
    } else if (func_02026e9c(3, word, data_0214614c)) { /* "rad": random % chance */
        u32 x;
        u16 roll;
        func_021093f0(parser);
        arg_a = (s16)func_02092994(parser, zero);
        func_02092994(parser, zero);
        x = gLcgState[1] * gLcgState[0] + gLcgState[2];
        gLcgState[0] = x;
        roll = (u16)(((x >> 16) * 100) >> 16) + 1;
        if (roll > arg_a) goto fail;
        return 1;
    } else if (func_02026e9c(2, word, data_02146150)) { /* "ff": formation file */
        kind = func_02026f38(word);
        func_021093f0(parser);
        arg_a = (s16)func_02092994(parser, zero);
        arg_b = (s16)func_02092994(parser, zero);
        return func_0202aa68((u16)kind, arg_a, arg_b, actor);
    } else if (func_02026e9c(2, word, data_02146154)) { /* "fc": formation flag bit2 */
        kind = func_02026f38(word);
        func_021093f0(parser);
        func_02092994(parser, zero);
        func_02092994(parser, zero);
        switch (kind) {
        case 1:
            if (*(u32 *)(ctx + 0x10) & 2) return 1;
            goto fail;
        case 2:
            if (!(*(u32 *)(ctx + 0x10) & 2)) return 1;
            goto fail;
        }
        goto fail;
    } else if (func_02026e9c(2, word, data_02146158)) { /* "ac": action context */
        kind = func_02026f38(word);
        func_021093f0(parser);
        arg_a = (s16)func_02092994(parser, zero);
        arg_b = (s16)func_02092994(parser, zero);
        return func_0202aec4((u16)kind, arg_a, arg_b, actor);
    }
fail:
    return 0;
}

