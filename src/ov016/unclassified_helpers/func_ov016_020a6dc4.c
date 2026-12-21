#include "nitro/types.h"

extern u32 func_ov001_02087224(u32 param1, u32 param2);
extern int func_ov016_020a5130();

int func_ov016_020a6dc4(u32 unused1, u32 unused2, u32 param3, u32 param4)
{
    u32 context;

    context = func_ov001_02087224(unused1, unused2);
    return func_ov016_020a5130(context, param3, param4);
}
