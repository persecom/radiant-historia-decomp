/* 24 functions from 0x020A56CC to 0x020A66B8 (main), found by ds-decomp. */
#include "common.h"
#include "quad_renderer.h"
#include "font_surface.h"
extern char data_0214fe5c[], data_0214fe6c[], data_0214fe78[], data_0214fe84[], data_0214fe90[], data_0214fea0[];
extern void *func_020a94b8(void *);
extern void *func_020a8844(int,int,int,int);
extern void *func_020a84b8(int,int);
extern void func_020a8810(void *,int);
extern void func_020a9830(void *,void *,int,int,int,int);
extern int func_020a9738(void *,u16);
extern void func_020a98ac(void *);
extern void func_020a98f4(void *);
typedef struct { s32 x, y; } Vec2s32_020A56CC;
static inline void LinePosition(s32 *out,u8 *point,s32 scale,s32 *offset) {
 out[0]=offset[0]+(*(s16 *)(point+6)*scale)/0x1000-32;
 out[1]=offset[1]+(*(s16 *)(point+8)*scale)/0x1000+8;
 out[0]<<=12;
 out[1]<<=12;
}
extern void *func_021092d8(const char *);
extern void func_02005e80(char *, const char *, ...);
extern s32 func_02092994(void *, s32);
extern s32 func_02109444(void *);
extern void func_021167f0(void *, void *);
extern void func_021093b0(void *);
extern char data_0214feb0[], data_0214fed0[], data_0214fef0[], data_0214fef4[], data_0214fef8[], data_0214fefc[];

extern void linked_list_remove(void *, void *);
extern void func_0210c5dc(void *);
extern u32 data_02155c3c;
extern void *func_0210c594(u32, u32);
extern void func_020a994c(void *);
extern void func_020a98a0(void *);
extern void func_020a9544(void *);
extern void func_0203bc34(void *, void *, void *, s32, s32, s32);
extern void func_020a899c(void *);
extern void func_020a9610(void *, void *, void *, void *, s32, s32);
extern u32 func_020a96f0(void *);
extern u8 **data_021600e4;
extern void *func_020a6360(void *, u8);
extern void func_021167ac(void *, s32);
extern void func_020a6320(void **);

typedef struct { u16 unk[10]; } Unk20;
extern const Unk20 data_0214357c;
extern const Unk20 data_021433b0;
extern u8 *data_02160134[2];
extern s32 func_020851bc(s32, s32, s32, s32, s32);
extern void func_020a3bbc(s32);
extern void func_021098ac(void *);

typedef struct {
    s32 x;
    s32 y;
    s32 z;
} Vec3s32_020A56CC;
void func_020a56cc(void) {
    /* Animate the prompt texture and slide its quad into position when requested. */
Unk20 promptQuad=data_021433b0;
u8 *promptState;
func_020a3bbc(0x27);
promptState=data_02160134[1];
if(!(*(s16 *)(promptState+SLIDING_PROMPT_FLAGS)&SLIDING_PROMPT_MOVING)) {
if(promptState[SLIDING_PROMPT_FRAME_TIMER]>=20) {
promptState[SLIDING_PROMPT_FRAME_TIMER]=0;
data_02160134[1][SLIDING_PROMPT_FRAME]=func_020851bc(data_02160134[1][SLIDING_PROMPT_FRAME],1,2,0,2);
} else data_02160134[1][SLIDING_PROMPT_FRAME_TIMER]=func_020851bc(promptState[SLIDING_PROMPT_FRAME_TIMER],1,20,0,1);
} else if(*(s16 *)(promptState+SLIDING_PROMPT_FLAGS)&SLIDING_PROMPT_SLIDE_LEFT) {
*(s16 *)(promptState+SLIDING_PROMPT_X)=260+(*(s16 *)(promptState+SLIDING_PROMPT_SLIDE_TICK)*-80)/4;
promptState=data_02160134[1];
if(*(s16 *)(promptState+SLIDING_PROMPT_SLIDE_TICK)>=4){
*(s16 *)(promptState+SLIDING_PROMPT_FLAGS)&=~SLIDING_PROMPT_MOVING;
*(s16 *)(data_02160134[1]+SLIDING_PROMPT_SLIDE_TICK)=0;
promptState=data_02160134[1];
*(s16 *)(promptState+SLIDING_PROMPT_SETTLED_X)=*(s16 *)(promptState+SLIDING_PROMPT_X);
} else *(s16 *)(data_02160134[1]+SLIDING_PROMPT_SLIDE_TICK)=func_020851bc(*(s16 *)(promptState+SLIDING_PROMPT_SLIDE_TICK),1,4,0,1);
}
promptQuad.unk[1]=0;
promptQuad.unk[2]=(s16)data_02160134[1][SLIDING_PROMPT_FRAME]*18;
promptQuad.unk[3]=promptQuad.unk[8]=64;
promptQuad.unk[4]=promptQuad.unk[9]=18;
promptQuad.unk[5]=*(s16 *)(data_02160134[1]+SLIDING_PROMPT_X);
promptQuad.unk[6]=164;
func_021098ac(&promptQuad);
}

