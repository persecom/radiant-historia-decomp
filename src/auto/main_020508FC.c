/* 5 functions from 0x020508FC to 0x02051344 (main), found by ds-decomp. */
#include "common.h"

extern s16 gSinCosTable[];
extern u8 *data_02160aec;
typedef struct {
    u32 a;
    u32 pad[2];
    u32 b;
} Pair_0205103c;

static inline s16 FX_SinIdx_02050b0c(s32 idx) {
    return gSinCosTable[(idx >> 4) * 2];
}

static inline s16 FX_CosIdx_02050b0c(s32 idx) {
    return gSinCosTable[(idx >> 4) * 2 + 1];
}

#pragma optimization_level 0
/* Find the intersection of two finite 2D segments, rejecting parallel segments. */
BOOL func_020508fc(s32 *startA, s32 *endA, s32 *startB, s32 *endB, s32 *intersection) {
    s32 startDeltaX;
    s32 directionBX;
    s32 startDeltaY;
    s32 directionAX;
    s32 directionAY;
    s32 directionBY;
    f32 determinant;

    startDeltaX = startA[0] - startB[0];
    startDeltaY = startA[1] - startB[1];
    directionAX = endA[0] - startA[0];
    directionAY = endA[1] - startA[1];
    directionBX = endB[0] - startB[0];
    directionBY = endB[1] - startB[1];
    determinant = (f32)(directionAX * directionBY - directionAY * directionBX);

    if (0.0f != determinant) {
        f32 percentA = (f32)((startDeltaY * directionBX - startDeltaX * directionBY) * 100) / determinant;
        f32 percentB = (f32)((startDeltaY * directionAX - startDeltaX * directionAY) * 100) / determinant;

        if (percentA < 0.0 || 100.0 < percentA || percentB < 0.0 || 100.0 < percentB) {
            return FALSE;
        }
        intersection[0] = (s32)((f32)startA[0] + ((f32)directionAX * percentA) / 100.0f);
        intersection[1] = (s32)((f32)startA[1] + ((f32)directionAY * percentA) / 100.0f);
        return TRUE;
    }
    return FALSE;
}
/* Probe two units along the actor heading and push it back when the probe enters blocked terrain. */
void func_02050b0c(u8 *actor, s32 headingOffset) {
    extern struct Mgr_02046e30 *gFieldMgr;
    extern u8 *data_02160aec;

    void *manager = gFieldMgr;
    s32 cellBounds[4];
    struct {
        s32 x, y, z;
    } probePosition;
    s32 startX, endX, startZ, endZ;
    s32 x, z;
    struct {
        u8 value;
    } terrainType;

    if (!data_02160aec) {
        return;
    }
    if ((*(u32 *)(actor + 0xac) & 0x1000000) != 0) {
        return;
    }

    probePosition.x = *(s32 *)(actor + 0x0);
    probePosition.y = *(s32 *)(actor + 0x4);
    probePosition.z = *(s32 *)(actor + 0x8);

    probePosition.x += -(FX_CosIdx_02050b0c((*(u16 *)(actor + 0x92) + headingOffset) % 0x10000) * 2);
    probePosition.z += FX_SinIdx_02050b0c((*(u16 *)(actor + 0x92) + headingOffset) % 0x10000) * 2;

    startX = probePosition.x / 0x10000 - 1;
    endX = startX + 2;
    startZ = probePosition.z / 0x10000 - 1;
    endZ = startZ + 2;

    if (startX < *(s32 *)(data_02160aec + FIELD_TERRAIN_MIN_X)) {
        startX = *(s32 *)(data_02160aec + FIELD_TERRAIN_MIN_X);
    }
    if (endX >= *(s32 *)(data_02160aec + FIELD_TERRAIN_MAX_X)) {
        endX = *(s32 *)(data_02160aec + FIELD_TERRAIN_MAX_X);
    }
    if (startZ < *(s32 *)(data_02160aec + FIELD_TERRAIN_MIN_Z)) {
        startZ = *(s32 *)(data_02160aec + FIELD_TERRAIN_MIN_Z);
    }
    if (endZ >= *(s32 *)(data_02160aec + FIELD_TERRAIN_MAX_Z)) {
        endZ = *(s32 *)(data_02160aec + FIELD_TERRAIN_MAX_Z);
    }

    for (z = endZ; z >= startZ; z--) {
        for (x = endX; x >= startX; x--) {
            terrainType.value = *(data_02160aec + FIELD_TERRAIN_CELLS + (x + z * *(s16 *)(data_02160aec + FIELD_TERRAIN_ROW_STRIDE)) * 0xc);
            cellBounds[0] = x << 16;
            cellBounds[2] = (x << 16) + 0x10000;
            cellBounds[1] = z << 16;
            cellBounds[3] = (z << 16) + 0x10000;
            if (cellBounds[0] <= probePosition.x && probePosition.x <= cellBounds[2] && cellBounds[1] <= probePosition.z && probePosition.z <= cellBounds[3]) {
                switch (terrainType.value) {
                case 1:
                case 6:
                case 7:
                    *(s32 *)(actor + 0x0) -= -(FX_CosIdx_02050b0c((*(u16 *)(actor + 0x92) + headingOffset) % 0x10000) * 2);
                    *(s32 *)(actor + 0x8) -= FX_SinIdx_02050b0c((*(u16 *)(actor + 0x92) + headingOffset) % 0x10000) * 2;
                    return;
                }
            }
        }
    }
}
#pragma optimization_level 0
/* Project a point onto the segment and offset it toward its original side. */
BOOL func_02050e2c(s32* point, s32* segmentStart, s32* segmentEnd)
{
    extern s32 func_02002404(s32, s32);
    extern s32 _s32_div_f(s32, s32);
    extern s16 gSinCosTable[];

    SegmentProjectionWork projection;

    s32 percent;
    s32 angle;
    s32 normalX;
    s32 normalY;

    projection.direction[0] = segmentEnd[0] - segmentStart[0];
    projection.direction[1] = segmentEnd[1] - segmentStart[1];
    projection.relative[0] = point[0] - segmentStart[0];
    projection.relative[1] = point[1] - segmentStart[1];

    percent = _s32_div_f(
        (projection.direction[0] * projection.relative[0] + projection.direction[1] * projection.relative[1]) * 100,
        projection.direction[0] * projection.direction[0] + projection.direction[1] * projection.direction[1]);

    if ((f64)percent < 0.0 || (f64)percent > 100.0) {
        return FALSE;
    }

    projection.scaled[0] = (projection.direction[0] * percent) / 100;
    projection.scaled[1] = (projection.direction[1] * percent) / 100;
    projection.projected[0] = segmentStart[0] + projection.scaled[0];
    projection.projected[1] = segmentStart[1] + projection.scaled[1];

    angle = func_02002404(projection.direction[0], projection.direction[1]);
    normalX = ((s16*)gSinCosTable)[(((angle + 0x8000) % 0x10000) >> 4) * 2 + 1] >> 12;
    normalY = ((s16*)gSinCosTable)[(((angle + 0x8000) % 0x10000) >> 4) * 2] >> 12;
    projection.cross = projection.direction[0] * projection.relative[1] - projection.direction[1] * projection.relative[0];

    if (projection.cross < 0) {
        point[0] = projection.projected[0] + normalX;
        point[1] = projection.projected[1] - normalY;
    } else {
        point[0] = projection.projected[0] - normalX;
        point[1] = projection.projected[1] + normalY;
    }
    return TRUE;
}

