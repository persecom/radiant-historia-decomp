#ifndef PANEL_QUAD_H
#define PANEL_QUAD_H
#include "common.h"
/* Flags, texture rectangle, translation and output size, in signed halfwords. */
typedef struct { s16 data[10]; } PanelQuadPacket;
/* Four records of texture rectangle, translation and output size. */
typedef struct { s16 data[36]; } PanelFourQuadTemplates;
enum PanelQuadConstants { PANEL_QUAD_COUNT = 4, PANEL_QUAD_TEMPLATE_STRIDE = 9 };
#endif
