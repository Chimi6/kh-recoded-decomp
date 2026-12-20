#include "nitro/types.h"
#include "nitro/fx_types.h"

#define FX32_SHIFT 12

typedef struct DirectionMatrix {
    VecFx32 forward;
    VecFx32 up;
    VecFx32 right;
} DirectionMatrix;

typedef struct GroupMemberWork {
    u8 pad_00[0x34];
    DirectionMatrix orientation;
    VecFx32 collisionOffset;
} GroupMemberWork;

typedef struct GroupObject {
    u8 pad_00[0x32];
    u8 actorId;
} GroupObject;

typedef struct CollisionBox {
    VecFx32 center;
    VecFx32 halfExtents;
    DirectionMatrix axes;
    u8 flags;
} CollisionBox;

typedef struct BoxBounds {
    VecFx32 min;
    VecFx32 max;
} BoxBounds;

typedef struct CollisionState {
    CollisionBox *box;
    BoxBounds bounds;
    u32 shapeKind;
    VecFx32 delta;
    BoxBounds localBounds;
} CollisionState;

typedef struct ActorBody {
    u8 pad_000[0x130];
    CollisionState collision;
} ActorBody;

typedef void (*BoundsBuilder)(CollisionState *collision, BoxBounds *bounds);

extern GroupMemberWork *GetGroupMemberWork_020bbc78(GroupObject *object);
extern ActorBody *ActorRegistry_GetEntityByIndex_02036240(int index);
extern fx32 FX_Sqrt_01ff9cfc(fx32 value);
extern u16 FixedPointAtan2_020062bc(fx32 y, fx32 x);
extern void BuildDirectionPitchMatrix_020bd0dc(DirectionMatrix *matrix, const VecFx32 *direction, int pitch);
extern void MTX_MultVec33_01ff9404(const VecFx32 *vector, const DirectionMatrix *matrix, VecFx32 *result);
extern void VEC_Add_01ff9e0c(const VecFx32 *first, const VecFx32 *second, VecFx32 *result);
extern void OffsetBoxByDelta_0203ac70(const BoxBounds *source, BoxBounds *result, const VecFx32 *delta);
extern void UpdateBoxAxisAlignedFlag_0203b1c0(CollisionBox *box);
extern const VecFx32 gGroupCollisionPivotOffset_020bff98;
extern const VecFx32 gGroupCollisionPivotBase_020bffa4;
extern const VecFx32 gZeroVecFx32_02053438;
extern BoundsBuilder gCollisionBoundsDispatch_020559c0[];

static inline BOOL IsDirectionXYZero(const VecFx32 *direction)
{
    BOOL zeroXY = FALSE;
    if (direction->x == 0 && direction->y == 0) {
        zeroXY = TRUE;
    }
    return zeroXY;
}

static inline BOOL IsDirectionZero(const VecFx32 *direction)
{
    BOOL zero = FALSE;
    if (IsDirectionXYZero(direction) && direction->z == 0) {
        zero = TRUE;
    }
    return zero;
}

void OrientGroupActorCollisionFromDirection_020bbd60(GroupObject *object, const VecFx32 *direction)
{
    GroupMemberWork *work = GetGroupMemberWork_020bbc78(object);
    ActorBody *actor = ActorRegistry_GetEntityByIndex_02036240(object->actorId);

    if (!IsDirectionZero(direction)) {
        s64 horizontalX = direction->x;
        s64 horizontalSquare = (s64)direction->z * direction->z;
        fx32 horizontalLength;

        horizontalSquare += horizontalX * horizontalX;
        horizontalLength = FX_Sqrt_01ff9cfc((fx32)(horizontalSquare >> FX32_SHIFT));
        if (horizontalLength != 0) {
            VecFx32 localOffset;
            VecFx32 originOffset;
            int pitch = FixedPointAtan2_020062bc(direction->y, horizontalLength);

            BuildDirectionPitchMatrix_020bd0dc(&work->orientation, direction, pitch);
            localOffset = gGroupCollisionPivotOffset_020bff98;
            originOffset = gGroupCollisionPivotBase_020bffa4;
            MTX_MultVec33_01ff9404(&localOffset, &work->orientation, &localOffset);
            VEC_Add_01ff9e0c(&localOffset, &originOffset, &work->collisionOffset);
        }
    } else {
        work->collisionOffset = gZeroVecFx32_02053438;
    }
    actor->collision.box->axes = work->orientation;
    CollisionState *collision = &actor->collision;
    gCollisionBoundsDispatch_020559c0[actor->collision.shapeKind](collision, &collision->bounds);
    OffsetBoxByDelta_0203ac70(&actor->collision.bounds, &actor->collision.localBounds, &actor->collision.delta);
    UpdateBoxAxisAlignedFlag_0203b1c0(actor->collision.box);
}
