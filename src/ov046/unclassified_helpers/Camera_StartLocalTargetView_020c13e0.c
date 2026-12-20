#include "nitro/types.h"
#include "nitro/fx_types.h"

typedef struct CameraState {
    VecFx32 position;
    VecFx32 target;
    VecFx32 up;
    fx32 fov;
    VecFx32 offset;
    int hasOffset;
    int unk38;
    int unk3c;
    s32 isRaw : 1;
    s32 isLocal : 1;
    s32 unknownFlag2 : 1;
} CameraState;

typedef struct BasisFrame {
    VecFx32 axes[3];
    VecFx32 origin;
} BasisFrame;

typedef struct CameraManager {
    u8 pad_00[0x134];
    fx32 viewDistance;
} CameraManager;

extern CameraManager *gCameraManager_020c34e0;
extern fx32 ArmObject_020c0db4(void);
extern void Camera_AimViewAtPlayer_020c32f0(CameraState *state);
extern void Camera_GetRaisedPlayerPosition_020c14a8(VecFx32 *out);
extern fx32 VEC_Distance_01ffa0f4(const VecFx32 *a, const VecFx32 *b);
extern void Camera_BuildSideView_020c2d8c(BasisFrame *frame);
extern void VEC_Subtract_01ff9e3c(const VecFx32 *a, const VecFx32 *b, VecFx32 *out);
extern void TransformVectorByBasis_0204bee8(const VecFx32 *vec, const VecFx32 *axes, VecFx32 *out);
extern void Panel_DrawCounter_020c1180(int mode, CameraState *state, int curve, int duration);

static inline VecFx32 MakeVec(fx32 x, fx32 y, fx32 z)
{
    VecFx32 v;
    v.x = x;
    v.y = y;
    v.z = z;
    return v;
}

void Camera_StartLocalTargetView_020c13e0(const VecFx32 *position, int curve, int duration)
{
    CameraState state;
    VecFx32 focus;
    BasisFrame frame;

    state.position = *position;
    state.fov = ArmObject_020c0db4();
    Camera_AimViewAtPlayer_020c32f0(&state);
    state.isRaw = 0;
    state.isLocal = 1;
    state.hasOffset = 1;
    state.unknownFlag2 = 0;
    state.unk38 = 0;
    state.unk3c = 0;
    state.offset = MakeVec(0, 0x1000, 0);
    Camera_GetRaisedPlayerPosition_020c14a8(&focus);
    gCameraManager_020c34e0->viewDistance = VEC_Distance_01ffa0f4(&focus, position);
    state.target = focus;
    Camera_BuildSideView_020c2d8c(&frame);
    VEC_Subtract_01ff9e3c(&state.position, &frame.origin, &state.position);
    VEC_Subtract_01ff9e3c(&state.target, &frame.origin, &state.target);
    TransformVectorByBasis_0204bee8(&state.position, frame.axes, &state.position);
    TransformVectorByBasis_0204bee8(&state.target, frame.axes, &state.target);
    TransformVectorByBasis_0204bee8(&state.up, frame.axes, &state.up);
    Panel_DrawCounter_020c1180(3, &state, curve, duration);
}
