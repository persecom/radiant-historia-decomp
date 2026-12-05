/* 23 functions from 0x020A66B8 to 0x020A7598 (main), found by ds-decomp. */
#include "common.h"
typedef UiGridOverlayLayout Table_020a6ed0;
extern const Table_020a6ed0 data_021435cc;
extern u8 *data_02160200;
#include "textured_quad.h"
#include "field_actor_ai.h"
#include "sprite_manager.h"
typedef TexturedQuadCommand Unk_020a7194;
extern const Unk_020a7194 data_021435a4;
extern const Unk_020a7194 data_02143590;
extern const s16 gSinCosTable[];
extern s32 func_02002404(s32, s32);
extern s32 func_0210c28c(void *, void *);
extern const Unk_020a7194 data_021435b8;
extern void func_020a3bbc(s32), func_020a3c54(s32);
extern void func_021098ac(void *);
extern char data_0214ff8c[], data_0214ffa4[];
extern void func_02005e80(char *, const char *, ...);
extern void *func_021092d8(char *);
extern s32 func_02092994(void *, s32);
extern s32 func_02109444(void *);
extern void func_021093b0(void *);
extern s32 func_020bdb30(u16, u8);
extern u8 data_0214ffc4[], data_0214ffe4[];
extern void func_021167ac(void *, s32);
extern void func_020f2524(void *, void *, s32, void *, void *);

extern void linked_list_remove(void *, void *);
extern void func_0210c5dc(void *);
extern void *func_0210c594(s32, void *);
extern void *data_02155c3c;
extern void func_021167f0(void *, void *);
extern u8 *data_021600e4;
extern u32 func_020bdba0(u16);
extern void func_020a6c44(void *, u16);
extern u16 data_02162908[];
void func_020a6c04(void *arg0, u16 arg1, u8 arg2);
void func_020a6c74(void *arg0, u16 arg1, u16 arg2);
extern char data_0214ff40[];
extern char data_0214ff58[];
extern char data_0214ff78[];
extern char data_0214ff80[];
/* Draw evenly spaced dots along a line outside two exclusion circles; return leftover spacing. */
s32 func_020a66b8(s32 *lineStart, s32 *lineEnd, void *excludeStart, void *excludeEnd, s32 spacing, s32 startDistance, s32 extraHalfword, s32 alternateTexture) {
s32 length, distance, directionX, directionY, angle;
s32 point[2];
Unk_020a7194 quad;
angle=func_02002404(lineEnd[0]-lineStart[0],lineEnd[1]-lineStart[1])>>4;
directionX=gSinCosTable[angle*2]; directionY=gSinCosTable[angle*2+1];
length=func_0210c28c(lineStart,lineEnd); distance=startDistance;
if(length<distance) return distance-length;
quad=data_02143590;
*(volatile u32*)0x40004a4=0x1f0080;
*(volatile u32*)0x4000480=0x7fff;
quad.data[UI_QUAD_SOURCE_X]=0;quad.data[UI_QUAD_SOURCE_Y]=0;quad.data[UI_QUAD_WIDTH]=4;quad.data[UI_QUAD_HEIGHT]=5;
quad.data[UI_QUAD_TEXTURE_WIDTH]=4;quad.data[UI_QUAD_TEXTURE_HEIGHT]=5;quad.data[UI_QUAD_EXTRA_HALFWORD]=extraHalfword;
if(alternateTexture) func_020a3bbc(UI_LINK_TEXTURE_ALTERNATE); else func_020a3bbc(UI_LINK_TEXTURE_NORMAL);
do {
point[0]=lineStart[0]+(s32)(((long long)directionX*distance+0x800)>>12);
point[1]=lineStart[1]+(s32)(((long long)directionY*distance+0x800)>>12);
quad.data[UI_QUAD_X]=((point[0]>>11)-4)>>1;
quad.data[UI_QUAD_Y]=((point[1]>>11)-5)>>1;
if(func_0210c28c(point,excludeStart)>UI_LINK_EXCLUSION_RADIUS && func_0210c28c(point,excludeEnd)>UI_LINK_EXCLUSION_RADIUS) func_021098ac(&quad);
distance+=spacing;
}while(distance<=length);
return distance-length;
}