#pragma optimization_level 4
static inline void Step_020510e8(s32 *p,s32 dx,s32 dz) {
s32 z=p[5]+dz; s32 y=p[1]; s32 x=p[3]+dx;
p[57]=y;p[58]=z;p[56]=x;
}
/* Restore the actor's previous horizontal position when it enters a blocking terrain cell. */
BOOL func_0205103c(u8 *actor)
{
  u8 *terrain = data_02160aec;
  u8 cellType;
  if (terrain == NULL)
  {
    return FALSE;
  }
  if ((*((u32 *) (actor + 0xac))) & 0x1000000)
  {
    return FALSE;
  }
  cellType = *((terrain + FIELD_TERRAIN_CELLS) + (((((*((s32 *) (actor + 8))) / 0x10000) * (*((s16 *) (terrain + FIELD_TERRAIN_ROW_STRIDE)))) + ((*((s32 *) actor)) / 0x10000)) * FIELD_TERRAIN_CELL_SIZE));
  switch (cellType)
  {
    case 1:
    case 6:
    case 7:
    case 26:
    {
      u32 previousX = *((u32 *) (actor + 0xc));
      u32 previousZ = *((u32 *) (actor + 0x14));
      *((u32 *) (actor + 0)) = previousX;
      *((u32 *) (actor + 0)) = previousX;
      *((u32 *) (actor + 8)) = previousZ;
      return TRUE;
    }
    default:
      return FALSE;
  }
}

