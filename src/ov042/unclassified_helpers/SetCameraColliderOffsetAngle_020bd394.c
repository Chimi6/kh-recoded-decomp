#include "nitro/fx_types.h"

typedef struct Ov042CameraState {
    u8 pad_000[0x40];
    u32 colliderRegistrationMode;
    u32 previousColliderRegistrationMode;
    u8 pad_048[8];
    u32 modeStatus;

    fx32 frustumBounds[4];
    u8 pad_064[0xac];
    VecFx32 goalPosition;
    VecFx32 colliderOffset;
} Ov042CameraState;

extern Ov042CameraState *gCameraSceneGlobalStorage_020be5c0;

#define gOv042CameraState gCameraSceneGlobalStorage_020be5c0

void SetCameraColliderOffsetAngle_020bd394(fx32 degrees);

#define FX32_PI 0x3244

typedef struct CameraMatrix33 { VecFx32 rows[3]; } CameraMatrix33;

typedef struct CameraMatrix43 { VecFx32 rows[4]; } CameraMatrix43;

extern CameraMatrix43 NNS_G3dGlb_cameraMtx_0205a970;
extern const fx16 gSinFx12Table_0205356c[4096];
extern fx32 VEC_Mag_01ff9f28(const VecFx32 *vector);
extern void MTX_Transpose43To33_01ff913c(const CameraMatrix43 *source, CameraMatrix33 *destination);
extern fx32 FixedPointMultiply12(fx32 a, fx32 b);
extern void ScaleVecFx32InPlace_0204a5e4(VecFx32 *vector, fx32 scale);
extern void VEC_MultAdd_01ffa09c(fx32 scale, const VecFx32 *a, const VecFx32 *b, VecFx32 *result);

void SetCameraColliderOffsetAngle_020bd394(fx32 degrees)
{
    CameraMatrix33 basis;
    CameraMatrix33 camera;
    VecFx32 scaled;
    VecFx32 result;
    fx32 magnitude = VEC_Mag_01ff9f28(&gOv042CameraState->colliderOffset);
    fx64 radians;
    int index;
    fx32 cosine;
    fx32 sine;

    MTX_Transpose43To33_01ff913c(&NNS_G3dGlb_cameraMtx_0205a970, &camera);
    basis = camera;
    radians = ((fx64)degrees * FX32_PI) / (180 * 4096);
    index = (s32)(((radians * 0x10000) / (2 * FX32_PI)) & 0xffff) >> 4;
    cosine = FixedPointMultiply12(gSinFx12Table_0205356c[(1024 - index) & 4095], magnitude);
    scaled = basis.rows[0];
    ScaleVecFx32InPlace_0204a5e4(&scaled, cosine);
    gOv042CameraState->colliderOffset = scaled;
    VecFx32 *offset = &gOv042CameraState->colliderOffset;
    sine = FixedPointMultiply12(gSinFx12Table_0205356c[index], magnitude);
    VEC_MultAdd_01ffa09c(sine, &basis.rows[1], offset, &result);
    gOv042CameraState->colliderOffset = result;
}