/* Apply CSV and saved discovery flags to world-map or time-travel nodes. */
void func_020a6888(s32 mapMode, s32 worldId, void *nodeList) {
    char csvPath[0x20];
    char nodeName[0x20];
    void *csv;
    u8 *node;
    u16 enabled;
    u16 nodeIndex;

    if (mapMode == MAP_NODE_MODE_WORLD) {
        func_02005e80(csvPath, data_0214ff40, worldId);
    } else if (mapMode == MAP_NODE_MODE_TIME) {
        func_02005e80(csvPath, data_0214ff58, 1);
    }

    csv = func_021092d8(csvPath);
    if (csv == NULL) {
        return;
    }

    node = *(u8 **)nodeList;
    nodeIndex = 1;
    while (node != NULL) {
        enabled = func_02092994(csv, 0);
        if (mapMode == MAP_NODE_MODE_WORLD) {
            if (enabled == 0) {
                *(u32 *)(node + MAP_NODE_ENABLED) = 0;
            } else if (enabled == 1) {
                *(u32 *)(node + MAP_NODE_ENABLED) = 1;
            }
        } else if (mapMode == MAP_NODE_MODE_TIME) {
            enabled = 0;
        }
        func_02109444(csv);

        if (mapMode == MAP_NODE_MODE_WORLD) {
            func_02005e80(nodeName, data_0214ff78, nodeIndex);
        } else if (mapMode == MAP_NODE_MODE_TIME) {
            func_02005e80(nodeName, data_0214ff80, nodeIndex);
        }

        if (mapMode == MAP_NODE_MODE_WORLD) {
            func_020bdb30((u16)(nodeIndex + MAP_NODE_WORLD_FLAG_BASE), (u8)enabled);
        } else if (mapMode == MAP_NODE_MODE_TIME) {
            s32 flagId = nodeIndex + MAP_NODE_TIME_FLAG_BASE;
            if (enabled != 1 && enabled == 0) {
                if (func_020bdba0((u16)flagId) == 1) {
                    *(u32 *)(node + MAP_NODE_ENABLED) = 1;
                }
            }
            if (*(u32 *)(node + MAP_NODE_ENABLED) != 0) {
                node[MAP_NODE_FLAGS] |= MAP_NODE_KNOWN;
            } else {
                *(u32 *)(node + MAP_NODE_ENABLED) = 1;
                node[MAP_NODE_FLAGS] |= MAP_NODE_NEW;
            }
        }

        node = *(u8 **)(node + MAP_NODE_NEXT);
        nodeIndex++;
    }

    if (csv != NULL) {
        func_021093b0(csv);
    }
}

/* Refresh each world-map node's enabled and discovered states from saved flags. */
void func_020a6a20(void *nodeList) {
    u8 *node = *(u8 **)nodeList;
    s32 nodeIndex = 0;
    while (node != NULL) {
        *(u32 *)(node + MAP_NODE_ENABLED) = (u8)func_020bdba0((u16)(nodeIndex + MAP_NODE_FIRST_WORLD_FLAG));
        *(u32 *)(node + MAP_NODE_DISCOVERED) = (u8)func_020bdba0((u16)(*(u32 *)(data_021600e4 + MAP_STATE_DISCOVERY_FLAG_BASE) + nodeIndex));
        node = *(u8 **)(node + MAP_NODE_NEXT);
        nodeIndex++;
    }
}

