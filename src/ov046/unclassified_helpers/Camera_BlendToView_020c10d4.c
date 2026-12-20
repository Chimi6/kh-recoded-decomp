#include "nitro/types.h"
#include "nitro/fx_types.h"

typedef struct CameraView {
    VecFx32 position;
    VecFx32 direction;
    VecFx32 up;
    fx32 fov;
} CameraView;

typedef void (*CameraViewBuilder)(CameraView *view);

typedef struct CameraManager {
    u8 pad_00[0x80];
    int type;
    u8 pad_84[0x138 - 0x84];
    void *controller;
    u8 controllerData[4];
} CameraManager;

extern CameraManager *gCameraManager_020c34e0;
extern int gCameraLayerIdsByMode_020c33a0[];
extern int gCameraLayerIds_020c33a0[];
extern void GetSegmentState_020af9dc(CameraManager *manager, CameraView *view);
extern void UnloadOverlayAfterGeometryTransfer_02029f98(int layer, int id);
extern void LoadOverlayAfterGeometryTransfer_02029f78(int layer, int id);
extern void *StartEventCamera_020c3614(void *data, CameraView *current, CameraView *target,
                              int curve, int duration, int returnMode);
extern void Camera_SetViewBuilder_020c2d4c(CameraViewBuilder builder);
extern void Camera_FollowAlongViewDirection_020c2bec(CameraView *view);
extern void Camera_AimViewAtPlayer_020c32f0(CameraView *view);
extern void Camera_UpdateController_020c0a70(void);

void Camera_BlendToView_020c10d4(int returnMode, CameraView *target, int curve, int duration,
                       CameraViewBuilder builder)
{
    CameraView current;

    GetSegmentState_020af9dc(gCameraManager_020c34e0, &current);
    if (gCameraManager_020c34e0->type != 2) {
        UnloadOverlayAfterGeometryTransfer_02029f98(0, gCameraLayerIdsByMode_020c33a0[gCameraManager_020c34e0->type]);
        LoadOverlayAfterGeometryTransfer_02029f78(0, gCameraLayerIds_020c33a0[2]);
    }
    gCameraManager_020c34e0->controller = StartEventCamera_020c3614(
        gCameraManager_020c34e0->controllerData, &current, target, curve, duration, returnMode);
    gCameraManager_020c34e0->type = 2;
    if (builder != NULL) {
        Camera_SetViewBuilder_020c2d4c(builder);
    } else {
        switch (returnMode) {
        case 0: break;
        case 1: Camera_SetViewBuilder_020c2d4c(Camera_FollowAlongViewDirection_020c2bec); break;
        case 2: break;
        case 3: Camera_SetViewBuilder_020c2d4c(Camera_AimViewAtPlayer_020c32f0); break;
        }
    }
    if (duration == 0) {
        Camera_UpdateController_020c0a70();
    }
}
