#include "nitro/types.h"
#include "nitro/fx_types.h"

/* func_0204ad4c is defined in the value form. CodeWarrior passes the result's address in r0 either way,
   and this unit's form gives the ROM's code; other compilers declare the defining form and call it through
   func_0204ad4cInto. */
#if defined(__MWERKS__)
extern void func_0204ad4c(VecFx32 *out, VecFx32 *v, s32 param3, s32 param4);
#define func_0204ad4cInto func_0204ad4c
#else
extern VecFx32 func_0204ad4c(VecFx32 *v, s32 param3, s32 param4);
static inline void func_0204ad4cInto(VecFx32 *out, VecFx32 *v, s32 param3, s32 param4)
{
    *out = func_0204ad4c(v, param3, param4);
}
#endif
extern void NormalizeVectorInto_0203f580(VecFx32 *dest, const VecFx32 *src);

void ComputeNormalizedCrossInto_0203f548(VecFx32 *dest, VecFx32 *v, s32 param3, s32 param4)
{
    VecFx32 normalized;
    VecFx32 raw;
    func_0204ad4cInto(&raw, v, param3, param4);
    NormalizeVectorInto_0203f580(&normalized, &raw);
    *dest = normalized;
}
