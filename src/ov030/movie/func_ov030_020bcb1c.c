#include "nitro/types.h"

extern void func_ov021_020aeb28(u32 group);
extern void func_ov056_020d7f18(u32 arg);

void func_ov030_020bcb1c(u32 base)
{
    func_ov021_020aeb28(base);
    func_ov056_020d7f18(base + 0x18c);
}
