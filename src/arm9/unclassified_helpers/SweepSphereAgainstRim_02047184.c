#include "nitro/types.h"
#include "nitro/fx_types.h"

typedef struct CollisionBounds {
    VecFx32 max;
    VecFx32 min;
} CollisionBounds;

typedef struct CollisionSphere {
    VecFx32 center;
    fx32 radius;
} CollisionSphere;

typedef struct CollisionShape {
    void *geometry;
    CollisionBounds bounds;
    s32 kind;
} CollisionShape;

extern void MakeSphereShape(CollisionShape *shape, CollisionSphere *sphere,
                           const VecFx32 *center, fx32 radius);
extern void OffsetBoxByDelta(const CollisionBounds *source, CollisionBounds *out,
                             const VecFx32 *delta);

#define RIM_CANDIDATE_COUNT 12

typedef struct Basis3x3
{
    VecFx32 row[3];
} Basis3x3;

extern void VEC_Subtract_01ff9e3c(const VecFx32 *a, const VecFx32 *b, VecFx32 *out);
extern void VEC_MultAdd_01ffa09c(fx32 scale, const VecFx32 *a, const VecFx32 *b, VecFx32 *out);
extern VecFx32 PickPerpendicularAxis_0204acb0(const VecFx32 *vec);
extern void BuildBasisMatrix_0204bf28(const VecFx32 *forward, const VecFx32 *up, Basis3x3 *out);
extern void TransformVectorByBasis_0204bee8(const VecFx32 *vec, const Basis3x3 *rimBasis, VecFx32 *out);
extern void TransformVec3Components_0204abf4(VecFx32 *vec, fx32 (*func)(fx32 value));
extern fx32 SquareFx32_020434b8(fx32 value);
extern void MulVecFx32InPlace_0204a584(VecFx32 *vec, const VecFx32 *scale);
extern void SolveQuartic_0204c6c0(fx32 cubicCoeff, fx32 quadraticCoeff, fx32 linearCoeff, s64 constantCoeff,
                         fx32 *candidateDistances);
extern VecFx32 GetUnitRejectionFromAxis_0204aea8(const VecFx32 *vec, const VecFx32 *rimAxis);
extern fx32 NormalizeIfShort_0204a9b4(VecFx32 *vec);

inline static fx32 FX_Mul(fx32 a, fx32 b)
{
    return (fx32)(((((fx64)a) * b) + 0x800) >> 12);
}

inline static s64 MultiplyUnrounded(fx32 a, fx32 b)
{
    return (((fx64)a) * b) >> 12;
}

inline static VecFx32 SubtractVectors(const VecFx32 *a, const VecFx32 *b)
{
    VecFx32 out;
    VEC_Subtract_01ff9e3c(a, b, &out);
    return out;
}

inline static Basis3x3 MakeRimBasis(const VecFx32 *forward)
{
    VecFx32 up;
    Basis3x3 out;
    up = PickPerpendicularAxis_0204acb0(forward);
    BuildBasisMatrix_0204bf28(forward, &up, &out);
    return out;
}

inline static VecFx32 TransformToBasis(const VecFx32 *vec, const Basis3x3 *rimBasis)
{
    VecFx32 out;
    TransformVectorByBasis_0204bee8(vec, rimBasis, &out);
    return out;
}

inline static VecFx32 RotateComponents(const VecFx32 *vec)
{
    VecFx32 out;
    out.x = vec->y;
    out.y = vec->z;
    out.z = vec->x;
    return out;
}

inline static VecFx32 SquareComponents(VecFx32 vec)
{
    TransformVec3Components_0204abf4(&vec, SquareFx32_020434b8);
    return vec;
}

inline static VecFx32 MultiplyComponents(VecFx32 vec, const VecFx32 *scale)
{
    MulVecFx32InPlace_0204a584(&vec, scale);
    return vec;
}

inline static VecFx32 ScaleAndAdd(fx32 scale, const VecFx32 *a, const VecFx32 *b)
{
    VecFx32 out;
    VEC_MultAdd_01ffa09c(scale, a, b, &out);
    return out;
}

inline static fx32 FindMinimum(int count, const fx32 *values)
{
    fx32 min = values[0];
    u8 i;
    for (i = 1; i < count; i++)
    {
        if (min > values[i])
        {
            min = values[i];
        }
    }

    return min;
}

inline static VecFx32 NormalizeVectorIfShort(VecFx32 vec)
{
    NormalizeIfShort_0204a9b4(&vec);
    return vec;
}