void func_020a6a88(s32 mapMode, s32 worldId) {
    /* Load world-map flag defaults, preserving flags that are already set. */
    char csvPath[32];
    void *csv;
    s32 enabledFlagId;
    u16 enabled, nodeIndex, discovered;
    s32 discoveredFlagId;
    if (mapMode == 0) func_02005e80(csvPath, data_0214ff8c, worldId);
    else if (mapMode == 1) func_02005e80(csvPath, data_0214ffa4, worldId);
    csv = func_021092d8(csvPath);
    if (csv == NULL) return;
    nodeIndex = 1;
    do {
        enabled = func_02092994(csv, 0);
        discovered = func_02092994(csv, 0);
        if (mapMode == 0) { enabledFlagId = nodeIndex + 0x7f; discoveredFlagId = nodeIndex + 0x4a0; }
        if (mapMode == 0) {
            func_020bdb30((u16)enabledFlagId, (u8)enabled);
            if (func_020bdba0((u16)discoveredFlagId) == 0) func_020bdb30((u16)discoveredFlagId, (u8)discovered);
        }
        nodeIndex++;
    } while (func_02109444(csv));
    if (csv != NULL) func_021093b0(csv);
}

/* Propagate each map node's owner, flags, and discovery state to its linked destination nodes. */
void func_020a6b88(void *mapNodes, void *destinationNodes) {
    u8 *mapNode = *(u8 **)mapNodes;
    while (mapNode != NULL) {
        u8 *link = *(u8 **)(mapNode + MAP_NODE_LINKS);
        while (link != NULL) {
            if (*(u16 *)(link + MAP_NODE_LINK_TARGET) != 0) {
                func_020a6c74(destinationNodes, *(u16 *)(link + MAP_NODE_LINK_TARGET), *(u16 *)mapNode);
                func_020a6c04(destinationNodes, *(u16 *)(link + MAP_NODE_LINK_TARGET), *(u8 *)(mapNode + MAP_NODE_FLAGS));
                if (*(u32 *)(mapNode + MAP_NODE_DISCOVERED) != 0) {
                    func_020a6c44(destinationNodes, *(u16 *)(link + MAP_NODE_LINK_TARGET));
                }
            }
            link = *(u8 **)(link + MAP_NODE_LINK_NEXT);
        }
        mapNode = *(u8 **)(mapNode + MAP_NODE_NEXT);
    }
}

/* Enable the time-map node with the requested ID and merge its display flags. */
void func_020a6c04(void *nodeList, u16 nodeId, u8 flags) {
    u8 *node = *(u8 **)nodeList;
    while (node != NULL) {
        if (*(u16 *)node == nodeId) {
            *(u32 *)(node + TIME_MAP_NODE_ENABLED) = 1;
            *(u8 *)(node + TIME_MAP_NODE_FLAGS) |= flags;
            return;
        }
        node = *(u8 **)(node + TIME_MAP_NODE_NEXT);
    }
}

/* Mark the time-map node with the requested ID as discovered. */
void func_020a6c44(void *nodeList, u16 nodeId) {
    u8 *node = *(u8 **)nodeList;
    while (node != NULL) {
        if (*(u16 *)node == nodeId) {
            *(u32 *)(node + TIME_MAP_NODE_DISCOVERED) = 1;
            return;
        }
        node = *(u8 **)(node + TIME_MAP_NODE_NEXT);
    }
}

/* Assign the owning map node ID to the requested time-map destination. */
void func_020a6c74(void *nodeList, u16 nodeId, u16 ownerId) {
    u8 *node = *(u8 **)nodeList;
    while (node != NULL) {
        if (*(u16 *)node == nodeId) {
            *(u16 *)(node + TIME_MAP_NODE_OWNER) = ownerId;
            return;
        }
        node = *(u8 **)(node + TIME_MAP_NODE_NEXT);
    }
}

/* Find a world-map route by its identifier in the active route list. */
void *func_020a6ca0(u16 routeId) {
    u8 *route = *(u8 **)(data_021600e4 + WORLD_MAP_ROUTE_LIST);
    while (route != NULL) {
        if (*(u16 *)route == routeId) {
            return route;
        }
        route = *(u8 **)(route + WORLD_ROUTE_NEXT);
    }
    return NULL;
}