void *func_020a583c(void) {
    return func_0210c594(0x80, data_02155c3c);
}

/* Stop text reveal and release a world-map text panel and both rendering surfaces. */
void func_020a5858(u8 *panel) {
    if (panel == NULL) {
        return;
    }
    if (*(u16 *)(panel + WORLD_TEXT_FLAGS) & WORLD_TEXT_REVEAL_ACTIVE) {
        func_020a994c(panel + WORLD_TEXT_REVEAL_TASK);
        func_020a98a0(panel + WORLD_TEXT_REVEAL_TASK);
    }
    func_020a9544(*(void **)(panel + 0));
    *(void **)(panel + 0) = NULL;
    if (*(u8 **)(panel + WORLD_TEXT_SURFACE) != NULL) {
        (*(void (**)(void *))(*(u8 **)(panel + WORLD_TEXT_SURFACE) + WORLD_TEXT_SURFACE_DESTROY_CALLBACK))(*(void **)(panel + WORLD_TEXT_SURFACE));
        *(void **)(panel + WORLD_TEXT_SURFACE) = NULL;
    }
    if (*(u8 **)(panel + WORLD_TEXT_TILE_SURFACE) != NULL) {
        (*(void (**)(void *))(*(u8 **)(panel + WORLD_TEXT_TILE_SURFACE) + WORLD_TEXT_SURFACE_DESTROY_CALLBACK))(*(void **)(panel + WORLD_TEXT_TILE_SURFACE));
        *(void **)(panel + WORLD_TEXT_TILE_SURFACE) = NULL;
    }
    if (panel != NULL) {
        func_0210c5dc(panel);
    }
}

