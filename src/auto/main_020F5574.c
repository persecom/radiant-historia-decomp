/* 17 functions from 0x020F5574 to 0x020F6458 (main), found by ds-decomp. */
#include "common.h"
#include "field_save_snapshot.h"
#include "field_sound.h"
extern const char data_02152020[], data_02152024[], data_02152028[], data_0215202c[];
extern const char data_02152030[],data_02152034[],data_02152038[],data_0215203c[];
extern const char *func_0210cd20(s32,s32);
static inline int check_f53_result(s32 expected, void *cb, s32 (*fn)(void *, int, int)) {
    int result = 0;
    if (expected == fn(cb, 0, 0)) result = 1;
    return result;
}
extern s32 func_ov000_02176da0(void *, s32, s32);
static inline s32 check_02176da0(void *callback) { s32 ok=0; if (-1 == func_ov000_02176da0(callback,0,0)) ok=1; return ok; }
extern s32 func_ov000_02176e18(void *, s32, s32);
static inline s32 check_02176e18(void *callback) { s32 ok=0; if (-1 == func_ov000_02176e18(callback,0,0)) ok=1; return ok; }
extern s32 func_ov000_02176e90(void *, s32, s32);
static inline s32 check_02176e90(void *callback) { s32 ok=0; if (-1 == func_ov000_02176e90(callback,0,0)) ok=1; return ok; }
extern s32 func_ov000_02176ddc(void *, s32, s32);
static inline s32 check_02176ddc(void *callback) { s32 ok=0; if (-1 == func_ov000_02176ddc(callback,0,0)) ok=1; return ok; }
extern s32 func_ov000_02176e54(void *, s32, s32);
static inline s32 check_02176e54(void *callback) { s32 ok=0; if (-1 == func_ov000_02176e54(callback,0,0)) ok=1; return ok; }
extern s32 func_ov000_02176ecc(void *, s32, s32);
static inline s32 check_02176ecc(void *callback) { s32 ok=0; if (-1 == func_ov000_02176ecc(callback,0,0)) ok=1; return ok; }


extern u8 data_02160c9c[64];
extern void *data_02160204;
extern s32 data_02160c7c[8];
extern void func_02021c7c(void);
extern void func_020bd690(void);

extern u32 *data_02160200;
extern u32 data_02155c3c;
extern void *data_02160c74[2];
extern void *func_0210c594(u32, u32);
extern void func_02113c0c(u32 *);
extern void func_0210d6f4(void *);
extern void func_0210d828(void);
extern void func_0210d6a4(s32, s32);
extern void func_0210c5dc(void *);
extern void func_02046760(void *);
extern void func_0210da14(void *);
extern void func_020a9544(void *);
extern void func_0210c970(void *);
extern void func_020a9830(void *, void *, s32, s32, s32, s32);