/* Apply saved time-map flags and mark destination nodes as known or new. */
void func_020a6cdc(void *nodeList) {
    u8 *node = *(u8 **)nodeList;
    while (node != NULL) {
        u16 nodeId = *(u16 *)node;
        if (nodeId >= TIME_MAP_NODE_FIRST_ID && nodeId <= TIME_MAP_NODE_LAST_ID) {
            if (func_020bdba0((u16)(nodeId + MAP_NODE_TIME_FLAG_BASE)) == 1) {
                *(u32 *)(node + TIME_MAP_NODE_ENABLED) = 1;
            }
            if (*(u32 *)(node + TIME_MAP_NODE_ENABLED) != 0) {
                *(u8 *)(node + TIME_MAP_NODE_FLAGS) |= MAP_NODE_KNOWN;
            } else {
                *(u32 *)(node + TIME_MAP_NODE_ENABLED) = 1;
                *(u8 *)(node + TIME_MAP_NODE_FLAGS) |= MAP_NODE_NEW;
            }
        }
        node = *(u8 **)(node + TIME_MAP_NODE_NEXT);
    }
}

s32 func_020a6d54(u8 *sprite) {
    /* Test whether the active screen touch lies inside the sprite bounds. */
    s32 left, right, top, bottom;
    s16 touchX, touchY;
    if (sprite == NULL) {
        return 0;
    }
    if (data_02162908[FIELD_TOUCH_VALID] == 0) {
        return 0;
    }
    left = *(u32 *)(sprite + UI_SPRITE_OFFSET_X) + *(u32 *)(sprite + UI_SPRITE_X);
    right = left + *(s16 *)(sprite + UI_SPRITE_WIDTH);
    top = *(u32 *)(sprite + UI_SPRITE_OFFSET_Y) + *(u32 *)(sprite + UI_SPRITE_Y);
    bottom = top + *(s16 *)(sprite + UI_SPRITE_HEIGHT);
    touchX = data_02162908[FIELD_TOUCH_X];
    touchY = data_02162908[FIELD_TOUCH_Y];
    if (touchX >= left && touchX <= right && touchY >= top && touchY <= bottom) {
        return 1;
    }
    return 0;
}

s32 func_020a6dd8(u32 operation, u32 actionMask) {
    /* Update UI action flags or test whether any requested action is active. */
    u8 *ui = data_021600e4;
    switch (operation) {
    case UI_ACTION_FLAGS_RESET:
        *(u32 *)(ui + UI_ACTION_FLAGS_OFFSET) = 0;
        break;
    case UI_ACTION_FLAGS_SET:
        *(u32 *)(ui + UI_ACTION_FLAGS_OFFSET) |= actionMask;
        break;
    case UI_ACTION_FLAGS_CLEAR:
        *(u32 *)(ui + UI_ACTION_FLAGS_OFFSET) &= ~actionMask;
        break;
    case UI_ACTION_FLAGS_TEST:
        if (*(u32 *)(ui + UI_ACTION_FLAGS_OFFSET) & actionMask) {
            return 1;
        }
        break;
    }
    return 0;
}

/* Allocate a zeroed sprite at unit scale and append it to the sprite list. */
void *func_020a6e50(void *spriteList) {
    u8 *sprite = func_0210c594(0x3c, data_02155c3c);
    *(u32 *)(sprite + UI_SPRITE_SCALE_X) = 0x1000;
    *(u32 *)(sprite + UI_SPRITE_SCALE_Y) = 0x1000;
    func_021167f0(spriteList, sprite);
    return sprite;
}

/* Unlink and free every object in the list, leaving its header empty. */
void func_020a6e90(void **list) {
    void *object;
    while ((object = *list) != NULL) {
        linked_list_remove(list, object);
        if (object != NULL) {
            func_0210c5dc(object);
        }
    }
}

