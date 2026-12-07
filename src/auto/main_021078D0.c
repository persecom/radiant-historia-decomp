/* 38 functions from 0x021078D0 to 0x021088CC (main), found by ds-decomp. */
#include "common.h"
extern u8 data_021612c8[152], data_02161150[72], data_02161360[1024], data_02161760[3072];
void func_02117e80(void);
void func_021077f0(void *, s32);
void func_02117a48(s32);
void func_0211ad90(void *);
void func_0210d07c(void);
void func_02125424(void *, s32);
void func_0211a698(void *, s32, void (*)(void));

extern void func_021190bc(void *, void *);
extern void func_021190d4(void *, void *);
extern s32 func_021083d8(void *, u32, u32, u32, u32);
extern void *func_02117630(void *, s32);
extern void *func_0210c518(u32, u32);
extern void func_02008e68(s32, void *, u32);
extern void func_021086f8(void);
extern void func_02119000(void *, void *, void *);
extern void func_02108680(void *, s32, s32);
extern u32 data_02155c3c;
extern void *func_0210c594(u32, u32);
extern void func_0210c5dc(void *);
extern u32 data_02162860;
extern s16 gSinCosTable[];

static inline s16 FX_SinIdx(s32 idx) {
    return gSinCosTable[(idx >> 4) * 2];
}

static inline s16 FX_CosIdx(s32 idx) {
    return gSinCosTable[(idx >> 4) * 2 + 1];
}

static inline s32 FX_Mul12(s32 a, s32 b) {
    return (s32)(((s64)a * b + 0x800) >> 12);
}

extern void func_02107d84(u32, u32, u32, u32);
extern void func_02107e4c(void *);
extern void func_02002128(void *, void *, void *);
extern void func_02002274(void *, void *);
extern u32 data_02155984;
extern void func_02008f74(void *, s32, u32);
extern void func_02107cf4(void);
extern u8 data_0215599c[];
extern u8 data_02155988[];
extern u8 data_0216242c[];
extern u8 data_02162360[];
extern void func_0210dae0(void *);
extern void func_0210db40(void *);

extern void func_021254a8(void);
extern u8 data_02161088[28];
extern void func_02118178(void *, s32);
extern u8 data_021610a4[28];
extern void func_0211809c(void *, s32, s32);
extern void func_02119d48(void *);
extern void func_02119c80(void *);
extern void func_02119d38(void *, void *);
extern void func_02107860(void);
/* Initialize a full-screen render surface with custom visibility testing and attach its renderer. */
void func_021078d0(void *renderer, void *surface) {
    u32 screenHeight = SCREEN_HEIGHT_FX;
    func_02119d48(surface);
    *(u32 *)((u8 *)surface + SCREEN_SURFACE_X) = 0;
    *(u32 *)((u8 *)surface + SCREEN_SURFACE_Y) = 0;
    *(u32 *)((u8 *)surface + SCREEN_SURFACE_WIDTH) = SCREEN_WIDTH_FX;
    *(u32 *)((u8 *)surface + SCREEN_SURFACE_HEIGHT) = screenHeight;
    *(u32 *)((u8 *)surface + SCREEN_SURFACE_OAM_CALLBACK) = 0;
    *(u32 *)((u8 *)surface + SCREEN_SURFACE_AFFINE_CALLBACK) = 0;
    *(void **)((u8 *)surface + SCREEN_SURFACE_VISIBILITY_CALLBACK) = func_02107860;
    *(u32 *)((u8 *)surface + SCREEN_SURFACE_TARGET) = 0;
    func_02119c80(renderer);
    func_02119d38(renderer, surface);
    *(u32 *)((u8 *)renderer + SCREEN_RENDERER_Z) = screenHeight - 0xc1000;
}