/* Create or update a world-map text panel and position its rendered message. */
void func_020a58d8(u8 *panel, int panelKind, int messageIndex) {
int textWidth;
int zero=0;
switch(panelKind) {
case WORLD_TEXT_POINTS:
*(void**)panel=func_020a94b8(data_0214fe5c);
*(void**)(panel+WORLD_TEXT_TILE_SURFACE)=func_020a8844(16,0x1e0,16,2);
break;
case WORLD_TEXT_LABELS:
*(void**)panel=func_020a94b8(data_0214fe6c);
*(void**)(panel+WORLD_TEXT_TILE_SURFACE)=func_020a8844(16,0x240,16,2);
break;
case WORLD_TEXT_CAMP:
*(void**)(panel+WORLD_TEXT_SURFACE)=func_020a84b8(5,1);
func_020a8810(*(void**)(panel+WORLD_TEXT_SURFACE),4);
*(void**)panel=func_020a94b8(data_0214fe78);
func_020a9830(panel+WORLD_TEXT_REVEAL_TASK,panel+WORLD_TEXT_CURSOR,0xf0,16,zero,zero);
func_020a9610(panel+WORLD_TEXT_CURSOR,*(void**)panel,(void*)1,*(void**)(panel+WORLD_TEXT_SURFACE),zero,zero);
*(u16*)(panel+WORLD_TEXT_FLAGS)|=1;
break;
case WORLD_TEXT_CAMP_HEADING:
*(void**)(panel+WORLD_TEXT_SURFACE)=func_020a84b8(5,1);
func_020a8810(*(void**)(panel+WORLD_TEXT_SURFACE),4);
*(void**)panel=func_020a94b8(data_0214fe84);
func_020a9830(panel+WORLD_TEXT_REVEAL_TASK,panel+WORLD_TEXT_CURSOR,0xf0,16,zero,zero);
func_020a9610(panel+WORLD_TEXT_CURSOR,*(void**)panel,(void*)4,*(void**)(panel+WORLD_TEXT_SURFACE),zero,zero);
textWidth=func_020a9738(**(void***)(panel+WORLD_TEXT_CURSOR),4);
func_020a98ac(panel+WORLD_TEXT_REVEAL_TASK);
func_020a98f4(panel+WORLD_TEXT_REVEAL_TASK);
*(int*)(*(u8**)(panel+WORLD_TEXT_SURFACE)+0x4c)=0x2bc000;
*(int*)(*(u8**)(panel+WORLD_TEXT_SURFACE)+0x44)=(128-textWidth/2)<<12;
*(int*)(*(u8**)(panel+WORLD_TEXT_SURFACE)+0x48)=0x2000;
*(u16*)(panel+WORLD_TEXT_FLAGS)|=1;
break;
case WORLD_TEXT_CAMP_MESSAGE:
func_020a994c(panel+WORLD_TEXT_REVEAL_TASK);
textWidth=messageIndex-100;
func_020a9610(panel+WORLD_TEXT_CURSOR,*(void**)panel,(void*)textWidth,*(void**)(panel+WORLD_TEXT_SURFACE),128,zero);
textWidth=func_020a9738(**(void***)(panel+WORLD_TEXT_CURSOR),(u16)textWidth);
func_020a98ac(panel+WORLD_TEXT_REVEAL_TASK);
*(int*)(*(u8**)(panel+WORLD_TEXT_SURFACE)+0x4c)=0x2bc000;
*(int*)(*(u8**)(panel+WORLD_TEXT_SURFACE)+0x44)=(128-textWidth/2)<<12;
*(int*)(*(u8**)(panel+WORLD_TEXT_SURFACE)+0x48)=0xb2000;
*(u16*)(panel+WORLD_TEXT_FLAGS)|=1;
break;
case WORLD_TEXT_POINT_OVERLAY:
*(void**)(panel+WORLD_TEXT_SURFACE)=func_020a84b8(5,1);
func_020a8810(*(void**)(panel+WORLD_TEXT_SURFACE),16);
*(void**)panel=func_020a94b8(data_0214fe90);
func_020a9610(panel+WORLD_TEXT_CURSOR,*(void**)panel,(void*)1,*(void**)(panel+WORLD_TEXT_SURFACE),zero,zero);
break;
case WORLD_TEXT_TIME_HELP:
*(void**)(panel+WORLD_TEXT_SURFACE)=func_020a84b8(5,4);
func_020a8810(*(void**)(panel+WORLD_TEXT_SURFACE),7);
*(void**)panel=func_020a94b8(data_0214fea0);
func_020a9610(panel+WORLD_TEXT_CURSOR,*(void**)panel,(void*)1,*(void**)(panel+WORLD_TEXT_SURFACE),zero,zero);
*(int*)(*(u8**)(panel+WORLD_TEXT_SURFACE)+0x4c)=0x2bc000;
*(int*)(*(u8**)(panel+WORLD_TEXT_SURFACE)+0x44)=0xf000;
*(int*)(*(u8**)(panel+WORLD_TEXT_SURFACE)+0x48)=0x3a000;
break;
}
}

/* Clear the display, draw optional text at the origin, and upload changed texture rows. */
void func_020a5bf4(u8 *display, void *text) {
    (*(void (**)(void *))(*(u8 **)(display + TEXT_DISPLAY_RENDERER) + FONT_SURFACE_CLEAR_CALLBACK))(*(void **)(display + TEXT_DISPLAY_RENDERER));
    if (text != NULL) {
        func_0203bc34(*(void **)(display + TEXT_DISPLAY_RESOURCES), *(void **)(display + TEXT_DISPLAY_RENDERER), text, 0, 0, 0);
    }
    func_020a899c(*(void **)(display + TEXT_DISPLAY_RENDERER));
}