#pragma optimization_level 3
void func_020a6ed0(s32 mode)
{
  /* Create the background grid or overlays, or update the grid's zoomed positions. */
  u8 *gridState = data_021600e4;
  s32 zero = 0;
  switch (mode)
  {
    case UI_GRID_CREATE:
    {
      s16 y;
      s16 x;
      for (y = 0; y < UI_GRID_ROWS; y++)
      {
        for (x = 0; x < UI_GRID_COLUMNS; x++)
        {
          u8 *sprite = func_020a6e50(gridState + UI_GRID_BACKGROUND_LIST);
          *((s32 *) (sprite + UI_SPRITE_X)) = x << 5;
          *((s32 *) (sprite + UI_SPRITE_Y)) = y << 5;
          *((s32 *) (sprite + UI_SPRITE_Z)) = -20;
          *((s16 *) (sprite + UI_SPRITE_TEXTURE)) = 5;
          *((s16 *) (sprite + UI_SPRITE_ID)) = x + ((y << 3) + 1);
          *((s16 *) (sprite + UI_SPRITE_COLUMN)) = x;
          *((s16 *) (sprite + UI_SPRITE_ROW)) = y;
          *((s16 *) (sprite + UI_SPRITE_SOURCE_X)) = zero;
          *((s16 *) (sprite + UI_SPRITE_SOURCE_Y)) = zero;
          *((s16 *) (sprite + UI_SPRITE_WIDTH)) = 64;
          *((s16 *) (sprite + UI_SPRITE_HEIGHT)) = 64;
          *((u16 *) (sprite + UI_SPRITE_FLAGS)) |= 1;
        }

      }

      break;
    }

    case UI_GRID_UPDATE:
    {
      u8 *sprite = *((u8 **) (gridState + UI_GRID_BACKGROUND_LIST));
      while (sprite)
      {
        s32 scale = *((s32 *) (gridState + UI_GRID_ZOOM));
        s32 x = (((*((s16 *) (sprite + UI_SPRITE_COLUMN))) << 5) * scale) / 1536;
        s32 y = (((*((s16 *) (sprite + UI_SPRITE_ROW))) << 5) * scale) / 1536;
        *((s32 *) (sprite + UI_SPRITE_SCALE_X)) = (scale << 11) / 1536;
        *((s32 *) (sprite + UI_SPRITE_SCALE_Y)) = ((*((s32 *) (gridState + UI_GRID_ZOOM))) << 11) / 1536;
        *((s32 *) sprite) = (*((s32 *) (gridState + UI_GRID_ORIGIN_X))) + (x - 100);
        *((s32 *) (sprite + UI_SPRITE_Y)) = (*((s32 *) (gridState + UI_GRID_ORIGIN_Y))) + (y - 48);
        sprite = *((u8 **) (sprite + UI_SPRITE_NEXT));
      }

      break;
    }

    case UI_GRID_CREATE_OVERLAY:
    {
      UiGridOverlayLayout table = data_021435cc;
      s16 overlayIndex;
      for (overlayIndex = 0; overlayIndex < UI_GRID_ROWS; overlayIndex++)
      {
        s16 offset;
        u8 *sprite;
        s16 *layoutRecord;
        if ((((overlayIndex == 2) || (overlayIndex == 3)) || (overlayIndex == 6)) && (!((*((u32 *) (data_02160200 + 0x18))) & 1)))
        {
          continue;
        }
        offset = overlayIndex * 9;
        sprite = func_020a6e50(gridState + UI_GRID_OVERLAY_LIST);
        layoutRecord = table.v + offset;
        *((s16 *) (sprite + UI_SPRITE_SOURCE_X)) = (table.v + offset)[0];
        *((s16 *) (sprite + UI_SPRITE_SOURCE_Y)) = (table.v + offset)[1];
        *((s16 *) (sprite + UI_SPRITE_WIDTH)) = (table.v + offset)[2];
        *((s16 *) (sprite + UI_SPRITE_HEIGHT)) = (table.v + offset)[3];
        *((s32 *) (sprite + UI_SPRITE_X)) = zero;
        *((s32 *) (sprite + UI_SPRITE_Y)) = zero;
        *((s32 *) (sprite + UI_SPRITE_Z)) = zero;
        *((s32 *) (sprite + UI_SPRITE_OFFSET_X)) = layoutRecord[4];
        *((s32 *) (sprite + UI_SPRITE_OFFSET_Y)) = (table.v + offset)[5];
        *((s32 *) (sprite + UI_SPRITE_OFFSET_Z)) = (table.v + offset)[6];
        *((s16 *) (sprite + UI_SPRITE_TEXTURE)) = (table.v + offset)[7];
        *((s16 *) (sprite + UI_SPRITE_ID)) = (table.v + offset)[8];
        if ((*((volatile u16 *) (sprite + UI_SPRITE_ID))) == 105)
        {
          *((s32 *) (sprite + UI_SPRITE_SCALE_X)) = 0x5e66;
        }
      }

      break;
    }

  }

}
#pragma optimization_level reset
/* Find an overlay sprite by ID in the map grid's overlay list. */
void *func_020a7154(u16 spriteId) {
    u8 *sprite = *(u8 **)(data_021600e4 + UI_GRID_OVERLAY_LIST);
    while (sprite != NULL) {
        if (*(u16 *)(sprite + UI_SPRITE_ID) == spriteId) {
            return sprite;
        }
        sprite = *(u8 **)(sprite + UI_SPRITE_NEXT);
    }
    return NULL;
}

