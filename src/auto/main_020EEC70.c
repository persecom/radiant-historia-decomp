/* 8 functions from 0x020EE098 to 0x020EEEA4 (main), found by ds-decomp. */
#include "common.h"

extern u8 *data_02160aec;
extern u32 data_02155c3c;
extern char data_02151cd0[];
extern u8 *data_02160204;
extern void func_020eec70(void);
extern void *func_0210c594(u32, u32);
extern void func_021091b4(void);
extern void func_0210ca6c(u32, u32);
extern void *func_021092d8(char *);
extern s32 func_02092ab0(void *, s32);
extern s32 func_02092994(void *, s32);
extern void func_021093b0(void *);
extern void func_020e95ec(void *);
extern void func_020e965c(u8 *, u8 *);
extern char *func_0210eb98(const char *, ...);
extern void *func_02109b14(const char *, s32);
extern char data_02151ce0[], data_02151cf4[];
extern void func_021167ac(void *, s32);
extern void func_020eedc8(void);
extern void func_020eedcc(void);
extern void func_02009150(void *, void *);
extern u8 data_02151c8c[20];
extern void func_0210eb80(u8 *);
extern void linked_list_remove(u8 *, u8 *);
extern void func_0210c5dc(u8 *);
extern void func_020e9620(u8 *);
extern void func_020eed30(s32);
extern void func_020f1e2c(void);
extern void func_0210dae0(u8 *);
extern void func_0210db10(u8 *);
extern void func_020eeea4(void);
extern char data_02151ca0[];
extern char data_02151ca4[];
extern char data_02151cb8[];
extern char data_02151ccc[];
extern s32 func_0210cc54(const char *);
extern s32 func_0210cd90(s32);
extern void *func_0210c518(u32, void *);
extern void func_02008e68(s32, void *, s32);
extern void func_02005e80(char *, const char *, ...);
extern s32 func_0210e7f0(char *, void *);
extern s32 func_0210e848(char *, void *);
extern void func_021167f0(void *, void *);

u8 *func_020ee52c(s32 arg0);
#pragma push
#pragma optimization_level 3
#pragma opt_loop_invariants off

#pragma pop

extern void func_0210c094(void *, void *, void *, void *);

extern s32 func_020ee098(void);
#pragma push
#pragma opt_lifetimes off

#pragma push
#pragma opt_lifetimes off

#pragma pop

void func_020eec70(void)
{
  u8 **terrainState = &data_02160aec;
  /* Release terrain resource nodes and callbacks, then shut down field resources. */
  if ((*terrainState) != NULL)
  {
    if ((*((u16 *) ((*terrainState) + FIELD_TERRAIN_LOADED))) != 0)
    {
      u8 *resourceNode;
      func_0210eb80((*terrainState) + FIELD_TERRAIN_RESOURCE);
      resourceNode = *((u8 **) (*terrainState));
      while (resourceNode != NULL)
      {
        linked_list_remove(*terrainState, resourceNode);
        func_0210eb80(resourceNode + FIELD_TERRAIN_NODE_RESOURCE);
        if (resourceNode != NULL)
        {
          func_0210c5dc(resourceNode);
        }
        resourceNode = *((u8 **) (*terrainState));
      }

      func_0210eb80((*terrainState) + FIELD_TERRAIN_RESOURCE);
      func_020e9620(((*(&data_02160aec)) + FIELD_TERRAIN_RESOURCE) + FIELD_TERRAIN_RESOURCE_CALLBACK);
      func_020eed30(0);
    }
    if (data_02160aec != NULL)
    {
      func_0210c5dc(data_02160aec);
      data_02160aec = NULL;
    }
  }
  func_020f1e2c();
}

#pragma opt_propagation off
/* Register or remove the loaded terrain's draw callback. */
void func_020eed30(s32 enabled) {
    if (data_02160aec == NULL || *(u16 *)(data_02160aec + FIELD_TERRAIN_LOADED) == 0) {
        return;
    }
    if (enabled != 0) {
        if (*(void **)data_02151c8c == NULL) {
            *(void **)data_02151c8c = func_020eeea4;
            func_0210dae0(data_02151c8c + FIELD_TERRAIN_DRAW_TASK_LINK);
            *(u32 *)(data_02160aec + FIELD_TERRAIN_DRAW_REGISTERED) = 1;
        }
    } else {
        if (*(void **)data_02151c8c != NULL) {
            func_0210db10(data_02151c8c + FIELD_TERRAIN_DRAW_TASK_LINK);
            *(void **)data_02151c8c = NULL;
            *(u32 *)(data_02160aec + FIELD_TERRAIN_DRAW_REGISTERED) = 0;
        }
    }
}
#pragma opt_propagation on
void func_020eedc8(void) {
}

/* Find the inclusive grid bounds of nonzero terrain cells. */
void func_020eedcc(void) {
    u8 *terrain = data_02160aec;
    s32 minX = *(s16 *)(terrain + FIELD_TERRAIN_ROW_STRIDE);
    s32 maxX = 0;
    s32 minZ = *(s16 *)(terrain + FIELD_TERRAIN_ROW_COUNT);
    s32 maxZ = 0;
    s32 column;
    s32 row;
    u8 *cell = terrain + FIELD_TERRAIN_CELLS;
    s32 columnCount;
    row = 0;
    if (minZ > 0) {
        columnCount = minX;
        do {
            for (column = 0; column < columnCount; column++) {
                if (*cell != 0) {
                    if (minX > column) minX = column;
                    if (maxX < column) maxX = column;
                    if (minZ > row) minZ = row;
                    if (maxZ < row) maxZ = row;
                }
                cell += FIELD_TERRAIN_CELL_SIZE;
            }
            row++;
        } while (row < *(volatile s16 *)(terrain + FIELD_TERRAIN_ROW_COUNT));
    }
    *(s32 *)(data_02160aec + FIELD_TERRAIN_MIN_X) = minX;
    *(s32 *)(data_02160aec + FIELD_TERRAIN_MAX_X) = maxX;
    *(s32 *)(data_02160aec + FIELD_TERRAIN_MIN_Z) = minZ;
    *(s32 *)(data_02160aec + FIELD_TERRAIN_MAX_Z) = maxZ;
}

