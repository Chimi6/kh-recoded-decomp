#include "nitro/types.h"
#include "nitro/fx_types.h"

typedef struct OrientedBox {
    VecFx32 center;
    fx32 halfExtents[3];
    VecFx32 axes[3];
    u8 flags;
} OrientedBox;

typedef struct CollisionEdge {
    VecFx32 vertex;
    VecFx32 direction;
    VecFx32 normal;
    u8 pad_24[0xc];
} CollisionEdge;

typedef struct CollisionPolygon {
    CollisionEdge edges[4];
    u8 edgeCount;
    u8 pad_c1[3];
    VecFx32 normal;
} CollisionPolygon;

typedef struct PenetrationResult {
    fx32 depth;
    VecFx32 axis;
    s8 axisSign;
    u8 featureId;
    u8 pad_12[2];
} PenetrationResult;

extern void InitMaxDistanceHit_0203fb74(PenetrationResult *result);
extern void SubtractVecFx32Into_0203f4a8(VecFx32 *out, const VecFx32 *a, const VecFx32 *b);
extern fx32 GetObbProjectedRadius_0203d4d0(const OrientedBox *box, const VecFx32 *axis);
extern BOOL TestSignedSeparatingAxis_0203fba4(fx32 extent, const VecFx32 *offset, const VecFx32 *axis, u8 featureId,
                          PenetrationResult *result);
extern fx32 GetProjectedInterval_0203d774(CollisionPolygon *shape, const VecFx32 *axis, fx32 *center);
extern fx32 VEC_DotProduct_01ff9e6c(const VecFx32 *a, const VecFx32 *b);
extern BOOL UpdateSignedPenetrationDepth_0203d854(fx32 extent, fx32 distance, const VecFx32 *axis, u8 featureId,
                                         PenetrationResult *result);
extern void NegateVecFx32Into_0203f9b0(VecFx32 *out, const VecFx32 *v);
extern BOOL GetCrossIfNonParallel_0204a9e4(const VecFx32 *a, const VecFx32 *b, VecFx32 *out);
extern void NormalizeIfShort_0204a9b4(VecFx32 *v);
extern fx32 FlipVectorIfDotNegative_0204abd0(VecFx32 *a, const VecFx32 *b);

#if defined(__MWERKS__)

extern fx32 ProjectObbExtentExcludingAxis_0203d568(OrientedBox *box, const VecFx32 *direction, u8 excludedAxis);

#define ProjectObbExtentExcludingAxisNarrow ProjectObbExtentExcludingAxis_0203d568

#else

extern fx32 ProjectObbExtentExcludingAxis_0203d568(OrientedBox *box, const VecFx32 *direction, int excludedAxis);

#define ProjectObbExtentExcludingAxisNarrow(a0, a1, a2) ProjectObbExtentExcludingAxis_0203d568(a0, a1, (u8)(a2))

#endif

extern BOOL TestSeparatingAxis_0203fbe4(fx32 extent, const VecFx32 *offset, const VecFx32 *axis, u8 featureId,
                          PenetrationResult *result);
extern void WritePenetrationContact_0203d8fc(const PenetrationResult *result, void *contact, u32 flags);

static inline PenetrationResult MakePenetrationResult(void)
{
    PenetrationResult result;
    InitMaxDistanceHit_0203fb74(&result);
    return result;
}

static inline VecFx32 VecSub(const VecFx32 *a, const VecFx32 *b)
{
    VecFx32 diff;
    SubtractVecFx32Into_0203f4a8(&diff, a, b);
    return diff;
}

BOOL TestBoxAgainstPolygon_02040024(OrientedBox **boxRef, CollisionPolygon **polygonRef, void *contact, u32 flags)
{
    OrientedBox *box = *boxRef;
    CollisionPolygon *polygon = *polygonRef;
    PenetrationResult result;
    VecFx32 axis;
    VecFx32 offset;
    VecFx32 dir;
    fx32 center;
    fx32 extent;
    u8 edgeCount;
    u8 i;
    u8 j;

    result = MakePenetrationResult();
    offset = VecSub(&box->center, &polygon->edges[0].vertex);
    if (!TestSignedSeparatingAxis_0203fba4(GetObbProjectedRadius_0203d4d0(box, &polygon->normal), &offset, &polygon->normal, 0, &result)) {
        return FALSE;
    }
    edgeCount = polygon->edgeCount;
    for (i = 0; i < 3; i++) {
        extent = GetProjectedInterval_0203d774(polygon, &box->axes[i], &center);
        extent += box->halfExtents[i];
        center -= VEC_DotProduct_01ff9e6c(&box->center, &box->axes[i]);
        if (!UpdateSignedPenetrationDepth_0203d854(extent, center, &box->axes[i], 0, &result)) {
            return FALSE;
        }
        if (VEC_DotProduct_01ff9e6c(&box->axes[i], &polygon->normal) < 0) {
            NegateVecFx32Into_0203f9b0(&dir, &box->axes[i]);
        } else {
            dir = box->axes[i];
        }
        for (j = 0; j < edgeCount; j++) {
            if (!GetCrossIfNonParallel_0204a9e4(&dir, &polygon->edges[j].direction, &axis)) {
                NormalizeIfShort_0204a9b4(&axis);
                FlipVectorIfDotNegative_0204abd0(&axis, &polygon->edges[j].normal);
                SubtractVecFx32Into_0203f4a8(&offset, &box->center, &polygon->edges[j].vertex);
                if (!TestSeparatingAxis_0203fbe4(ProjectObbExtentExcludingAxisNarrow(box, &axis, i), &offset, &axis, 0, &result)) {
                    return FALSE;
                }
            }
        }
    }
    WritePenetrationContact_0203d8fc(&result, contact, flags);
    return TRUE;
}