void func_020a7194(u8 **spriteList) {
    /* Draw scaled square sprites whose bounds lie within the expanded viewport. */
    TexturedQuadCommand quad = data_021435a4;
    u8 *sprite;
    *(volatile u32 *)0x040004a4 = 0x1f0080;
    *(volatile u32 *)0x04000480 = 0x7fff;
    sprite = *spriteList;
    while (sprite) {
        s16 x, y, size;
        if (*(u16 *)(sprite + UI_SPRITE_FLAGS) & 1)
            func_020a3c54(*(u16 *)(sprite + UI_SPRITE_TEXTURE));
        else
            func_020a3bbc(*(u16 *)(sprite + UI_SPRITE_TEXTURE));
        quad.data[QUAD_SOURCE_X] = *(s16 *)(sprite + UI_SPRITE_SOURCE_X);
        quad.data[QUAD_SOURCE_Y] = *(s16 *)(sprite + UI_SPRITE_SOURCE_Y);
        quad.data[QUAD_SOURCE_WIDTH] = *(s16 *)(sprite + UI_SPRITE_WIDTH);
        quad.data[QUAD_SOURCE_HEIGHT] = *(s16 *)(sprite + UI_SPRITE_HEIGHT);
        x = *(s32 *)sprite;
        y = *(s32 *)(sprite + UI_SPRITE_Y);
        quad.data[QUAD_X] = x;
        quad.data[QUAD_Y] = y;
        quad.data[QUAD_Z] = *(s32 *)(sprite + UI_SPRITE_Z);
        size = (*(s32 *)(sprite + UI_SPRITE_SCALE_X) * UI_SQUARE_SPRITE_SIZE) >> 12;
        quad.data[QUAD_WIDTH] = size;
        quad.data[QUAD_HEIGHT] = size;
        if (x > -UI_SQUARE_SPRITE_CULL_MARGIN && x + size < UI_SQUARE_SPRITE_CULL_RIGHT && y > -UI_SQUARE_SPRITE_CULL_MARGIN && y + size < UI_SQUARE_SPRITE_CULL_BOTTOM)
            func_021098ac(&quad);
        sprite = *(u8 **)(sprite + UI_SPRITE_NEXT);
    }
}