void func_020a5c40(u8 *display, void *text) {
    /* Set up the text cursor and renderer, cache text width, and initialize position and motion. */
    func_020a9610(display + TEXT_DISPLAY_CURSOR, *(void **)(display + TEXT_DISPLAY_RESOURCES), text, *(void **)(display + TEXT_DISPLAY_RENDERER), 0, 0);
    func_020a5bf4(display, text);
    *(u32 *)(display + TEXT_DISPLAY_WIDTH) = func_020a96f0(*(void **)(display + TEXT_DISPLAY_TEXT));
    *(s32 *)(*(u8 **)(display + TEXT_DISPLAY_RENDERER) + TEXT_RENDERER_POSITION_X) = 0x5000;
    *(s32 *)(*(u8 **)(display + TEXT_DISPLAY_RENDERER) + TEXT_RENDERER_POSITION_Y) = 0x4000;
    *(s32 *)(*(u8 **)(display + TEXT_DISPLAY_RENDERER) + TEXT_RENDERER_POSITION_Z) = 0x2bc000;
    *(Vec3s32_020A56CC *)(display + TEXT_DISPLAY_INITIAL_POSITION) = *(Vec3s32_020A56CC *)(*(u8 **)(display + TEXT_DISPLAY_RENDERER) + TEXT_RENDERER_POSITION_X);
    *(s32 *)(display + TEXT_DISPLAY_MOTION_X) = -0x96000;
    *(s32 *)(display + TEXT_DISPLAY_MOTION_Y) = 0;
    *(s32 *)(display + TEXT_DISPLAY_MOTION_Z) = 0;
}

void func_020a5cd4(void *arg0) {
    *(s32 *)((u8 *)arg0 + 0x6c) = -0x5000;
}

/* Clear the text display's renderer and upload its changed texture rows, if present. */
void func_020a5ce4(void *display) {
    if (*(void **)((u8 *)display + TEXT_DISPLAY_RENDERER) == NULL) {
        return;
    }
    ((void (*)(void *))*(void **)((u8 *)*(void **)((u8 *)display + TEXT_DISPLAY_RENDERER) + FONT_SURFACE_CLEAR_CALLBACK))(*(void **)((u8 *)display + TEXT_DISPLAY_RENDERER));
    func_020a899c(*(void **)((u8 *)display + TEXT_DISPLAY_RENDERER));
}

void func_020a5d0c(void *display) {
    /* Position the text renderer at its initial position plus the motion offset. */
    *(s32 *)((u8 *)*(void **)((u8 *)display + TEXT_DISPLAY_RENDERER) + TEXT_RENDERER_POSITION_X) = *(s32 *)((u8 *)display + TEXT_DISPLAY_INITIAL_POSITION) + *(s32 *)((u8 *)display + TEXT_DISPLAY_MOTION_X);
    *(s32 *)((u8 *)*(void **)((u8 *)display + TEXT_DISPLAY_RENDERER) + TEXT_RENDERER_POSITION_Y) = *(s32 *)((u8 *)display + TEXT_DISPLAY_INITIAL_POSITION + 4) + *(s32 *)((u8 *)display + TEXT_DISPLAY_MOTION_Y);
    *(s32 *)((u8 *)*(void **)((u8 *)display + TEXT_DISPLAY_RENDERER) + TEXT_RENDERER_POSITION_Z) = *(s32 *)((u8 *)display + TEXT_DISPLAY_INITIAL_POSITION + 8) + *(s32 *)((u8 *)display + TEXT_DISPLAY_MOTION_Z);
}

void *func_020a5d4c(void) {
    return func_0210c594(0xb4, data_02155c3c);
}

