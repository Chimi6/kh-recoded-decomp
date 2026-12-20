#include "nitro/types.h"
#include "nitro/fx.h"

extern void BuildCameraLookAtMatrix_01ff9b70(const VecFx32 *position, const VecFx32 *up,
                        const VecFx32 *target, MtxFx43 *matrix);

typedef struct CameraMaterialStateView {
    u8 reserved00[0x54];
    u32 dirtyFlags;
    u8 reserved58[0x198 - 0x58];
    VecFx32 position;
    VecFx32 up;
    VecFx32 target;
} CameraMaterialStateView;

extern CameraMaterialStateView NNS_G3dGlb_prmMatColor0_0205a9a4;
extern MtxFx44 NNS_G3dGlb_projMtx_0205a92c;
extern MtxFx43 NNS_G3dGlb_cameraMtx_0205a970;
extern void MTX_OrthoW_02005f10(fx32 top, fx32 bottom, fx32 left, fx32 right,
                      fx32 nearPlane, fx32 farPlane, fx32 scaleW, MtxFx44 *projection);

void SetMenuOrthoCamera_020c0334(fx32 left, fx32 right, fx32 top, fx32 bottom)
{
    VecFx32 position;
    VecFx32 target;
    VecFx32 up;

    MTX_OrthoW_02005f10(top, bottom, left, right,
               0, 3 * FX32_ONE, 1024 * FX32_ONE, &NNS_G3dGlb_projMtx_0205a92c);
    NNS_G3dGlb_prmMatColor0_0205a9a4.dirtyFlags &= ~0x50;
    up.y = FX32_ONE;
    position.y = 0;
    position.x = 0;
    up.z = 0;
    up.x = 0;
    target.z = 0;
    target.y = 0;
    target.x = 0;
    position.z = 1024 * FX32_ONE;
    NNS_G3dGlb_prmMatColor0_0205a9a4.position = position;
    NNS_G3dGlb_prmMatColor0_0205a9a4.up = up;
    NNS_G3dGlb_prmMatColor0_0205a9a4.target = target;
    BuildCameraLookAtMatrix_01ff9b70(&position, &up, &target, &NNS_G3dGlb_cameraMtx_0205a970);
    NNS_G3dGlb_prmMatColor0_0205a9a4.dirtyFlags &= ~0xe8;
}