/* Draw each textured quad with its position offsets and fixed-point scale. */
void func_020a72b8(u8 **list) {
Unk_020a7194 quad=data_021435b8;
u8 *entry;
*(volatile u32 *)0x040004a4=0x1f0080;
*(volatile u32 *)0x04000480=0x7fff;
entry=*list;
while(entry){
s32 yAdjustment=0, textureId=*(u16 *)(entry+0x20);
if(*(u16 *)(entry+0x30)&2){yAdjustment=1;textureId++;}
if(*(u16 *)(entry+0x30)&1)func_020a3c54(textureId);else func_020a3bbc(textureId);
quad.data[UI_QUAD_SOURCE_X]=*(s16 *)(entry+0x28);quad.data[UI_QUAD_SOURCE_Y]=*(s16 *)(entry+0x2a);quad.data[UI_QUAD_WIDTH]=*(s16 *)(entry+0x2c);quad.data[UI_QUAD_HEIGHT]=*(s16 *)(entry+0x2e);
quad.data[UI_QUAD_X]=*(s32 *)entry+*(s32 *)(entry+0xc);
quad.data[UI_QUAD_Y]=yAdjustment+(*(s32 *)(entry+4)+*(s32 *)(entry+0x10));
quad.data[UI_QUAD_Z]=*(s32 *)(entry+8)+*(s32 *)(entry+0x14);
{ s32 scaledHeight=(*(s16 *)(entry+0x2e)* *(s32 *)(entry+0x1c))>>12;
s32 scaledWidth=(*(s16 *)(entry+0x2c)* *(s32 *)(entry+0x18))>>12;
quad.data[UI_QUAD_TEXTURE_WIDTH]=scaledWidth;quad.data[UI_QUAD_TEXTURE_HEIGHT]=scaledHeight; }
func_021098ac(&quad);
entry=*(u8 **)(entry+0x38);
}
}

extern void func_020a745c(void);
extern s32 func_020a2c5c(s32, s32, s32, s32, s32);
s32 func_020a73e8(s32 resourceId) {
    /* Load sub-screen background 0, falling back to resource 99 if loading fails. */
    s32 screenBase = 1;
    s32 characterBase = 0;
    s32 backgroundId = 4;
    s32 loadFlags = BACKGROUND_LOAD_SCREEN | BACKGROUND_LOAD_CHARACTER | BACKGROUND_LOAD_PALETTE;
    func_020a745c();
    if (func_020a2c5c(backgroundId, characterBase, screenBase, resourceId, loadFlags) == 0) {
        if (func_020a2c5c(backgroundId, characterBase, screenBase, 0x63, loadFlags) == 0) {
            return 0;
        }
    }
    return 1;
}

void func_020a745c(void) {
}

/* Allocate a cleared UI list node and its owned sprite entry. */
void *func_020a7460(void) {
    u8 *spriteNode = func_0210c594(UI_SPRITE_NODE_SIZE, data_02155c3c);
    *(void **)(spriteNode + UI_SPRITE_NODE_SPRITE) = func_0210c594(SPRITE_ENTRY_SIZE, data_02155c3c);
    return spriteNode;
}

/* Unlink and free every object in the list, leaving its header empty. */
void func_020a7494(void **list) {
    void *object;
    while ((object = *list) != NULL) {
        linked_list_remove(list, object);
        if (object != NULL) {
            func_0210c5dc(object);
        }
    }
}

/* Load the world-map sea character and palette resources, then free their temporary list nodes. */
void func_020a74d4(void) {
    void *characterResources[3], *paletteResources[3];
    void *resource;
    s32 linkOffset = FIELD_SUBSCREEN_RESOURCE_LINK;
    func_021167ac(characterResources, linkOffset);
    func_021167ac(paletteResources, linkOffset);
    func_020f2524(data_0214ffc4, data_0214ffe4, 2, characterResources, paletteResources);
    while ((resource = characterResources[0]) != NULL) {
        linked_list_remove(characterResources, resource);
        if (resource != NULL) func_0210c5dc(resource);
    }
    while ((resource = paletteResources[0]) != NULL) {
        linked_list_remove(paletteResources, resource);
        if (resource != NULL) func_0210c5dc(resource);
    }
}