typedef struct {
    void *f0;
    void *f4;
} Data021626e8;
extern Data021626e8 data_021626e8;
extern const char data_02152000[], data_02152004[], data_02152008[], data_0215200c[];
extern const char *func_0210cce4(const char *);
extern void func_02005e80(char *, const char *, ...);
extern void func_02012590(const char *, const char *, ...);
extern f64 func_02017f64(const char *);
extern s32 func_0201f114(f64);
extern s32 _fgr(s32, s32);
extern s32 func_020201f4(s32, s32);
extern s32 func_020203d4(s32, s32);
extern s32 func_02020604(s32, s32);
extern s32 func_0201ff0c(s32);
void func_020f56a4(void);
extern void func_020f53e4(void);
#pragma opt_propagation off
#pragma opt_strength_reduction off
/* Run the overlay protection checks and select the next startup state from their results. */
s32 func_020f5574(void) {
s32 nextState;
const char *scopeName="";
func_0200c1a8(0,scopeName);
{ s32 expectedResult=0; expectedResult=~expectedResult;
if(check_f53_result(expectedResult,(void *)func_020f53e4,func_ov000_02176da0)) func_020f56a4();
if(check_f53_result(expectedResult,(void *)func_020f53e4,func_ov000_02176e18)) func_020f56a4();
if(check_f53_result(expectedResult,(void *)func_020f53e4,func_ov000_02176e90)) func_020f56a4();
if(check_f53_result(expectedResult,(void *)func_020f53e4,func_ov000_02176ddc)&&check_f53_result(expectedResult,(void *)func_020f53e4,func_ov000_02176e54)&&check_f53_result(expectedResult,(void *)func_020f53e4,func_ov000_02176ecc)) {func_020cea64(1);nextState=29;} else {func_020f56a4();nextState=2;}
}
func_0200c1fc(0,scopeName);return nextState;
}
#pragma opt_strength_reduction on
#pragma opt_propagation on
void func_020f56a4(void) {
    /* Apply new-game field defaults, initialize the save, and restore runtime field state. */
    *(u16 *)((u8 *)data_02160204 + FIELD_RUNTIME_AREA_TYPE) = FIELD_NEW_GAME_AREA;
    *(u16 *)((u8 *)data_02160204 + FIELD_RUNTIME_UNK_DC) = FIELD_NEW_GAME_UNK_DC;
    *(u16 *)((u8 *)data_02160204 + FIELD_RUNTIME_PLAYER_X) = 0;
    *(u16 *)((u8 *)data_02160204 + FIELD_RUNTIME_PLAYER_Z) = 0;
    *(u16 *)((u8 *)data_02160204 + FIELD_RUNTIME_EVENT_GROUP) = FIELD_NEW_GAME_EVENT_GROUP;
    *(u16 *)((u8 *)data_02160204 + FIELD_RUNTIME_UNK_DA) = FIELD_NEW_GAME_UNK_DA;
    func_02021c7c();
    func_020bd690();
}

s32 func_020f5704(s32 arg0) {
    return data_02160c7c[arg0];
}

void func_020f5714(s32 arg0, s32 arg1) {
    data_02160c7c[arg0] = arg1;
}

void *func_020f5724(void) {
    return data_02160c9c;
}

/* Test a bit in the field runtime flag array. */
s32 func_020f5730(s32 flagIndex) {
    return (data_02160200[(u32)flagIndex >> 5] & (1 << (flagIndex % 32))) != 0;
}

/* Allocate field sound state, initialize its handle, and clear its control byte. */
void func_020f5760(void) {
    void **soundStateSlot = data_02160c74;
    *soundStateSlot = func_0210c594(FIELD_SOUND_STATE_BYTES, data_02155c3c);
    func_02113c0c(*soundStateSlot);
    *(u8 *)((u8 *)*soundStateSlot + FIELD_SOUND_UNK_24) = 0;
}

/* Stop the field sound, reset its playback state, and free its handle storage. */
void func_020f5798(void) {
    void *soundHandle = data_02160c74[0];
    if (*(void **)soundHandle != NULL) {
        func_0210d6f4(soundHandle);
        func_0210d828();
    }
    func_0210d6a4(0x7f, 1);
    if (data_02160c74[0] != NULL) {
        func_0210c5dc(data_02160c74[0]);
        data_02160c74[0] = NULL;
    }
}

extern u8 *data_021600ac;
extern void *func_0210c518(u32, u32);
extern void func_02008e68(s32, void *, u32);
extern void *func_0210c924(void *, void *);
extern void func_020f6990(void);
extern void func_020fdc0c(void);
extern void func_0210d9e4(void *);
extern void func_02044c48(s32);
/* Create a script runner, open its interpreter, and register its update task. */
void *func_020f57e8(void *scriptPath) {
    u8 *runner = (u8 *)func_0210c518(SCRIPT_RUNNER_SIZE, data_02155c3c);
    u8 *interpreter;
    func_02008e68(0, runner, SCRIPT_RUNNER_SIZE);
    interpreter = (u8 *)func_0210c924(scriptPath, (void *)func_020f6990);
    *(u8 **)(runner + SCRIPT_RUNNER_INTERPRETER) = interpreter;
    if (interpreter == NULL) {
        if (runner != NULL) {
            func_0210c5dc(runner);
        }
        return NULL;
    }
    *(void **)(interpreter + SCRIPT_INTERPRETER_CONTEXT) = runner;
    *(void **)(runner + 0) = (void *)func_020fdc0c;
    *(u32 *)(runner + 4) = SCRIPT_RUNNER_TASK_ID;
    *(void **)(runner + 8) = runner;
    func_0210d9e4(runner);
    *(s32 *)(runner + SCRIPT_RUNNER_SELECTION) = -1;
    if (data_021600ac != NULL) {
        data_021600ac[0x3ac] &= 0xdf;
    }
    if (((u8 *)data_02160204)[0x7a] == 0) {
        func_02044c48(2);
    }
    return runner;
}

