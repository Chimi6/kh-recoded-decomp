#include "nitro/types.h"
#include "nitro/fx_types.h"

#define FX32_ONE 0x1000

typedef struct CameraManager CameraManager;

typedef void *(*CameraController)(void *data, CameraManager *camera);

typedef int (*CameraUpdate)(void);

struct CameraManager {
    s32 field00;
    s32 field04;
    s32 field08;
    fx32 nearPlane;
    fx32 farPlane;
    u8 reserved14[0x80 - 0x14];
    s32 mode;
    u32 reserved84;
    s32 field88;
    u8 reserved8c[0xdc - 0x8c];
    u32 frameCount;
    u32 stateFlags;
    s32 fieldE4;
    s32 fieldE8;
    u32 prevState;
    u32 state;
    void *focusTarget;
    u8 buffers[0x110 - 0xf8];
    void *buffer110;
    u8 reserved114[0x128 - 0x114];
    u32 bufferFlags;
    fx32 field12c;
    fx32 field130;
    fx32 viewDistance;
    CameraController controller;

    u8 controllerData[0x2d8];
};

extern CameraManager *gCameraManager_020c34e0;

typedef struct CameraDefaultsA {
    u8 reserved00[0x2a];
    s16 field2a;
} CameraDefaultsA;

typedef struct CameraDefaultsB {
    u8 reserved00[0x16];
    s16 field16;
} CameraDefaultsB;

extern const CameraDefaultsA data_020537ec;
extern const CameraDefaultsB data_02053aac;
extern int gCameraLayerIds_020c33a0[];
extern int MaxOfArgs_020c09ac(int count, ...);
extern void func_01ff88c4(void *dest, u32 value, u32 size);
extern void LoadDefaultProjectionValues_0202a7b4(void *projection);
extern void Obj_AllocDataBuffers_02034f74(void *buffers, int size, int first, int second, int third);
extern void Camera_LoadOptionFlags_020c2ae0(void);
extern void LoadOverlayAfterGeometryTransfer_02029f78(int layer, int id);
extern CameraController Camera_ResetTracking_020c3884(void *data, CameraManager *camera);
extern int Camera_UpdateController_020c0a70(void);

CameraUpdate Camera_InitManager_020c08a0(void *context, CameraManager *camera)
{
    gCameraManager_020c34e0 = camera;
    func_01ff88c4(camera->controllerData, 0,
                 MaxOfArgs_020c09ac(4, sizeof(camera->controllerData), 0x28, 0x1a8, 0x54));
    LoadDefaultProjectionValues_0202a7b4(camera);
    camera->farPlane = 0x6a4000;
    camera->field00 = data_020537ec.field2a;
    camera->field04 = data_02053aac.field16;
    camera->nearPlane = 0x19a;
    camera->mode = 0;
    camera->field88 = 0;
    camera->frameCount = 0;
    camera->stateFlags = 0;
    camera->fieldE4 = 0;
    camera->fieldE8 = 0;
    camera->state = 3;
    camera->prevState = 3;
    camera->focusTarget = NULL;
    camera->bufferFlags &= ~1;
    if (camera->buffer110 == NULL) {
        Obj_AllocDataBuffers_02034f74(camera->buffers, 0x40, 1, 1, 1);
    }
    camera->field12c = FX32_ONE;
    camera->field130 = 0x14cd;
    camera->viewDistance = 0x6000;
    Camera_LoadOptionFlags_020c2ae0();
    LoadOverlayAfterGeometryTransfer_02029f78(0, gCameraLayerIds_020c33a0[0]);
    gCameraManager_020c34e0->controller = Camera_ResetTracking_020c3884(gCameraManager_020c34e0->controllerData, camera);
    return Camera_UpdateController_020c0a70;
}
