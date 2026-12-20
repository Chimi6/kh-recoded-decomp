#include "nitro/types.h"
#include "nitro/fx_types.h"

typedef struct CollisionSphere {
    VecFx32 center;
    fx32 radius;
} CollisionSphere;

typedef struct CollisionSegment {
    VecFx32 start;
    VecFx32 end;
    VecFx32 direction;
    fx32 length;
} CollisionSegment;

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

extern void VEC_Add_01ff9e0c(const VecFx32 *a, const VecFx32 *b, VecFx32 *out);
extern void VEC_Subtract_01ff9e3c(const VecFx32 *a, const VecFx32 *b, VecFx32 *out);
extern fx32 VEC_Normalize_01ffaff4(const VecFx32 *src, VecFx32 *out);
extern BOOL TestSegmentAgainstSphere_0203b580(const CollisionShape *segmentRef, const CollisionShape *sphereRef,
                                    SweepContact *contact, u32 flags);

BOOL SweepSphereAgainstSphere_02041e54(const CollisionShape *first, const CollisionShape *second,
                            SweepContact *contact, u32 flags, const VecFx32 *velocity)
{
    CollisionShape segmentRef;
    CollisionShape sphereRef;
    CollisionSegment segment;
    CollisionSphere expanded;
    VecFx32 end;
    VecFx32 direction;
    const CollisionSphere *firstSphere = first->data;
    const CollisionSphere *secondSphere = second->data;

    segment.start = firstSphere->center;
    VEC_Add_01ff9e0c(&segment.start, velocity, &end);
    segment.end = end;
    VEC_Subtract_01ff9e3c(&segment.end, &segment.start, &direction);
    segment.direction = direction;
    segment.length = VEC_Normalize_01ffaff4(&segment.direction, &segment.direction);
    expanded = *secondSphere;
    expanded.radius += firstSphere->radius;
    segmentRef.data = &segment;
    sphereRef.data = &expanded;
    if (TestSegmentAgainstSphere_0203b580(&segmentRef, &sphereRef, contact, flags | 0x10)) {
        if (contact != NULL) {
            contact->feature = 3;
        }
        return TRUE;
    }
    return FALSE;
}