extern char *func_02092a40(void *,char *);
void func_020a5d68(void *points, s32 table_kind) {
    char path[32];
    u8 *point;
    void *csv;
    u16 row_index = 0;
    /* Load world or time-move map point rows and append them to the destination list. */
    if (table_kind == WORLD_POINT_TABLE_WORLD) func_02005e80(path, data_0214feb0);
    else if (table_kind == WORLD_POINT_TABLE_TIME_MOVE) func_02005e80(path, data_0214fed0);
    csv = func_021092d8(path);
    if (!csv) return;
    do {
        point = func_020a5d4c();
        *(u16 *)(point) = func_02092994(csv, 0);
        *(u16 *)(point + WORLD_POINT_ROW) = row_index;
        *(u16 *)(point + WORLD_POINT_X) = func_02092994(csv, 0);
        *(u16 *)(point + WORLD_POINT_Y) = func_02092994(csv, 0);
        point[0x18] = func_02092994(csv, 0);
        point[0x19] = func_02092994(csv, 0);
        point[0x1a] = func_02092994(csv, 0);
        point[0x1b] = func_02092994(csv, 0);
        func_02005e80(point + WORLD_POINT_NAME, data_0214fef4, func_02092a40(csv, data_0214fef0));
        func_02005e80(point + WORLD_POINT_DESCRIPTION, data_0214fefc, func_02092a40(csv, data_0214fef8));
        func_021167f0(points, point);
        row_index++;
    } while (func_02109444(csv));
    if (csv) func_021093b0(csv);
}

/* Unlink and free every object in the list, leaving its header empty. */
void func_020a5ed4(void **list) {
    void *object;
    while ((object = *list) != NULL) {
        linked_list_remove(list, object);
        if (object != NULL) {
            func_0210c5dc(object);
        }
    }
}

/* Find a world or time-move map point by its ID. */
void *func_020a5f14(u8 **pointList, u16 pointId) {
    u8 *point = *pointList;
    while (point != NULL) {
        if (*(u16 *)(point + 0) == pointId) return point;
        point = *(u8 **)(point + WORLD_MAP_POINT_NEXT);
    }
    return NULL;
}

/* Find a world or time-move map point by its table row. */
void *func_020a5f40(u8 **pointList, u16 rowIndex) {
    u8 *point = *pointList;
    while (point != NULL) {
        if (*(u16 *)(point + WORLD_POINT_ROW) == rowIndex) return point;
        point = *(u8 **)(point + WORLD_MAP_POINT_NEXT);
    }
    return NULL;
}

/* Find the route slot joining the requested map point to an endpoint value. */
s32 func_020a5f6c(u8 *unused, u8 *point, u16 pointId, u16 endpointValue) {
    u16 storedPointId = *(u16 *)point;
    u8 *map = (u8 *)data_021600e4;
    s32 routeSlot;
    if (storedPointId == pointId) {
        for (routeSlot = 0; routeSlot < 4; routeSlot++) {
            u8 routeId; void *route; void *endpointA, *endpointB;
            switch (routeSlot) {
            case 0: routeId = point[WORLD_POINT_ROUTE_0]; break;
            case 1: routeId = point[WORLD_POINT_ROUTE_1]; break;
            case 2: routeId = point[WORLD_POINT_ROUTE_2]; break;
            case 3: routeId = point[WORLD_POINT_ROUTE_3]; break;
            }
            route = func_020a6360(map + WORLD_MAP_ROUTE_LIST, routeId);
            if (route != NULL) {
                endpointA = *(void **)((u8 *)route + WORLD_ROUTE_ENDPOINT_A);
                endpointB = *(void **)((u8 *)route + WORLD_ROUTE_ENDPOINT_B);
                if (*(u16 *)((u8 *)endpointA + WORLD_ROUTE_POINT_ENDPOINT_VALUE) == endpointValue) return (s8)routeSlot;
                if (*(u16 *)((u8 *)endpointB + WORLD_ROUTE_POINT_ENDPOINT_VALUE) == endpointValue) return (s8)routeSlot;
            }
        }
    }
    return -1;
}

