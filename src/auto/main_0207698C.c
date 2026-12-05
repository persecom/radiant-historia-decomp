/* 15 functions from 0x0207698C to 0x02077688 (main), found by ds-decomp. */
#include "common.h"
#include "quad_renderer.h"
#include "gx_registers.h"
extern u16 data_021626a8;
s32 func_02076914(s32);
void func_0210d27c(s32);
void func_020775e8(void);
void func_020cea64(s32);
void func_020a994c(void *);
void func_020a98ac(void *);
void func_020a98f4(void *);
void func_02077440(u8 *, s32, s32, s32, u32, u16);
extern u8 data_02148460[12];
extern u32 func_020a94b8(void *);
extern void *func_020a8604(s32, s32);
extern void func_020a8810(void *, s32);
extern void func_020a9830(void *, void *, s32, s32, s32, s32);
extern u8 data_02148444[28];
extern void *data_02155c3c;
extern void *func_021092d8(void *);
extern void *func_0210c594(s32, void *);
extern char *func_0210cd20(void *, s32);

typedef SolidQuadWords Unk14;

extern const Unk14 data_02140c40;

extern void *func_020764e4(void);
extern void func_02076868(void);
extern void func_0207763c(void);
extern void func_0207698c(void);
extern void func_021098ac(void *);
extern s32 func_02076df4(s8, s32, s32, s32);

typedef struct FontGlyph {
    s32 ch;
    s32 u;
    s32 v;
    s32 w;
} FontGlyph;

