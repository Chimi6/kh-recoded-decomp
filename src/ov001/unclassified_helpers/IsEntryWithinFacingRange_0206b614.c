#include "nitro/types.h"
#include "nitro/fx_types.h"

typedef struct ActorEntry ActorEntry;

extern const VecFx32 *GetManagedActorPosition_0206dc4c(s32 index);
extern const VecFx32 *GetEntryPoolTargetPosition_020863f4(ActorEntry *entry);
extern fx32 GetEntryPoolTargetRangeFx12_02086414(ActorEntry *entry);
extern fx32 VEC_Distance_01ffa0f4(const VecFx32 *a, const VecFx32 *b);
extern void VEC_Subtract_01ff9e3c(const VecFx32 *a, const VecFx32 *b, VecFx32 *result);
extern void VEC_NormalizeUnchecked_01ff9f88(const VecFx32 *source, VecFx32 *result);
extern fx32 VEC_DotProduct_01ff9e6c(const VecFx32 *a, const VecFx32 *b);
extern u16 GetBiasAdjustedField_0206dc80(s32 index);
extern const s16 gSinFx12Table_0205356c[];

static inline fx32 Absolute(fx32 value)
{
    return value < 0 ? -value : value;
}

BOOL IsEntryWithinFacingRange_0206b614(s32 index, ActorEntry *entry, fx32 maximumRange)
{
    const VecFx32 *origin = GetManagedActorPosition_0206dc4c(index);
    const VecFx32 *target = GetEntryPoolTargetPosition_020863f4(entry);
    fx32 range;
    VecFx32 direction;
    VecFx32 facing;
    s32 angle;
    if (index == 0) {
        range = GetEntryPoolTargetRangeFx12_02086414(entry);
        if (range > maximumRange) {
            range = maximumRange;
        }
    } else {
        range = maximumRange;
        if (GetEntryPoolTargetRangeFx12_02086414(entry) <= 0) {
            range = 0;
        }
    }
    if (target == NULL) {
        return FALSE;
    }
    if (Absolute(target->x - origin->x) >= range ||
        Absolute(target->z - origin->z) >= range ||
        Absolute(target->y - origin->y) >= range) {
        return FALSE;
    }
    if (VEC_Distance_01ffa0f4(target, origin) > range) {
        return FALSE;
    }
    VEC_Subtract_01ff9e3c(target, origin, &direction);
    direction.y = 0;
    if (direction.x != 0 || direction.y != 0 || direction.z != 0) {
        VEC_NormalizeUnchecked_01ff9f88(&direction, &direction);
    }
    facing.x = facing.y = facing.z = 0;
    angle = GetBiasAdjustedField_0206dc80(index) >> 4;
    facing.x = -gSinFx12Table_0205356c[angle];
    facing.z = -gSinFx12Table_0205356c[(0x400 - angle) & 0xfff];
    if (index == 0) {
        if (origin->y > target->y) {
            fx32 minZ = target->z - 0x119a;
            fx32 minX = target->x - 0x119a;
            fx32 maxX = target->x + 0x119a;
            fx32 maxZ = target->z + 0x119a;
            if (minX <= origin->x && maxX >= origin->x &&
                minZ <= origin->z && maxZ >= origin->z) {
                return FALSE;
            }
        }
        if (VEC_DotProduct_01ff9e6c(&facing, &direction) < 0x800) {
            return FALSE;
        }
    }
    return TRUE;
}