void func_020f58c0(u8 *runner) {
    /* Unregister the script runner and release its resource, interpreter, and storage. */
    if (runner[SCRIPT_RUNNER_REGISTERED] == 1) {
        func_02046760(runner);
    }
    func_0210da14(runner);
    void **resource;
    resource = *(void ***)(runner + SCRIPT_RUNNER_RESOURCE);
    if (resource != NULL && *resource != NULL) {
        func_020a9544(resource);
    }
    func_0210c970(*(void **)(runner + SCRIPT_RUNNER_INTERPRETER));
    if (runner != NULL) {
        func_0210c5dc(runner);
    }
}

/* Bind the script runner's drawable and start its scheduled text printer. */
void func_020f5914(u8 *runner, s32 drawable, s32 unk20, s32 unk24, s32 startX, s32 startY) {
    *(s32 *)(runner + SCRIPT_RUNNER_TEXT_DRAWABLE) = drawable;
    func_020a9830(runner + SCRIPT_RUNNER_CALLBACK, runner + SCRIPT_RUNNER_TEXT_STATE, unk20, unk24, startX, startY);
}

/* Decode the current numeric script operand, resolving variable and coordinate prefixes. */
s32 func_020f5948(void) {
    char operandText[SCRIPT_OPERAND_BUFFER_SIZE];
    s32 value = 0;
    u8 *variables;
    s8 prefix;
    s32 characterIndex;
    void *token;

    variables = *(u8 **)((u8 *)data_021626e8.f0 + 0x10);
    token = (void *)func_0210cce4(0);
    *(u8 *)((u8 *)data_02160204 + SCRIPT_OPERAND_COORDINATE_KIND) = 0;
    func_02005e80(operandText, data_02152000, token);
    prefix = operandText[0];
    if ((prefix >= '0' && prefix <= '9') || prefix == '-') {
        func_02012590(operandText, data_02152004, &value);
        *(u8 *)((u8 *)data_02160204 + SCRIPT_OPERAND_COORDINATE_KIND) = 1;
        return value;
    }
    for (characterIndex = 0; characterIndex < 0x3f; characterIndex++) {
        operandText[characterIndex] = operandText[characterIndex + 1];
    }
    if (prefix != 'x') {
        func_02012590(operandText, data_02152008, &value);
    }
    switch (prefix) {
    case 'f': {
        f32 floatValue = (f32)func_02017f64(operandText);
        return (s32)((floatValue > 0.0f) ? (0.5f + 4096.0f * floatValue) : (4096.0f * floatValue - 0.5f));
    }
    case 'r': {
        value %= 360;
        value <<= 16;
        return value / 360;
    }
    case 'x':
        func_02012590(operandText, data_0215200c, &value);
        return value;
    case 'b':
        return *(u8 *)(variables + value + SCRIPT_OPERAND_BYTES);
    case 'n':
        return *(u32 *)(variables + value * 4 + SCRIPT_OPERAND_NUMBERS);
    case 'l':
        return *(u32 *)(variables + value * 4 + SCRIPT_OPERAND_LONGS);
    case 'a':
        return *(u32 *)(variables + SCRIPT_OPERAND_ACCUMULATOR);
    case 'm':
        *(u8 *)((u8 *)data_02160204 + SCRIPT_OPERAND_COORDINATE_KIND) = 1;
        return (value << 17) + 0x10000;
    case 's':
        *(u8 *)((u8 *)data_02160204 + SCRIPT_OPERAND_COORDINATE_KIND) = 2;
        return (value << 16) + 0x8000;
    }
    return 0;
}

