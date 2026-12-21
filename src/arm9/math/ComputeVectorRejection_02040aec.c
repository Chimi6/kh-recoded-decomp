#include "nitro/types.h"
#include "nitro/fx_types.h"

extern fx32 VEC_DotProduct_01ff9e6c(const VecFx32 *a, const VecFx32 *b);
/* func_0203f4fc is defined in the value form. CodeWarrior passes the result's address in r0 either way,
   and this unit's form gives the ROM's code; other compilers declare the defining form and call it through
   func_0203f4fcInto. */
#if defined(__MWERKS__)
extern void func_0203f4fc(VecFx32 *out, const VecFx32 *v, fx32 scale);
#define func_0203f4fcInto func_0203f4fc
#else
extern VecFx32 func_0203f4fc(const VecFx32 *v, fx32 scale);
static inline void func_0203f4fcInto(VecFx32 *out, const VecFx32 *v, fx32 scale)
{
    *out = func_0203f4fc(v, scale);
}
#endif
extern void func_0203f4a8(VecFx32 *out, const VecFx32 *a, const VecFx32 *b);

void ComputeVectorRejection_02040aec(VecFx32 *out, const VecFx32 *a, const VecFx32 *b)
{
    fx32 dot = VEC_DotProduct_01ff9e6c(a, b);
    VecFx32 result;
    VecFx32 scaled;

    func_0203f4fcInto(&scaled, b, dot);
    func_0203f4a8(&result, a, &scaled);
    *out = result;
}