extern s32 data_0214828c[];
extern s32 data_021482b4[];
extern s32 data_0214831c[];
extern FontGlyph data_02148384[];
extern void func_02076380(void *);
extern void func_021099f8(void *);
extern void func_020a9610(void *, u32, u16, void *, u32, u32);
/* Update a two-choice prompt, switching confirmation pages or accepting the selected action. */
void func_0207698c(void) {
s32 zero=0,one=1;
u8 *prompt=func_020764e4(); s32 choiceChanged=0;
if(data_021626a8&64) {
if(*(s32 *)(prompt+CONFIRM_PROMPT_CHOICE)) --*(s32 *)(prompt+CONFIRM_PROMPT_CHOICE); else *(s32 *)(prompt+CONFIRM_PROMPT_CHOICE)=one;
choiceChanged=1;
func_0210d27c(2);
} else if(data_021626a8&128) {
*(s32 *)(prompt+CONFIRM_PROMPT_CHOICE)=(*(s32 *)(prompt+CONFIRM_PROMPT_CHOICE)+1)%2;
choiceChanged=one;func_0210d27c(2);
}
if(!choiceChanged) {
if(func_02076914(zero) && *(s32 *)(prompt+CONFIRM_PROMPT_CHOICE)==1) {*(s32 *)(prompt+CONFIRM_PROMPT_CHOICE)=zero;choiceChanged=1;func_0210d27c(2);}
else if(func_02076914(one) && *(s32 *)(prompt+CONFIRM_PROMPT_CHOICE)==0) {*(s32 *)(prompt+CONFIRM_PROMPT_CHOICE)=one;choiceChanged=one;func_0210d27c(2);}
}
if(choiceChanged) {
if(*(s32 *)(prompt+CONFIRM_PROMPT_CHOICE)==0) {func_020a8810(*(void **)(prompt+CONFIRM_PROMPT_FIRST_OBJECT),19);func_020a8810(*(void **)(prompt+CONFIRM_PROMPT_SECOND_OBJECT),20);}
else {func_020a8810(*(void **)(prompt+CONFIRM_PROMPT_FIRST_OBJECT),20);func_020a8810(*(void **)(prompt+CONFIRM_PROMPT_SECOND_OBJECT),19);}
return;
}
switch(*(s32 *)(prompt+CONFIRM_PROMPT_PAGE)) {
case 0:
if(data_021626a8&1) {
if(*(s32 *)(prompt+CONFIRM_PROMPT_CHOICE)==0) {
func_020775e8();prompt[84]=3;*(s32 *)(prompt+80)=29;func_020cea64(0);func_0210d27c(11);
} else {
*(s32 *)(prompt+CONFIRM_PROMPT_PAGE)=one;
func_020a994c(prompt+CONFIRM_PROMPT_ANIMATION);func_02077440(prompt+CONFIRM_PROMPT_TEXT,16,44,102,*(u32 *)(prompt+CONFIRM_PROMPT_MESSAGES),13);
func_020a98ac(prompt+CONFIRM_PROMPT_ANIMATION);func_020a98f4(prompt+CONFIRM_PROMPT_ANIMATION);func_0210d27c(11);
}
} else if(func_02076914(zero) && *(s32 *)(prompt+CONFIRM_PROMPT_CHOICE)==0) {
func_020775e8();prompt[84]=3;*(s32 *)(prompt+80)=29;func_020cea64(zero);func_0210d27c(11);
} else if(func_02076914(one) && *(s32 *)(prompt+CONFIRM_PROMPT_CHOICE)==1) {
*(s32 *)(prompt+CONFIRM_PROMPT_PAGE)=one;
func_020a994c(prompt+CONFIRM_PROMPT_ANIMATION);func_02077440(prompt+CONFIRM_PROMPT_TEXT,16,44,102,*(u32 *)(prompt+CONFIRM_PROMPT_MESSAGES),13);
func_020a98ac(prompt+CONFIRM_PROMPT_ANIMATION);func_020a98f4(prompt+CONFIRM_PROMPT_ANIMATION);func_0210d27c(11);
}
break;
case 1:
if(data_021626a8&1) {
if(*(s32 *)(prompt+CONFIRM_PROMPT_CHOICE)==0) {
func_020775e8();prompt[84]=3;*(s32 *)(prompt+80)=36;func_0210d27c(11);
} else {
*(s32 *)(prompt+CONFIRM_PROMPT_PAGE)=zero;
func_020a994c(prompt+CONFIRM_PROMPT_ANIMATION);func_02077440(prompt+CONFIRM_PROMPT_TEXT,16,44,102,*(u32 *)(prompt+CONFIRM_PROMPT_MESSAGES),12);
func_020a98ac(prompt+CONFIRM_PROMPT_ANIMATION);func_020a98f4(prompt+CONFIRM_PROMPT_ANIMATION);func_0210d27c(11);
}
} else if(func_02076914(0) && *(s32 *)(prompt+CONFIRM_PROMPT_CHOICE)==0) {
func_020775e8();prompt[84]=3;*(s32 *)(prompt+80)=36;func_0210d27c(11);
} else if(func_02076914(1) && *(s32 *)(prompt+CONFIRM_PROMPT_CHOICE)==1) {
*(s32 *)(prompt+CONFIRM_PROMPT_PAGE)=zero;
func_020a994c(prompt+CONFIRM_PROMPT_ANIMATION);func_02077440(prompt+CONFIRM_PROMPT_TEXT,16,44,102,*(u32 *)(prompt+CONFIRM_PROMPT_MESSAGES),12);
func_020a98ac(prompt+CONFIRM_PROMPT_ANIMATION);func_020a98f4(prompt+CONFIRM_PROMPT_ANIMATION);func_0210d27c(11);
}
break;
}
}

void func_02076d6c(void) {
    u8 *credits = func_020764e4();
    /* Advance credits playback, wait after skipping, then update the ending prompt. */
    switch (*(u8 *)(credits + CREDITS_PHASE)) {
    case CREDITS_PHASE_PLAYING:
        func_02076868();
        break;
    case CREDITS_PHASE_SKIP_REQUESTED:
        *(s32 *)(credits + CREDITS_SKIP_WAIT_FRAME) += 1;
        if (*(s32 *)(credits + CREDITS_SKIP_WAIT_FRAME) >= CREDITS_SKIP_WAIT_FRAMES) {
            func_0207763c();
            *(u8 *)(credits + CREDITS_PHASE) = CREDITS_PHASE_ENDING;
        }
        break;
    case CREDITS_PHASE_ENDING:
        func_0207698c();
        break;
    case CREDITS_PHASE_FINISHED:
        break;
    }
}

void func_02076dcc(void) {
    /* Reset BG3 scroll and enable all main display backgrounds and sprites. */
    *(volatile u32 *)GX_REG_BG3_SCROLL = 0;
    *(volatile u32 *)GX_REG_DISPCNT = (*(volatile u32 *)GX_REG_DISPCNT & ~GX_DISPLAY_PLANES_MASK) | GX_DISPLAY_PLANES_MASK;
}

