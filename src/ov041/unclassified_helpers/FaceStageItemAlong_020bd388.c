#include "nitro/types.h"
#include "nitro/fx.h"

typedef struct StageModelResource {
    u8 reserved00[0x1c];
    fx32 positionScale;
} StageModelResource;

typedef struct StageModelRenderObject {
    u32 flags;
    StageModelResource *model;
    u8 reserved08[0x50];
    StageModelResource *drawModel;
} StageModelRenderObject;

#define STAGE_MODEL_USE_YAW 0x20

typedef struct StageMotion {
    fx32 elapsed;
    fx32 duration;
    VecFx32 start;
    VecFx32 end;
    fx32 speed;
    fx32 accel;
} StageMotion;

typedef struct StageItemModel {
    u16 flags;
    u8 reserved02[0x1e];
    StageModelRenderObject renderObject;
    u16 yaw;
    u8 reserved07e[2];
    MtxFx33 rotation;
    VecFx32 position;
    VecFx32 scale;
    u8 reserved0bc[0x1c];
    u8 blend[0x24];
    u16 colorScale;
    u8 reserved0fe[6];
    StageMotion motion;
    u8 reserved12c[0xc];
} StageItemModel;

typedef struct StageResourceItem {
    u8 flags;
    u8 variant;
    u8 reserved02[2];
    StageItemModel model;
} StageResourceItem;

#define CLAMP(x, lo, hi) ((x) > (hi) ? (hi) : ((x) < (lo) ? (lo) : (x)))

extern const s16 gSinFx12Table_0205356c[];
extern fx32 VEC_Normalize_01ffaff4(const VecFx32 *source, VecFx32 *dest);
extern fx32 VEC_DotProduct_01ff9e6c(const VecFx32 *a, const VecFx32 *b);
extern fx32 VEC_Mag_01ff9f28(const VecFx32 *v);
extern void VEC_CrossProduct_01ff9ea8(const VecFx32 *a, const VecFx32 *b, VecFx32 *out);
extern fx32 FX_Div_01ff9c84(fx32 numer, fx32 denom);
extern fx32 FX_Div_01ff9cc0(fx32 value);
extern fx32 FixedPointMultiply12(fx32 a, fx32 b);
extern u16 Math_AcosIdx_0202ab20(fx32 cosine);
extern u16 Math_AsinIdx_0202aaa8(fx32 sine);
extern void ScaleVecFx32_01ffafb4(fx32 scale, const VecFx32 *source, VecFx32 *dest);
extern void MTX_RotY33__01ff923c(MtxFx33 *mtx, fx32 sinVal, fx32 cosVal);

void FaceStageItemAlong_020bd388(StageResourceItem *item, const VecFx32 *direction)
{
    VecFx32 dir;
    VecFx32 forward;
    VecFx32 axis;
    MtxFx33 rotation;
    fx32 cosine;
    fx32 sine;
    u16 angle;
    u16 turn;

    if (VEC_Normalize_01ffaff4(direction, &dir) == 0) {
        return;
    }
    forward.x = 0;
    forward.y = 0;
    forward.z = -FX32_ONE;
    cosine = FX_Div_01ff9c84(VEC_DotProduct_01ff9e6c(&forward, &dir), VEC_Mag_01ff9f28(&dir));
    cosine = CLAMP(cosine, -FX32_ONE, FX32_ONE);
    angle = Math_AcosIdx_0202ab20(cosine);
    VEC_CrossProduct_01ff9ea8(&forward, &dir, &axis);
    ScaleVecFx32_01ffafb4(FX_Div_01ff9cc0(VEC_Mag_01ff9f28(&dir)), &axis, &axis);
    sine = VEC_Mag_01ff9f28(&axis);
    if (axis.y < 0) {
        sine = FixedPointMultiply12(sine, -FX32_ONE);
    }
    sine = CLAMP(sine, -FX32_ONE, FX32_ONE);
    turn = Math_AsinIdx_0202aaa8(sine);
    MTX_RotY33__01ff923c(&rotation, gSinFx12Table_0205356c[turn >> 4], gSinFx12Table_0205356c[(0x400 - (angle >> 4)) & 0xfff]);
    item->model.rotation = rotation;
    item->model.flags &= (u16)~STAGE_MODEL_USE_YAW;
}