extern u8 data_021610c0[72];
extern u8 data_02161108[72];
extern u8 data_02161230[152];
extern u8 data_02161198[152];
extern void func_02107a24(s32, s32);
extern void func_02107a64(s32);
extern void func_02107a44(s32, s32);
extern void func_02107a7c(s32);
#pragma push
#pragma opt_propagation off
/* Initialize main/sub 2D render surfaces and attach each to its renderer. */
void func_02107938(void)
{
  u8 *mainRenderer;
  u8 (*mainSurface)[SCREEN_SURFACE_SIZE];
  func_02119d48(data_021610c0);
  mainSurface = &data_021610c0;
  func_02119d48(data_02161108);
  {
    u32 mainOrigin[2] = {0, 0};
    *((u32 *) (data_021610c0 + SCREEN_SURFACE_X)) = 0;
    *((u32 *) ((*mainSurface) + SCREEN_SURFACE_WIDTH)) = SCREEN_WIDTH_FX;
    *((u32 *) ((*mainSurface) + SCREEN_SURFACE_Y)) = 0;
    *((u32 *) ((*mainSurface) + SCREEN_SURFACE_HEIGHT)) = SCREEN_HEIGHT_FX;
    *((void **) (data_021610c0 + SCREEN_SURFACE_OAM_CALLBACK)) = (void *) func_02107a24;
    *((void **) (data_021610c0 + SCREEN_SURFACE_AFFINE_CALLBACK)) = (void *) func_02107a64;
    *((u32 *) (data_02161108 + SCREEN_SURFACE_X)) = 0;
    *((u32 *) (data_02161108 + SCREEN_SURFACE_WIDTH)) = SCREEN_WIDTH_FX;
    *((u32 *) (data_02161108 + SCREEN_SURFACE_Y)) = 0;
    *((u32 *) ((*mainSurface) + SCREEN_SURFACE_TARGET)) = SCREEN_TARGET_MAIN;
    *((u32 *) (data_02161108 + SCREEN_SURFACE_HEIGHT)) = SCREEN_HEIGHT_FX;
    mainRenderer = data_02161230;
    *((void **) (data_02161108 + SCREEN_SURFACE_OAM_CALLBACK)) = (void *) func_02107a44;
    *((void **) (data_02161108 + SCREEN_SURFACE_AFFINE_CALLBACK)) = (void *) func_02107a7c;
    {
      u32 subOrigin[2] = {0, 0};
      *((u32 *) (data_02161108 + SCREEN_SURFACE_TARGET)) = SCREEN_TARGET_SUB;
      func_02119c80(mainRenderer);
      func_02119c80(data_02161198);
      func_02119d38(mainRenderer, *mainSurface);
      func_02119d38(data_02161198, data_02161108);
      *((s32 *) (mainRenderer + SCREEN_RENDERER_Z)) = -0x1000;
    }
  }
}
#pragma pop
/* Append sprite attributes to the main display's OAM range, with an optional affine index override. */
void func_02107a24(s32 attributes, s32 affineIndex) {
    func_0211809c(data_02161088, attributes, affineIndex);
}

void func_02107a44(s32 attributes, s32 affineIndex) {
    /* Append sprite attributes to the sub-engine OAM range with the requested affine index. */
    func_0211809c(data_021610a4, attributes, affineIndex);
}

void func_02107a64(s32 arg0) {
    func_02118178(data_02161088, arg0);
}

void func_02107a7c(s32 arg0) {
    func_02118178(data_021610a4, arg0);
}

void func_02107a94(void) {
    func_021254a8();
}

void func_02107aa0(s32 *uStart, s32 *vStart, s32 *uEnd, s32 *vEnd, s32 flipX, s32 flipY) {
    /* Offset flipped texture coordinates by one texel along each flipped axis. */
    if (flipX != 0) {
        (*uStart)--;
        (*uEnd)--;
    }
    if (flipY != 0) {
        (*vStart)--;
        (*vEnd)--;
    }
}

void func_02107aec(s32 *uStart, s32 *vStart, s32 *uEnd, s32 *vEnd, s32 flipX, s32 flipY) {
    /* Offset U by one texel and also offset V when either flip is enabled. */
    (*uStart)--;
    (*uEnd)--;
    if (flipX != 0 || flipY != 0) {
        (*vStart)--;
        (*vEnd)--;
    }
}