/* Draw one atlas glyph and return its horizontal advance. */
s32 func_02076df4(s8 character, s32 x, s32 y, s32 useAccentColor) {
    u16 quad[10];
    s32 atlasX;
    s32 atlasY;
    s32 advance;

    if (character >= 'A' && character <= 'Z') {
        s32 glyphIndex = character - 'A';
        atlasX = (glyphIndex % PROMPT_FONT_COLUMNS) * PROMPT_FONT_CELL_SIZE;
        atlasY = (glyphIndex / PROMPT_FONT_COLUMNS) * PROMPT_FONT_CELL_SIZE;
        advance = data_021482b4[glyphIndex];
    } else if (character >= 'a' && character <= 'z') {
        s32 glyphIndex = character - 'a';
        atlasX = (glyphIndex % PROMPT_FONT_COLUMNS) * PROMPT_FONT_CELL_SIZE;
        atlasY = (glyphIndex / PROMPT_FONT_COLUMNS) * PROMPT_FONT_CELL_SIZE + PROMPT_FONT_LOWERCASE_Y;
        advance = data_0214831c[glyphIndex];
    } else if (character >= '0' && character <= '9') {
        s32 glyphIndex = character - '0';
        atlasX = (glyphIndex % PROMPT_FONT_COLUMNS) * PROMPT_FONT_CELL_SIZE;
        atlasY = (glyphIndex / PROMPT_FONT_COLUMNS) * PROMPT_FONT_CELL_SIZE + PROMPT_FONT_DIGITS_Y;
        advance = data_0214828c[glyphIndex];
    } else if (character == ' ') {
        return 5;
    } else {
        s32 symbolIndex = 0;
        while (1) {
            if (data_02148384[symbolIndex].ch == -1) {
                return 8;
            }
            if (character == data_02148384[symbolIndex].ch) {
                atlasX = data_02148384[symbolIndex].u;
                atlasY = data_02148384[symbolIndex].v;
                advance = data_02148384[symbolIndex].w;
                break;
            }
            symbolIndex++;
        }
    }

    if (useAccentColor == 0) {
        *(volatile u32 *)PROMPT_FONT_COLOR_REGISTER = PROMPT_FONT_WHITE;
    } else {
        *(volatile u32 *)PROMPT_FONT_COLOR_REGISTER = PROMPT_FONT_ACCENT;
    }
    quad[0] = 1;
    quad[1] = atlasX;
    quad[2] = atlasY;
    quad[3] = PROMPT_FONT_CELL_SIZE;
    quad[4] = PROMPT_FONT_CELL_SIZE;
    quad[5] = x;
    quad[6] = y;
    quad[7] = 0x66;
    quad[8] = PROMPT_FONT_CELL_SIZE;
    quad[9] = PROMPT_FONT_CELL_SIZE;
    func_021098ac(quad);
    return advance;
}

/* Draw the two atlas pieces of a special prompt text row at the supplied position. */
void func_02076fdc(s32 x, s32 y) {
    u16 quad[10];
    *(volatile u32 *)QUAD_GX_COLOR = PROMPT_SPECIAL_COLOR;
    quad[QUAD_DESC_FLAGS] = QUAD_DESC_EXPLICIT_DISPLAY_SIZE;
    quad[QUAD_DESC_TEXTURE_X] = 0;
    quad[QUAD_DESC_TEXTURE_Y] = PROMPT_SPECIAL_FIRST_Y;
    quad[QUAD_DESC_TEXTURE_WIDTH] = PROMPT_SPECIAL_FIRST_WIDTH;
    quad[QUAD_DESC_TEXTURE_HEIGHT] = PROMPT_SPECIAL_HEIGHT;
    quad[QUAD_DESC_POSITION_X] = x;
    quad[QUAD_DESC_POSITION_Y] = y;
    quad[QUAD_DESC_POSITION_Z] = PROMPT_SPECIAL_Z;
    quad[QUAD_DESC_DISPLAY_WIDTH] = PROMPT_SPECIAL_FIRST_WIDTH;
    quad[QUAD_DESC_DISPLAY_HEIGHT] = PROMPT_SPECIAL_HEIGHT;
    func_021098ac(quad);
    quad[QUAD_DESC_TEXTURE_X] = 0;
    quad[QUAD_DESC_TEXTURE_Y] = PROMPT_SPECIAL_SECOND_Y;
    quad[QUAD_DESC_TEXTURE_WIDTH] = PROMPT_SPECIAL_SECOND_WIDTH;
    quad[QUAD_DESC_TEXTURE_HEIGHT] = PROMPT_SPECIAL_HEIGHT;
    quad[QUAD_DESC_POSITION_X] = x + PROMPT_SPECIAL_FIRST_WIDTH;
    quad[QUAD_DESC_POSITION_Y] = y;
    quad[QUAD_DESC_POSITION_Z] = PROMPT_SPECIAL_Z;
    quad[QUAD_DESC_DISPLAY_WIDTH] = PROMPT_SPECIAL_SECOND_WIDTH;
    quad[QUAD_DESC_DISPLAY_HEIGHT] = PROMPT_SPECIAL_HEIGHT;
    func_021098ac(quad);
}