extern const char data_02152010[], data_02152014[], data_02152018[], data_0215201c[];
extern const char *func_0210cd60(const char *);
/* Decode the next numeric script operand, including variable references and coordinate prefixes. */
s32 func_020f5bdc(void) {
    char operandText[SCRIPT_OPERAND_BUFFER_SIZE];
    s32 value = 0;
    u8 *variables;
    s8 prefix;
    s32 characterIndex;
    void *token;

    variables = *(u8 **)((u8 *)data_021626e8.f0 + 0x10);
    token = (void *)func_0210cd60(0);
    *(u8 *)((u8 *)data_02160204 + SCRIPT_OPERAND_COORDINATE_KIND) = 0;
    func_02005e80(operandText, data_02152010, token);
    prefix = operandText[0];
    if ((prefix >= '0' && prefix <= '9') || prefix == '-') {
        func_02012590(operandText, data_02152014, &value);
        *(u8 *)((u8 *)data_02160204 + SCRIPT_OPERAND_COORDINATE_KIND) = 1;
        return value;
    }
    for (characterIndex = 0; characterIndex < 0x3f; characterIndex++) {
        operandText[characterIndex] = operandText[characterIndex + 1];
    }
    if (prefix != 'x') {
        func_02012590(operandText, data_02152018, &value);
    }
    switch (prefix) {
    case 'f': {
        f32 floatValue = (f32)func_02017f64(operandText);
        return (s32)((floatValue > 0.0f) ? (0.5f + 4096.0f * floatValue) : (4096.0f * floatValue - 0.5f));
    }
    case 'r': {
        value %= 360;
        value <<= 16;
        return value / 360;
    }
    case 'x':
        func_02012590(operandText, data_0215201c, &value);
        return value;
    case 'b':
        return *(u8 *)(variables + value + SCRIPT_OPERAND_BYTES);
    case 'n':
        return *(u32 *)(variables + value * 4 + SCRIPT_OPERAND_NUMBERS);
    case 'l':
        return *(u32 *)(variables + value * 4 + SCRIPT_OPERAND_LONGS);
    case 'a':
        return *(u32 *)(variables + SCRIPT_OPERAND_ACCUMULATOR);
    case 'm':
        *(u8 *)((u8 *)data_02160204 + SCRIPT_OPERAND_COORDINATE_KIND) = 1;
        return (value << 17) + 0x10000;
    case 's':
        *(u8 *)((u8 *)data_02160204 + SCRIPT_OPERAND_COORDINATE_KIND) = 2;
        return (value << 16) + 0x8000;
    }
    return 0;
}

s32 func_020f5e70(s32 coordinateMode) {
    /* Decode a numeric script operand, variable reference, or map coordinate. */
    char operandText[SCRIPT_OPERAND_BUFFER_SIZE];
    s32 value = 0;
    u8 *variables;
    s8 prefix;
    s32 characterIndex;
    void *argumentText;

    variables = *(u8 **)((u8 *)data_021626e8.f0 + 0x10);
    argumentText = (void *)func_0210cce4(0);
    *(u8 *)((u8 *)data_02160204 + SCRIPT_OPERAND_COORDINATE_KIND) = 0;
    func_02005e80(operandText, data_02152020, argumentText);
    prefix = operandText[0];
    if ((prefix >= '0' && prefix <= '9') || prefix == '-') {
        func_02012590(operandText, data_02152024, &value);
        *(u8 *)((u8 *)data_02160204 + SCRIPT_OPERAND_COORDINATE_KIND) = 1;
        return value;
    }
    for (characterIndex = 0; characterIndex < 0x3f; characterIndex++) {
        operandText[characterIndex] = operandText[characterIndex + 1];
    }
    if (prefix != 'x') {
        func_02012590(operandText, data_02152028, &value);
    }
    switch (prefix) {
    case 'f': {
        f32 fixedValue = (f32)func_02017f64(operandText);
        return (s32)((fixedValue > 0.0f) ? (0.5f + 4096.0f * fixedValue) : (4096.0f * fixedValue - 0.5f));
    }
    case 'r': {
        value %= 360;
        value <<= 16;
        return value / 360;
    }
    case 'x':
        func_02012590(operandText, data_0215202c, &value);
        return value;
    case 'b':
        return *(u8 *)(variables + value + SCRIPT_OPERAND_BYTES);
    case 'n':
        return *(u32 *)(variables + value * 4 + SCRIPT_OPERAND_NUMBERS);
    case 'l':
        return *(u32 *)(variables + value * 4 + SCRIPT_OPERAND_LONGS);
    case 'a':
        return *(u32 *)(variables + SCRIPT_OPERAND_ACCUMULATOR);
    case 'm':
        *(u8 *)((u8 *)data_02160204 + SCRIPT_OPERAND_COORDINATE_KIND) = 1;
        if (coordinateMode == SCRIPT_OPERAND_RAW_COORDINATE_MODE) return value;
        return (value << 17) + 0x10000;
    case 's':
        *(u8 *)((u8 *)data_02160204 + SCRIPT_OPERAND_COORDINATE_KIND) = 2;
        if (coordinateMode == SCRIPT_OPERAND_RAW_COORDINATE_MODE) return value;
        return (value << 16) + 0x8000;
    }
    return 0;
}

