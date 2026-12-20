#include "nitro/types.h"
#include "nitro/fx_types.h"

typedef struct CollisionCapsule {
    VecFx32 start;
    VecFx32 end;
    VecFx32 direction;
    fx32 length;
    fx32 radius;
} CollisionCapsule;

typedef struct CollisionShape {
    void *data;
    s32 bounds[6];
    s32 kind;
} CollisionShape;

typedef struct SweepContact {
    fx32 depth;
    VecFx32 normal;
    fx32 time;
    u8 feature;
} SweepContact;

extern BOOL SweepSegmentAgainstCylinder_02048468(const CollisionShape *segmentShape, const CollisionShape *cylinderShape,
                                       SweepContact *contact, u32 flags, const VecFx32 *velocity);

BOOL SweepCapsuleAgainstCapsule_02044914(const CollisionShape *first, const CollisionShape *second,
                              SweepContact *contact, u32 flags, const VecFx32 *velocity)
{
    const CollisionCapsule *firstCapsule = first->data;
    CollisionCapsule expanded = *(CollisionCapsule *)second->data;
    CollisionShape expandedRef;

    expandedRef.data = &expanded;
    expandedRef.kind = 3;
    expanded.radius += firstCapsule->radius;
    if (SweepSegmentAgainstCylinder_02048468(first, &expandedRef, contact, flags, velocity)) {
        if (contact->feature & 2) {
            contact->feature = 3;
        }
        return TRUE;
    }
    return FALSE;
}