/* Draw a visible scrolled prompt line and return its unscrolled vertical position. */
s32 func_0207708c(void *line, s32 scrollY, s32 originY) {
    s32 x;
    s32 y = originY + *(s32 *)line - scrollY;
    s32 characterIndex;
    if (y <= PROMPT_LINE_CLIP_TOP || y >= PROMPT_LINE_CLIP_BOTTOM) {
        return *(s32 *)line;
    }
    x = PROMPT_LINE_LEFT;
    if (*(s32 *)((u8 *)line + PROMPT_LINE_STYLE) == PROMPT_LINE_SPECIAL_STYLE) {
        func_02076fdc(x, y);
        return *(s32 *)line;
    }
    for (characterIndex = 0; characterIndex < PROMPT_LINE_TEXT_CAPACITY; characterIndex++) {
        s8 character = ((s8 *)line + PROMPT_LINE_TEXT)[characterIndex];
        if (character == 0) {
            break;
        }
        x += func_02076df4(character, x, y, *(s32 *)((u8 *)line + PROMPT_LINE_STYLE));
    }
    return *(s32 *)line;
}

void func_02077110(s32 scrollY) {
    /* Bind the prompt texture and draw each line at its accumulated vertical position. */
    s32 originY;
    s32 lineIndex;
    u8 *prompt = func_020764e4();
    func_02076380(*(void **)(prompt + PROMPT_CONTEXT_TEXTURE));
    originY = 0;
    *(volatile u32 *)QUAD_GX_POLYGON_ATTR = PROMPT_POLYGON_ATTRIBUTES;
    for (lineIndex = 0; lineIndex < *(s32 *)(prompt + PROMPT_CONTEXT_LINE_COUNT); lineIndex++) {
        originY += func_0207708c(*(u8 **)(prompt + PROMPT_CONTEXT_LINES) + lineIndex * PROMPT_LINE_BYTES, scrollY, originY);
    }
}

