typedef unsigned short u16;

typedef short s16;

typedef int fx32;

typedef short fx16;

typedef struct VecFx32 {
    fx32 x;
    fx32 y;
    fx32 z;
} VecFx32;

#pragma opt_lifetimes off

typedef struct DirectionMatrix {
    VecFx32 forward;
    VecFx32 up;
    VecFx32 right;
} DirectionMatrix;

extern s16 gSinFx12Table_0205356c[4096];
extern u16 FixedPointAtan2_020062bc(fx32 y, fx32 x);
extern fx32 FixedPointMultiply12(fx32 first, fx32 second);
extern void VEC_CrossProduct_01ff9ea8(const VecFx32 *first, const VecFx32 *second, VecFx32 *result);

static inline fx16 SinDirectionIndex(long index)
{
    return gSinFx12Table_0205356c[index];
}

static inline fx16 CosDirectionIndex(long index)
{
    return gSinFx12Table_0205356c[(1024 - index) & 4095];
}

void BuildDirectionPitchMatrix_020bd0dc(DirectionMatrix *matrix, const VecFx32 *direction, int pitch)
{
    VecFx32 forward;
    VecFx32 up;
    VecFx32 right;
    int heading = FixedPointAtan2_020062bc(direction->z, direction->x);
    int pitchIndex;
    long pitchCos;
    long headingCos;
    long headingSin;

    pitch = (u16)pitch;
    pitchIndex = pitch >> 4;
    heading >>= 4;
    pitchCos = CosDirectionIndex(pitchIndex);
    headingCos = CosDirectionIndex(heading);
    forward.x = FixedPointMultiply12(headingCos, pitchCos);
    forward.y = SinDirectionIndex(pitchIndex);
    headingSin = SinDirectionIndex(heading);
    forward.z = FixedPointMultiply12(headingSin, pitchCos);
    pitch = (u16)(pitch + 0x4000);
    pitchIndex = pitch >> 4;
    pitchCos = CosDirectionIndex(pitchIndex);
    up.x = FixedPointMultiply12(headingCos, pitchCos);
    up.y = SinDirectionIndex(pitchIndex);
    up.z = FixedPointMultiply12(headingSin, pitchCos);
    VEC_CrossProduct_01ff9ea8(&forward, &up, &right);
    matrix->forward.x = forward.x;
    matrix->forward.y = forward.y;
    matrix->forward.z = forward.z;
    matrix->up.x = up.x;
    matrix->up.y = up.y;
    matrix->up.z = up.z;
    matrix->right.x = right.x;
    matrix->right.y = right.y;
    matrix->right.z = right.z;
}