fx32 SweepSphereAgainstRim_02047184(const CollisionSphere *sphere, const VecFx32 *direction,
                   const VecFx32 *rimCenter, fx32 rimRadius, fx32 sphereRadius,
                   const VecFx32 *rimAxis, fx32 *candidateDistances,
                   VecFx32 *outNormal)
{
    const VecFx32 centerOffset = SubtractVectors(&sphere->center, rimCenter);
    const Basis3x3 rimBasis = MakeRimBasis(rimAxis);
    const VecFx32 localDirection = TransformToBasis(direction, &rimBasis);
    const VecFx32 localOffset = TransformToBasis(&centerOffset, &rimBasis);

    const VecFx32 rotatedDirection = RotateComponents(&localDirection);
    const VecFx32 rotatedOffset = RotateComponents(&localOffset);
    const VecFx32 directionSquares = SquareComponents(rotatedDirection);
    const VecFx32 offsetSquares = SquareComponents(rotatedOffset);
    const VecFx32 componentProducts =
        MultiplyComponents(rotatedDirection, &rotatedOffset);

    const fx32 rimRadiusSq = FX_Mul(rimRadius, rimRadius);
    const fx32 sphereRadiusSq = FX_Mul(sphereRadius, sphereRadius);
    const fx32 directionLengthSq =
        directionSquares.z + (directionSquares.x + directionSquares.y);
    const fx32 cubicCoeff =
        ((FX_Mul(componentProducts.x, directionLengthSq) +
          FX_Mul(componentProducts.y, directionLengthSq)) +
         FX_Mul(componentProducts.z, directionLengthSq)) * 4;

    fx32 productY = componentProducts.y;
    const fx32 offsetLengthSq =
        offsetSquares.z + (offsetSquares.x + offsetSquares.y);
    const fx32 offsetRadiusTerm =
        (rimRadiusSq + offsetLengthSq) - sphereRadiusSq;
    const fx32 quadraticCoeff =
        ((FX_Mul(componentProducts.z, componentProducts.z * 4) +
          ((FX_Mul(productY,
                   (productY * 4) + (componentProducts.z * 8)) +
            (FX_Mul(componentProducts.x,
                    ((componentProducts.y + componentProducts.z) * 8) +
                    (componentProducts.x * 4)) +
             (FX_Mul(directionSquares.x, offsetRadiusTerm) * 2))) +
           (FX_Mul(directionSquares.y, offsetRadiusTerm) * 2))) +
         (FX_Mul(directionSquares.z, offsetRadiusTerm) * 2)) -
        FX_Mul(rimRadiusSq * 4, directionSquares.x + directionSquares.y);

    fx32 remaining = offsetRadiusTerm;
    remaining -= offsetSquares.x;
    s64 constantXTerm =
        MultiplyUnrounded(offsetSquares.x,
                          offsetSquares.x + (remaining * 2));
    remaining -= offsetSquares.y;
    s64 constantYTerm =
        MultiplyUnrounded(offsetSquares.y,
                          offsetSquares.y + (remaining * 2));
    remaining -= offsetSquares.z;
    s64 constantZTerm =
        MultiplyUnrounded(offsetSquares.z,
                          offsetSquares.z + (remaining * 2));
    s64 constantCoeff =
        (constantXTerm + constantYTerm) +
        ((MultiplyUnrounded(sphereRadiusSq, sphereRadiusSq) +
          (constantZTerm +
           MultiplyUnrounded(rimRadiusSq,
                             rimRadiusSq - (sphereRadiusSq * 2)))) -
         MultiplyUnrounded(rimRadiusSq * 4,
                           offsetSquares.x + offsetSquares.y));

    const fx32 linearCoeff =
        (((FX_Mul(componentProducts.x, offsetRadiusTerm) +
           FX_Mul(componentProducts.y, offsetRadiusTerm)) +
          FX_Mul(componentProducts.z, offsetRadiusTerm)) * 4) -
        FX_Mul(rimRadiusSq * 8, componentProducts.x + productY);

    SolveQuartic_0204c6c0(cubicCoeff, quadraticCoeff, linearCoeff,
                 constantCoeff, candidateDistances);
    const fx32 hitDistance =
        FindMinimum(RIM_CANDIDATE_COUNT, candidateDistances);

    if (hitDistance != 0x7fffffff)
    {
        const VecFx32 point =
            ScaleAndAdd(hitDistance, direction, &centerOffset);
        const VecFx32 radial = GetUnitRejectionFromAxis_0204aea8(&point, rimAxis);
        const VecFx32 fromRim = ScaleAndAdd(-rimRadius, &radial, &point);
        if (((fromRim.x == 0) && (fromRim.y == 0)) && (fromRim.z == 0))
        {
            *outNormal = NormalizeVectorIfShort(point);
        }
        else
        {
            *outNormal = NormalizeVectorIfShort(fromRim);
        }
    }
    return hitDistance;
}
