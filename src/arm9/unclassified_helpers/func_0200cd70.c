#include "nitro/types.h"

extern u32 func_0200c9d4(u32 ctx, u32 start, u32 end, u32 *out, u32 flag);
extern u32 func_0200c854(u32 ctx, u32 fallback, u32 value, u32 extra);

u32 func_0200cd70(u32 ctx, u32 fallback, u32 start, u32 end)
{
    u32 value = 0;
    u32 result = func_0200c9d4(ctx, start, end, &value, 1);

    if (result == 0) {
        result = func_0200c854(ctx, fallback, value, 0);
    }
    return result;
}