/* Draw both strips of a credits image page with its fade-in and fade-out alpha. */
void func_02077180(s32 useLowerImages, s32 pageFrame) {
    u8 *creditsState = func_020764e4();
    u16 quad[10];
    s32 alpha;
    u32 polygonAttributes;

    if (pageFrame < CREDITS_IMAGE_FADE_IN_END) {
        alpha = pageFrame / 2;
    } else if (pageFrame >= CREDITS_IMAGE_END) {
        return;
    } else if (pageFrame > CREDITS_IMAGE_FADE_OUT_START) {
        alpha = CREDITS_IMAGE_END - pageFrame;
    } else {
        alpha = CREDITS_IMAGE_MAX_ALPHA;
    }
    if (alpha == 0) {
        return;
    }
    if (useLowerImages != 0) {
        func_02076380(*(void **)(creditsState + CREDITS_TEXTURE_LOWER_0));
    } else {
        func_02076380(*(void **)(creditsState + CREDITS_TEXTURE_UPPER_0));
    }
    polygonAttributes = CREDITS_IMAGE_POLYGON_BASE | (alpha << 16);
    *(volatile u32 *)QUAD_GX_POLYGON_ATTR = polygonAttributes;
    quad[QUAD_DESC_FLAGS] = 1;
    quad[QUAD_DESC_TEXTURE_X] = 0;
    quad[QUAD_DESC_TEXTURE_Y] = 0;
    quad[QUAD_DESC_TEXTURE_WIDTH] = 0x100;
    quad[QUAD_DESC_TEXTURE_HEIGHT] = 0x80;
    quad[QUAD_DESC_POSITION_X] = 0;
    quad[QUAD_DESC_POSITION_Y] = 0;
    quad[QUAD_DESC_POSITION_Z] = 0x65;
    quad[QUAD_DESC_DISPLAY_WIDTH] = 0x100;
    quad[QUAD_DESC_DISPLAY_HEIGHT] = 0x80;
    func_021098ac(quad);

    if (useLowerImages != 0) {
        func_02076380(*(void **)(creditsState + CREDITS_TEXTURE_LOWER_1));
    } else {
        func_02076380(*(void **)(creditsState + CREDITS_TEXTURE_UPPER_1));
    }
    *(volatile u32 *)QUAD_GX_POLYGON_ATTR = polygonAttributes;
    quad[QUAD_DESC_FLAGS] = 1;
    quad[QUAD_DESC_TEXTURE_X] = 0;
    quad[QUAD_DESC_TEXTURE_Y] = 0;
    quad[QUAD_DESC_TEXTURE_WIDTH] = 0x100;
    quad[QUAD_DESC_TEXTURE_HEIGHT] = 0x40;
    quad[QUAD_DESC_POSITION_X] = 0;
    quad[QUAD_DESC_POSITION_Y] = 0x80;
    quad[QUAD_DESC_POSITION_Z] = 0x65;
    quad[QUAD_DESC_DISPLAY_WIDTH] = 0x100;
    quad[QUAD_DESC_DISPLAY_HEIGHT] = 0x40;
    func_021098ac(quad);
}

/* Draw the full-screen black background behind the credits. */
void func_020772b8(void) {
    Unk14 backgroundQuad = data_02140c40;
    *(volatile u32 *)QUAD_GX_POLYGON_ATTR = CREDITS_BACKGROUND_POLYGON_ATTR;
    func_021099f8(&backgroundQuad);
}

/* Load credit rows from CSV, counting them first and converting large numeric values to 78 percent. */
void func_02077314(void) {
 s32 zero=0;
 u8 *credits=func_020764e4();
 void *csv=func_021092d8(data_02148444);
 s32 entryCount=zero;
 s32 entryIndex;
 func_02109444(csv);
 do {
 if(func_0210cdfc(csv,zero)==-1) break;
 if(!func_02109444(csv)) break;
 entryCount++;
 } while(1);
 func_0210950c(csv);
 func_02109444(csv);
 *(s32 *)(credits+CREDITS_ENTRY_COUNT)=entryCount;
 *(void **)(credits+CREDITS_ENTRY_TABLE)=func_0210c594(entryCount*CREDITS_ENTRY_BYTES,data_02155c3c);
 for(entryIndex=0;entryIndex<entryCount;entryIndex++) {
 u8 *entry=*(u8 **)(credits+CREDITS_ENTRY_TABLE)+entryIndex*CREDITS_ENTRY_BYTES;
 s32 value=func_0210cdfc(csv,zero);
 if(value==-1) break;
 if(value>10) value=value*78/100;
 *(s32 *)entry=value;
 func_02015a10(entry+CREDITS_ENTRY_TEXT,func_0210cd20(csv,zero));
 *(s32 *)(entry+CREDITS_ENTRY_TRAILING_VALUE)=func_0210cdfc(csv,zero);
 if(!func_02109444(csv)) break;
 }
 func_021093b0(csv);
}

void func_02077440(u8 *textSlot, s32 x, s32 y, s32 depth, u32 messageArchive, u16 messageId) {
    /* Position a prompt text drawable and initialize its message printer. */
    if (messageId == 0) {
        return;
    }
    *(s32 *)(*(u8 **)textSlot + MENU_ROW_TEXT_Z) = (depth + OVERLAY_QUAD_DEPTH_BIAS) << 12;
    *(s32 *)(*(u8 **)textSlot + MENU_ROW_TEXT_X) = x << 12;
    *(s32 *)(*(u8 **)textSlot + MENU_ROW_TEXT_Y) = y << 12;
    func_020a9610(textSlot + PROMPT_TEXT_PRINTER, messageArchive, messageId, *(void **)textSlot, 0, 0);
}

