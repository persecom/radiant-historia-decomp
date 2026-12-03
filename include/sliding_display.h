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
#endif
