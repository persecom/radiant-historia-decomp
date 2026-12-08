/* 9 functions from 0x0203C998 to 0x0203D970 (main), found by ds-decomp. */
#include "common.h"
#include "camera_motion.h"

extern u8 *data_02160098[2];
extern u32 data_02155c3c;

extern void *func_0210c594(u32, u32);
extern void func_021167ac(void *, s32);
extern void linked_list_remove(void *, void *);
extern void func_0210c5dc(void *);
extern void func_020020f8(void *, void *, void *);
extern void func_020f4668(void *);

extern u8 *data_02160a74;
extern u8 *data_02160110;
extern u8 *data_02160258;
extern BOOL func_020df03c(s32);
extern void func_020a5ce4(void *);
extern void func_020df38c(s32, s32);
extern void func_020de078(void);
extern void func_020df3f4(s32, s32);
extern void func_020e25fc(s32, s32, s32);
extern void func_020e26f0(s32, s32, s32);
extern void func_020d91bc(s32);
extern void func_020da0c8(s32);
extern void func_020e86c0(s32);
extern void func_020df0c0(void);

/* Allocate cleared field camera constraints and initialize the yaw preset list once. */
void func_0203d7c0(void) {
    u8 **cameraState = data_02160098;
    if (cameraState[1] != NULL) {
        return;
    }
    cameraState[1] = func_0210c594(FIELD_CAMERA_CONSTRAINT_BYTES, data_02155c3c);
    func_021167ac(cameraState[1] + FIELD_CAMERA_CONSTRAINT_LIST, FIELD_CAMERA_YAW_PRESET_LINK_OFFSET);
}

void func_0203d800(void) {
    /* Free every camera yaw preset, then release the camera constraint state. */
    while (*(void **)(data_02160098[1] + FIELD_CAMERA_CONSTRAINT_LIST) != NULL) {
        void *yawPreset = *(void **)(data_02160098[1] + FIELD_CAMERA_CONSTRAINT_LIST);
        linked_list_remove(data_02160098[1] + FIELD_CAMERA_CONSTRAINT_LIST, yawPreset);
        if (yawPreset != NULL) {
            func_0210c5dc(yawPreset);
        }
    }
    if (data_02160098[1] != NULL) {
        func_0210c5dc(data_02160098[1]);
        data_02160098[1] = NULL;
    }
}

/* Set the field camera position, add its configured offset, and apply the view. */
void func_0203d864(u32 *position) {
    u32 *cameraPosition = (u32 *)data_02160098[1];
    u32 x = *(volatile u32 *)&position[0];
    u32 y = *(volatile u32 *)&position[1];
    u32 z;
    *(volatile u32 *)&cameraPosition[0] = x;
    z = *(volatile u32 *)&position[2];
    *(volatile u32 *)&cameraPosition[1] = y;
    *(volatile u32 *)&cameraPosition[2] = z;
    func_020020f8(data_02160098[1], data_02160098[1] + FIELD_CAMERA_CONSTRAINT_OFFSET, data_02160098[1]);
    func_020f4668(data_02160098[1]);
}

extern u16 gCameraYaw;
extern void func_02052328(void);
static inline void call_0203d864_with(u32 x, u32 y, u32 z) {
    u32 args[3];
    args[0] = x;
    args[1] = y;
    args[2] = z;
    func_0203d864(args);
}
#pragma push
#pragma opt_dead_code off
void func_0203d8a8(u32 *arg0)
{
  u16 val = *((u16 *) ((void *) data_02160098));
  u8 *node;
  if (val == 0)
  {
    goto do_call;
  }
  node = *((u8 **) (data_02160098[1] + 0x64));
  if (node == NULL)
  {
    goto found;
  }
  do
  {
    if ((*((u16 *) (node + 2))) == val)
    {
      goto found;
    }
    node = *((u8 **) (node + 8));
  }
  while (node != NULL);
  found:
  gCameraYaw = *((u16 *) node);

  do_call:
  func_02052328();

  {
    register unsigned long x;
    register unsigned long value;
    u32 *p;
    u32 args[3];
    register unsigned long zero = 0;
    value = 0xa000;
    ((u32 *) ((u8 * volatile *) data_02160098)[1])[6] = value;
    p = (p = (u32 *) ((u8 * volatile *) data_02160098)[1]);
    value = 0x20000;
    p[3] = zero;
    p = (u32 *) ((u8 * volatile *) data_02160098)[1];
    p[4] = value;
    x = arg0[0];
    p = (u32 *) ((u8 * volatile *) data_02160098)[1];
    p[5] = zero;
    value = arg0[2];
    args[0] = x;
    args[1] = zero;
    args[2] = value;
    func_0203d864(args);
    *((u16 *) (((u8 * volatile *) data_02160098)[1] + 0x60)) = zero;
  }
}
#pragma pop
s32 func_0203d960(s32 arg0) {
    return arg0 == 1;
}