/* Create the backup confirmation prompt's two choice labels and explanatory text. */
void func_020774a4(void) {
 u8 *prompt = func_020764e4();
 *(u32 *)(prompt+CONFIRM_PROMPT_MESSAGES)=func_020a94b8(data_02148460);
 *(void **)(prompt+CONFIRM_PROMPT_FIRST_OBJECT)=func_020a8604(5,2);
 func_020a8810(*(void **)(prompt+CONFIRM_PROMPT_FIRST_OBJECT),19);
 func_020a9830(prompt+0xbc,prompt+0xf0,240,16,0,0);
 func_02077440(prompt+CONFIRM_PROMPT_FIRST_OBJECT,146,134,102,*(u32 *)(prompt+CONFIRM_PROMPT_MESSAGES),101);
 *(void **)(prompt+CONFIRM_PROMPT_SECOND_OBJECT)=func_020a8604(5,2);
 func_020a8810(*(void **)(prompt+CONFIRM_PROMPT_SECOND_OBJECT),20);
 func_020a9830(prompt+0x10c,prompt+0x140,240,16,0,0);
 func_02077440(prompt+CONFIRM_PROMPT_SECOND_OBJECT,146,154,102,*(u32 *)(prompt+CONFIRM_PROMPT_MESSAGES),102);
 *(void **)(prompt+CONFIRM_PROMPT_TEXT)=func_020a8604(5,2);
 func_020a8810(*(void **)(prompt+CONFIRM_PROMPT_TEXT),22);
 func_020a9830(prompt+CONFIRM_PROMPT_ANIMATION,prompt+0x190,240,16,0,0);
 func_02077440(prompt+CONFIRM_PROMPT_TEXT,16,44,102,*(u32 *)(prompt+CONFIRM_PROMPT_MESSAGES),12);
}

extern void func_020a994c(void *);
extern void func_020a98a0(void *);
extern void func_020a9544(void *);
void func_020775e8(void) {
    /* Stop all confirmation prompt printers and release their drawables and message archive. */
    s32 slot;
    s32 offset;
    void *drawable;
    void (*destroy)(void *);
    u8 *prompt = func_020764e4();

    for (slot = 0; slot < CONFIRM_PROMPT_SLOT_COUNT; slot++) {
        offset = slot * CONFIRM_PROMPT_SLOT_STRIDE;
        func_020a994c(prompt + CONFIRM_PROMPT_FIRST_PRINTER + offset);
        func_020a98a0(prompt + CONFIRM_PROMPT_FIRST_PRINTER + offset);
        drawable = *(void **)(prompt + offset + CONFIRM_PROMPT_FIRST_OBJECT);
        destroy = *(void (**)(void *))((u8 *)drawable + CONFIRM_PROMPT_DESTROY_CALLBACK);
        destroy(drawable);
    }
    func_020a9544(*(void **)(prompt + CONFIRM_PROMPT_MESSAGES));
}

extern void func_020a98ac(void *);
extern void func_020a98f4(void *);
extern void func_02076380(void *);
extern void func_021099f8(void *);
extern void func_020a9610(void *, u32, u16, void *, u32, u32);
/* Restart and finish all three confirmation prompt printers, then reset the page. */
void func_0207763c(void) {
    u8 *prompt = func_020764e4();
    func_020a98ac(prompt + CONFIRM_PROMPT_FIRST_PRINTER);
    func_020a98f4(prompt + CONFIRM_PROMPT_FIRST_PRINTER);
    func_020a98ac(prompt + CONFIRM_PROMPT_FIRST_PRINTER + CONFIRM_PROMPT_SLOT_STRIDE);
    func_020a98f4(prompt + CONFIRM_PROMPT_FIRST_PRINTER + CONFIRM_PROMPT_SLOT_STRIDE);
    func_020a98ac(prompt + CONFIRM_PROMPT_ANIMATION);
    func_020a98f4(prompt + CONFIRM_PROMPT_ANIMATION);
    *(u32 *)(prompt + CONFIRM_PROMPT_PAGE) = 0;
}

void func_02077684(void) {
}

