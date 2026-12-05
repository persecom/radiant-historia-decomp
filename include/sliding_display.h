#ifndef SLIDING_DISPLAY_H
#define SLIDING_DISPLAY_H
#include "common.h"
/* Ten rendering pieces, each with eleven packed halfword parameters. */
typedef struct { s16 v[11]; } DisplayPieceTemplate;
typedef struct { DisplayPieceTemplate rec[10]; } DisplayPieceTemplateSet;
typedef DisplayPieceTemplate Rec11_020a4c98;
typedef DisplayPieceTemplateSet Buf220_020a4c98;
enum { DISPLAY_PIECE_COUNT = 10, DISPLAY_PIECE_TEMPLATE_WORDS = 11,
       DISPLAY_PIECE_BYTES = 0x20, DISPLAY_PIECE_LINK_OFFSET = 0x18,
       DISPLAY_STATE_BYTES = 0x58, DISPLAY_SLIDE_OFFSET = 0x3c };
/* The companion screen transition starts idle and owns a 20-byte state block. */
enum DisplayTransitionConstant {
    DISPLAY_TRANSITION_STATE_BYTES = 0x14, DISPLAY_TRANSITION_IDLE = 8,
    DISPLAY_TRANSITION_START = 0,
    /* Runtime flag asserted when a transition is requested. */
    DISPLAY_TRANSITION_REQUESTED = 0x20,
    DISPLAY_TRANSITION_KEEP_MAIN_FADE = 0x10
};
/* Linked draw records share texture selection and quad geometry. */
enum DisplayDrawRecordOffset {
    DISPLAY_DRAW_TEXTURE = 2, DISPLAY_DRAW_SOURCE_X = 4,
    DISPLAY_DRAW_SOURCE_Y = 6, DISPLAY_DRAW_WIDTH = 8,
    DISPLAY_DRAW_HEIGHT = 0xa, DISPLAY_DRAW_X = 0xc,
    DISPLAY_DRAW_Z = 0xe, DISPLAY_DRAW_Y = 0x10,
    DISPLAY_DRAW_SCALE_X = 0x12, DISPLAY_DRAW_SCALE_Y = 0x14,
    DISPLAY_DRAW_NEXT = 0x1c,
    /* Embedded list header; its first pointer owns the head display piece. */
    DISPLAY_DRAW_LIST = 0x48
};
#endif