s32 func_020f6118(s32 token, s32 fallback) {
    /* Parse a script number, including fixed-point, angle, hex, and centered-coordinate prefixes. */
    char text[SCRIPT_LITERAL_BUFFER_SIZE];
    s32 value = 0;
    s8 prefix;
    s32 character;
    func_02005e80(text, data_02152030, func_0210cd20(token, fallback));
    prefix = text[0];
    if ((prefix >= '0' && prefix <= '9') || prefix == '-') {
        func_02012590(text, data_02152034, &value);
        return value;
    }
    for (character = 0; character < SCRIPT_LITERAL_SHIFT_COUNT; character++)
        text[character] = text[character + 1];
    if (prefix != 'x') func_02012590(text, data_02152038, &value);
    switch (prefix) {
    case 'f': {
        f32 number = (f32)func_02017f64(text);
        return (s32)(number > 0.0f ? 0.5f + 4096.0f * number : 4096.0f * number - 0.5f);
    }
    case 'r':
        value %= SCRIPT_LITERAL_DEGREES_PER_TURN;
        value <<= 16;
        return value / SCRIPT_LITERAL_DEGREES_PER_TURN;
    case 'x':
        func_02012590(text, data_0215203c, &value);
        return value;
    case 'm': return (value << 17) + 0x8000;
    case 's':
        *((u8 *)data_02160204 + SCRIPT_LITERAL_COORDINATE_MODE_OFFSET) = SCRIPT_LITERAL_SCREEN_COORDINATES;
        return (value << 16) + 0x8000;
    }
    return 0;
}

s32 func_020f62f4(s32 value, s32 conversionMode) {
    /* Convert a map coordinate to centered fixed point, or degrees to a binary angle. */
    switch (conversionMode) {
    case SCRIPT_VALUE_MAP_COORDINATE:
        return (value << 17) + 0x8000;
    case SCRIPT_VALUE_ANGLE_DEGREES:
        return ((value % SCRIPT_LITERAL_DEGREES_PER_TURN) << 16) / SCRIPT_LITERAL_DEGREES_PER_TURN;
    default:
        return 0;
    }
}

extern const char data_02152040[], data_02152044[];
void *func_020f635c(void)
{
    /* Resolve a prefixed script operand to its writable variable storage. */
    u8 *variables;
    char *operandText;
    char text[SCRIPT_LITERAL_BUFFER_SIZE];
    s32 character;
    s8 prefix;
    s32 index = 0;
    variables = *((u8 **)(((u8 *)data_021626e8.f0) + 0x10));
    func_02005e80(text, data_02152040, func_0210cce4(NULL));
    operandText = text;
    prefix = operandText[0];
    for (character = 0; character < SCRIPT_LITERAL_SHIFT_COUNT; character++) {
        text[character] = operandText[character + 1];
    }
    func_02012590(operandText, data_02152044, &index);
    switch (prefix) {
    case 'b':
        return (variables + SCRIPT_OPERAND_BYTES) + index;
    case 'n':
        return ((u32 *)(variables + SCRIPT_OPERAND_NUMBERS)) + index;
    case 'l':
        return ((u32 *)(variables + SCRIPT_OPERAND_LONGS)) + index;
    case 'a':
        return variables + SCRIPT_OPERAND_ACCUMULATOR;
    default:
        return NULL;
    }
}