void func_020a6020(void) {
    /* Draw centered 16-pixel markers for visible points on the world map. */
    Unk20 markerQuad = data_0214357c;
    u8 *point;

    *(volatile u32 *)QUAD_GX_POLYGON_ATTR = WORLD_MAP_MARKER_POLYGON_ATTR;
    *(volatile u32 *)QUAD_GX_COLOR = QUAD_COLOR_WHITE;
    markerQuad.unk[QUAD_DESC_TEXTURE_X] = 0;
    markerQuad.unk[QUAD_DESC_TEXTURE_Y] = 0;
    markerQuad.unk[QUAD_DESC_TEXTURE_WIDTH] = WORLD_MAP_MARKER_SIZE;
    markerQuad.unk[QUAD_DESC_TEXTURE_HEIGHT] = WORLD_MAP_MARKER_SIZE;
    markerQuad.unk[QUAD_DESC_DISPLAY_WIDTH] = WORLD_MAP_MARKER_SIZE;
    markerQuad.unk[QUAD_DESC_DISPLAY_HEIGHT] = WORLD_MAP_MARKER_SIZE;
    map_bind_texture(WORLD_MAP_MARKER_TEXTURE);

    point = *(u8 **)((u8 *)data_021600e4 + WORLD_MAP_MARKER_LIST);
    while (point != NULL) {
        u8 *mapState = (u8 *)data_021600e4;
        s32 screenX = *(s16 *)(point + WORLD_MAP_POINT_X);
        s32 screenY = *(s16 *)(point + WORLD_MAP_POINT_Y);
        screenX = (screenX * *(s32 *)(mapState + WORLD_MAP_SCALE)) / QUAD_FX_ONE - 0x20;
        screenY = (screenY * *(s32 *)(mapState + WORLD_MAP_SCALE)) / QUAD_FX_ONE + 8;
        if (screenX > 0 && screenY > 0) {
            markerQuad.unk[QUAD_DESC_POSITION_X] = *(s32 *)(mapState + WORLD_MAP_OFFSET_X) + screenX - 8;
            markerQuad.unk[QUAD_DESC_POSITION_Y] = *(s32 *)(mapState + WORLD_MAP_OFFSET_Y) + screenY - 8;
            func_021098ac(&markerQuad);
        }
        point = *(u8 **)(point + WORLD_MAP_POINT_NEXT);
    }
}

/* Allocate a zeroed map route and initialize its intrusive waypoint list. */
void *func_020a6138(void) {
    u8 *route = (u8 *)func_0210c594(WORLD_ROUTE_BYTES, data_02155c3c);
    func_021167ac(route + WORLD_ROUTE_POINTS, WORLD_ROUTE_POINT_LINK);
    return route;
}

void *func_020a6168(void) {
    return func_0210c594(0x14, data_02155c3c);
}

extern char data_0214ff00[32];
extern char data_0214ff20[32];
extern void func_02005e80(char *, const char *, ...);
extern void *func_021092d8(const char *);
extern s32 func_02092994(void *, s32);
extern void *func_020a6168(void);
extern s32 func_02109444(void *);
extern void func_021167f0(void *, void *);
extern void func_021093b0(void *);
/* Load world or TM map routes and their waypoint records from CSV into the destination list. */
void func_020a6184(void *routes, s32 routeTable) {
    char path[32];
    void *csv;
    u8 *route;
    u8 *waypoint;
    u16 pointIndex;
    s32 lastPointIndex;
    u16 pointCount;
    u16 routeId;

    if (routeTable == WORLD_ROUTE_TABLE_WORLD) {
        func_02005e80(path, data_0214ff00);
    } else if (routeTable == WORLD_ROUTE_TABLE_TM) {
        func_02005e80(path, data_0214ff20);
    }

    csv = func_021092d8(path);
    if (csv == NULL) {
        return;
    }

    do {
        routeId = func_02092994(csv, 0);
        if (routeId == 0) {
            break;
        }
        route = (u8 *)func_020a6138();
        *(u16 *)(route + WORLD_ROUTE_ID) = routeId;
        *(u32 *)(route + WORLD_ROUTE_FIELD_18) = 0;
        pointCount = func_02092994(csv, 0);
        if (pointCount != 0) {
            lastPointIndex = pointCount - 1;
            pointIndex = 0;
            do {
                waypoint = (u8 *)func_020a6168();
                func_02109444(csv);
                *(u16 *)(waypoint + WORLD_ROUTE_POINT_ID) = func_02092994(csv, 0);
                *(u16 *)(waypoint + WORLD_ROUTE_POINT_X) = func_02092994(csv, 0);
                *(u16 *)(waypoint + WORLD_ROUTE_POINT_Y) = func_02092994(csv, 0);
                if (pointIndex == 0 || pointIndex == lastPointIndex) {
                    *(u16 *)(waypoint + WORLD_ROUTE_POINT_ENDPOINT_VALUE) = func_02092994(csv, 0);
                }
                func_021167f0(route + WORLD_ROUTE_POINTS, waypoint);
                pointIndex++;
            } while (pointIndex < pointCount);
        }
        func_021167f0(routes, route);
    } while (func_02109444(csv));

    if (csv != NULL) {
        func_021093b0(csv);
    }
}

