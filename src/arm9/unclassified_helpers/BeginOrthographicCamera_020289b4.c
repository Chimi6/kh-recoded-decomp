#include "nitro/types.h"
#include "nitro/fx.h"

typedef struct CameraGlobalState {
    u32 reserved00[2];
    MtxFx44 projection;
    u32 reserved48;
    MtxFx43 camera;
    u8 reserved7c[0x58];
    u32 flags;
    u8 reservedD8[0x140];
    VecFx32 position;
    VecFx32 up;
    VecFx32 target;
} CameraGlobalState;

typedef struct CameraBackup {
    VecFx32 target;
    VecFx32 position;
    VecFx32 up;
    MtxFx44 projection;
    MtxFx43 camera;
} CameraBackup;

extern CameraGlobalState NNS_G3dGlb_0205a924;
extern CameraBackup gSavedCameraState_0205fe28;
extern void BuildCameraLookAtMatrix_01ff9b70(const VecFx32 *position, const VecFx32 *up,
                        const VecFx32 *target, MtxFx43 *matrix);

int BeginOrthographicCamera_020289b4(void);

extern void MTX_OrthoW_02005f10(fx32 top, fx32 bottom, fx32 left, fx32 right,
                      fx32 nearPlane, fx32 farPlane, fx32 scaleW, MtxFx44 *matrix);

int BeginOrthographicCamera_020289b4(void)
{
    VecFx32 position;
    VecFx32 target;
    VecFx32 up;

    gSavedCameraState_0205fe28.position = NNS_G3dGlb_0205a924.position;
    gSavedCameraState_0205fe28.up = NNS_G3dGlb_0205a924.up;
    gSavedCameraState_0205fe28.target = NNS_G3dGlb_0205a924.target;
    gSavedCameraState_0205fe28.projection = NNS_G3dGlb_0205a924.projection;
    gSavedCameraState_0205fe28.camera = NNS_G3dGlb_0205a924.camera;

    MTX_OrthoW_02005f10(192 * FX32_ONE, 0, 0, 256 * FX32_ONE,
               0, 3 * FX32_ONE, 1024 * FX32_ONE, &NNS_G3dGlb_0205a924.projection);
    position.y = 0;
    position.x = 0;
    position.z = 1024 * FX32_ONE;
    up.z = 0;
    up.y = FX32_ONE;
    up.x = 0;
    target.z = 0;
    target.y = 0;
    target.x = 0;

    NNS_G3dGlb_0205a924.flags &= ~0x50;
    NNS_G3dGlb_0205a924.position = position;
    NNS_G3dGlb_0205a924.up = up;
    NNS_G3dGlb_0205a924.target = target;
    BuildCameraLookAtMatrix_01ff9b70(&position, &up, &target, &NNS_G3dGlb_0205a924.camera);
    NNS_G3dGlb_0205a924.flags &= ~0xe8;
    return 0;
}