extern s32 func_020ef4c8(void *);
#pragma optimization_level 3
void func_020510e8(s32 *actor){
/* Resolve ground height, try axis-only movement, then redirect around diagonal terrain corners. */
s32 negativeStep=FIELD_GROUND_CORNER_STEP; s32 positiveStep=negativeStep; s32 groundHeight,heightDifference; s32 groundFound=0; s32 retry; u8 attempts=0;
negativeStep=-negativeStep;
do {
retry=0;
groundHeight=func_020ef4c8(actor+FIELD_GROUND_TRIAL_X); heightDifference=(actor[FIELD_GROUND_HEIGHT]-groundHeight)>>12; if(heightDifference<0)heightDifference=-heightDifference;
if(heightDifference<=FIELD_GROUND_MAX_STEP_HEIGHT){groundFound=1;goto check;}
{
actor[FIELD_GROUND_TRIAL_X]=actor[FIELD_GROUND_SAVED_TRIAL_X];
groundHeight=func_020ef4c8(actor+FIELD_GROUND_TRIAL_X); heightDifference=(actor[FIELD_GROUND_HEIGHT]-groundHeight)>>12;if(heightDifference<0)heightDifference=-heightDifference;
if(heightDifference<=FIELD_GROUND_MAX_STEP_HEIGHT){actor[FIELD_GROUND_STEP_X]=0;groundFound=1;goto check;}
{
actor[FIELD_GROUND_TRIAL_Z]=actor[FIELD_GROUND_SAVED_TRIAL_Z];actor[FIELD_GROUND_TRIAL_X]+=actor[FIELD_GROUND_STEP_X];
groundHeight=func_020ef4c8(actor+FIELD_GROUND_TRIAL_X);heightDifference=(actor[FIELD_GROUND_HEIGHT]-groundHeight)>>12;if(heightDifference<0)heightDifference=-heightDifference;
if(heightDifference<=FIELD_GROUND_MAX_STEP_HEIGHT){actor[FIELD_GROUND_STEP_Z]=0;groundFound=1;goto check;}
{
u32 terrainType;u8 *terrain;
{s32 z=actor[FIELD_GROUND_BASE_Z];s32 x=actor[FIELD_GROUND_BASE_X];actor[FIELD_GROUND_Z]=z;actor[FIELD_GROUND_X]=x;}groundHeight=func_020ef4c8(actor+FIELD_GROUND_BASE_X);
terrain=data_02160aec;
if(terrain){u8 *cell=*(u8 **)(terrain+FIELD_GROUND_LAST_CELL);if(cell)terrainType=cell[2];else terrainType=0;}else terrainType=0;
if(terrainType==5){s32 z; s32 y;retry=1;z=actor[FIELD_GROUND_BASE_Z];y=actor[FIELD_GROUND_Y];actor[FIELD_GROUND_STEP_Z]=positiveStep;actor[FIELD_GROUND_STEP_X]=negativeStep;actor[FIELD_GROUND_TRIAL_Y]=y;actor[FIELD_GROUND_TRIAL_Z]=z+actor[FIELD_GROUND_STEP_Z];actor[FIELD_GROUND_TRIAL_X]=actor[FIELD_GROUND_BASE_X]+actor[FIELD_GROUND_STEP_X];}
else if(terrainType==8){actor[FIELD_GROUND_STEP_X]=positiveStep;actor[FIELD_GROUND_STEP_Z]=positiveStep;retry=1;{s32 z=actor[FIELD_GROUND_BASE_Z]+actor[FIELD_GROUND_STEP_Z];s32 y=actor[FIELD_GROUND_Y];actor[FIELD_GROUND_TRIAL_Y]=y;actor[FIELD_GROUND_TRIAL_Z]=z;}actor[FIELD_GROUND_TRIAL_X]=actor[FIELD_GROUND_BASE_X]+actor[FIELD_GROUND_STEP_X];}
else if(terrainType==6){actor[FIELD_GROUND_STEP_X]=negativeStep;actor[FIELD_GROUND_STEP_Z]=negativeStep;retry=1;{s32 z=actor[FIELD_GROUND_BASE_Z]+actor[FIELD_GROUND_STEP_Z];s32 y=actor[FIELD_GROUND_Y];actor[FIELD_GROUND_TRIAL_Y]=y;actor[FIELD_GROUND_TRIAL_Z]=z;}actor[FIELD_GROUND_TRIAL_X]=actor[FIELD_GROUND_BASE_X]+actor[FIELD_GROUND_STEP_X];}
else if(terrainType==7){actor[FIELD_GROUND_TRIAL_Y]=actor[FIELD_GROUND_Y];actor[FIELD_GROUND_STEP_X]=positiveStep;actor[FIELD_GROUND_STEP_Z]=negativeStep;retry=1;actor[FIELD_GROUND_TRIAL_Z]=actor[FIELD_GROUND_BASE_Z]+actor[FIELD_GROUND_STEP_Z];actor[FIELD_GROUND_TRIAL_X]=actor[FIELD_GROUND_BASE_X]+actor[FIELD_GROUND_STEP_X];}
else retry=0;
attempts++;if(attempts>=2)retry=0;
}
}
}
check:;
}while(retry);
if(groundFound){
u8 *terrain;actor[FIELD_GROUND_Y]=groundHeight;actor[FIELD_GROUND_HEIGHT]=groundHeight;terrain=data_02160aec;
if(terrain){u8 *cell=*(u8 **)(terrain+FIELD_GROUND_LAST_CELL);if(cell)actor[FIELD_GROUND_CELL_HEIGHT]=cell[3];else actor[FIELD_GROUND_CELL_HEIGHT]=0;}else actor[FIELD_GROUND_CELL_HEIGHT]=0;
actor[FIELD_GROUND_X]=actor[FIELD_GROUND_BASE_X]+actor[FIELD_GROUND_STEP_X];actor[FIELD_GROUND_Z]=actor[FIELD_GROUND_BASE_Z]+actor[FIELD_GROUND_STEP_Z];
}
}
#pragma optimization_level 4