void func_020a62d8(void **routes) {
    /* Free every map route after freeing its waypoint list. */
    void *route;
    while ((route = *routes) != NULL) {
        func_020a6320((void **)((u8 *)route + WORLD_ROUTE_POINTS));
        linked_list_remove(routes, route);
        if (route != NULL) {
            func_0210c5dc(route);
        }
    }
}

/* Unlink and free every object in the list, leaving its header empty. */
void func_020a6320(void **list) {
    void *object;
    while ((object = *list) != NULL) {
        linked_list_remove(list, object);
        if (object != NULL) {
            func_0210c5dc(object);
        }
    }
}

/* Find a world-map route by its identifier, or return NULL. */
void *func_020a6360(void *routes, u8 routeId) {
    u8 *route = *(u8 **)routes;
    if (route != NULL) {
        do {
            if (*(u16 *)route == routeId) {
                return route;
            }
            route = *(u8 **)(route + WORLD_ROUTE_NEXT);
        } while (route != NULL);
    }
    return NULL;
}

extern s32 func_020a66b8(s32 *,s32 *,s32 *,s32 *,s32,s32,s32,s32);
#pragma optimization_level 3
/* Draw scaled dotted paths, carrying dot spacing across segments and excluding endpoint circles. */
void func_020a638c(u8 **paths,s32 scale,s32 *offset,s32 extraHalfword) {
 u8 *nextPoint;
 u8 *path=*paths;
 s32 segmentStart[2],segmentEnd[2],excludeStart[2],excludeEnd[2];
 s32 remainingSpacing;
 if(!path)return;
 do {
 u8 *point=*(u8 **)(path+UI_PATH_FIRST_POINT);
 remainingSpacing=UI_PATH_FIXED_ONE;
 if(point) {
 excludeStart[0]=offset[0]+(*(s16 *)(point+UI_PATH_POINT_X)*scale)/UI_PATH_FIXED_ONE-UI_PATH_X_OFFSET;
 excludeStart[1]=offset[1]+(*(s16 *)(point+UI_PATH_POINT_Y)*scale)/UI_PATH_FIXED_ONE+UI_PATH_Y_OFFSET;
 excludeStart[0]<<=12;excludeStart[1]<<=12;
 }
 nextPoint=*(u8 **)(path+UI_PATH_END_POINT);
 if(nextPoint) {
 excludeEnd[0]=offset[0]+(*(s16 *)(nextPoint+UI_PATH_POINT_X)*scale)/UI_PATH_FIXED_ONE-UI_PATH_X_OFFSET;
 excludeEnd[1]=offset[1]+(*(s16 *)(nextPoint+UI_PATH_POINT_Y)*scale)/UI_PATH_FIXED_ONE+UI_PATH_Y_OFFSET;
 excludeEnd[0]<<=12;excludeEnd[1]<<=12;
 }
 while(point) {
 nextPoint=*(u8 **)(point+UI_PATH_POINT_NEXT);
 if(nextPoint) {
 segmentStart[0]=offset[0]+(*(s16 *)(point+UI_PATH_POINT_X)*scale)/UI_PATH_FIXED_ONE-UI_PATH_X_OFFSET;
 segmentStart[1]=offset[1]+(*(s16 *)(point+UI_PATH_POINT_Y)*scale)/UI_PATH_FIXED_ONE+UI_PATH_Y_OFFSET;
 
 segmentEnd[0]=offset[0]+(*(s16 *)(nextPoint+UI_PATH_POINT_X)*scale)/UI_PATH_FIXED_ONE-UI_PATH_X_OFFSET;
 segmentEnd[1]=offset[1]+(*(s16 *)(nextPoint+UI_PATH_POINT_Y)*scale)/UI_PATH_FIXED_ONE+UI_PATH_Y_OFFSET;
 segmentStart[0]<<=12;segmentStart[1]<<=12;segmentEnd[0]<<=12;segmentEnd[1]<<=12;
 remainingSpacing=func_020a66b8(segmentStart,segmentEnd,excludeStart,excludeEnd,UI_PATH_DOT_SPACING,remainingSpacing,extraHalfword,*(s32 *)(path+UI_PATH_ALTERNATE_TEXTURE));
 }
 point=nextPoint;
 }
 path=*(u8 **)(path+UI_PATH_NEXT);
 }while(path);
}
#pragma optimization_level 4
extern const s16 gSinCosTable[];
/* Draw an untextured quad strip between two endpoints with an angle-based width. */
void func_020a655c(s32 *start,s32 *end,s32 angle,s32 useRed,s32 z) {
s32 cosOffset,sinOffset;
sinOffset=gSinCosTable[(angle>>4)*2];
cosOffset=gSinCosTable[(angle>>4)*2+1];
*(volatile u32 *)QUAD_GX_MTX_PUSH=0;
*(volatile u32 *)QUAD_GX_TEXIMAGE_PARAM=0;
*(volatile u32 *)QUAD_GX_POLYGON_ATTR=LINE_STRIP_POLYGON_ATTR;
*(volatile u32 *)QUAD_GX_MTX_SCALE=LINE_STRIP_XY_SCALE;
*(volatile u32 *)QUAD_GX_MTX_SCALE=LINE_STRIP_XY_SCALE;
*(volatile u32 *)QUAD_GX_MTX_SCALE=QUAD_FX_ONE;
if(useRed==0) *(volatile u32 *)QUAD_GX_COLOR=LINE_STRIP_COLOR_MUTED;
else *(volatile u32 *)QUAD_GX_COLOR=LINE_STRIP_COLOR_RED;
*(volatile u32 *)QUAD_GX_BEGIN=GX_PRIMITIVE_QUAD_STRIP;
*(volatile s32 *)QUAD_GX_MTX_TRANSLATE=start[0]+(sinOffset>>12);
*(volatile s32 *)QUAD_GX_MTX_TRANSLATE=start[1]+(cosOffset>>12);
*(volatile s32 *)QUAD_GX_MTX_TRANSLATE=z;
*(volatile u32 *)QUAD_GX_VTX_16=0;
*(volatile s32 *)QUAD_GX_MTX_TRANSLATE=(start[0]-(sinOffset>>12))-(start[0]+(sinOffset>>12));
*(volatile s32 *)QUAD_GX_MTX_TRANSLATE=(start[1]-(cosOffset>>12))-(start[1]+(cosOffset>>12));
*(volatile s32 *)QUAD_GX_MTX_TRANSLATE=z;
*(volatile u32 *)QUAD_GX_VTX_16=0;
*(volatile s32 *)QUAD_GX_MTX_TRANSLATE=(end[0]+(sinOffset>>12))-(start[0]-(sinOffset>>12));
*(volatile s32 *)QUAD_GX_MTX_TRANSLATE=(end[1]+(cosOffset>>12))-(start[1]-(cosOffset>>12));
*(volatile s32 *)QUAD_GX_MTX_TRANSLATE=z;
*(volatile u32 *)QUAD_GX_VTX_16=0;
*(volatile s32 *)QUAD_GX_MTX_TRANSLATE=(end[0]-(sinOffset>>12))-(end[0]+(sinOffset>>12));
*(volatile s32 *)QUAD_GX_MTX_TRANSLATE=(end[1]-(cosOffset>>12))-(end[1]+(cosOffset>>12));
*(volatile s32 *)QUAD_GX_MTX_TRANSLATE=z;
*(volatile u32 *)QUAD_GX_VTX_16=0;
*(volatile u32 *)QUAD_GX_END=0;
*(volatile u32 *)QUAD_GX_MTX_POP=1;
}