void func_02107b38(void) {
    /* Reset render contexts and views, install callbacks, and initialize fixed-capacity pools. */
    func_02008e68(0, data_02161088, RENDER_ALLOCATION_CONTEXT_SIZE);
    func_02008e68(0, data_021610a4, RENDER_ALLOCATION_CONTEXT_SIZE);
    func_02008e68(0, data_021612c8, RENDER_VIEW_SIZE);
    func_02008e68(0, data_02161230, RENDER_VIEW_SIZE);
    func_02008e68(0, data_02161198, RENDER_VIEW_SIZE);
    func_02008e68(0, data_02161150, RENDER_VIEW_CALLBACKS_SIZE);
    func_02008e68(0, data_021610c0, RENDER_VIEW_CALLBACKS_SIZE);
    func_02008e68(0, data_02161108, RENDER_VIEW_CALLBACKS_SIZE);
    func_02117e80();
    func_021077f0(data_02161088, 0);
    func_021077f0(data_021610a4, 1);
    func_021078d0(data_021612c8, data_02161150);
    func_02107938();
    func_02117a48(RENDER_DEFAULT_PRIORITY);
    func_0211ad90((void *)func_02107aa0);
    func_0210d07c();
    func_02125424(data_02161360, RENDER_POOL_CAPACITY);
    func_0211a698(data_02161760, RENDER_POOL_CAPACITY, func_02107a94);
}

/* Initialize a camera view and its default projection while preserving the active camera. */
void func_02107c70(u8 *camera) {
    u32 previousCamera = data_02155984;
    data_02155984 = (u32)camera;
    func_02008f74(camera, 0, MENU_CAMERA_VIEW_SIZE);
    *(s32 *)(camera + CAMERA_VIEW_POSITION + 8) = CAMERA_VIEW_FIXED_ONE;
    *(s32 *)(camera + CAMERA_VIEW_UP + 4) = CAMERA_VIEW_FIXED_ONE;
    *(s32 *)(camera + CAMERA_VIEW_DEFAULT_BASIS_Z) = -CAMERA_VIEW_FIXED_ONE;
    *(s32 *)(camera + CAMERA_VIEW_FORWARD_Z) = -CAMERA_VIEW_FIXED_ONE;
    func_02107cf4();
    data_02155984 = previousCamera;
}

void func_02107cb8(u32 sinHalfFov, u32 cosHalfFov, u32 aspectRatio, u32 nearPlane, u32 farPlane) {
    /* Set the active camera's fixed-point perspective projection parameters. */
    *(u32 *)data_02155984 = sinHalfFov;
    *(u32 *)(data_02155984 + CAMERA_PROJECTION_COS_HALF_FOV) = cosHalfFov;
    *(u32 *)(data_02155984 + CAMERA_PROJECTION_ASPECT_RATIO) = aspectRatio;
    *(u32 *)(data_02155984 + CAMERA_PROJECTION_NEAR_PLANE) = nearPlane;
    *(u32 *)(data_02155984 + CAMERA_PROJECTION_FAR_PLANE) = farPlane;
}

void func_02107cf4(void) {
    /* Restore the camera's default fixed-point perspective projection. */
    func_02107cb8(CAMERA_DEFAULT_SIN_HALF_FOV, CAMERA_DEFAULT_COS_HALF_FOV, CAMERA_DEFAULT_ASPECT_RATIO, CAMERA_DEFAULT_NEAR_PLANE, CAMERA_DEFAULT_FAR_PLANE);
}

/* Queue updates for both camera views, then initialize each view. */
void func_02107d20(void) {
    func_0210dae0(data_0215599c);
    func_0210db40(data_02155988);
    func_02107c70(data_0216242c);
    func_02107c70(data_02162360);
}

void func_02107d58(u32 distance, u32 elevationAngle, u32 azimuthAngle) {
    /* Position the active camera around its target using distance and two rotation angles. */
    func_02107d84(data_02155984, distance, elevationAngle, azimuthAngle);
}
