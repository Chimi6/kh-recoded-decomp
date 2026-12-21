#include "nitro/types.h"

extern void func_ov001_020715ac(u32 object);
extern void NNSi_FndFreeFromDefaultHeap_0202a1c4(void *block);

extern u32 g_activeContext_020a04c4;

void func_ov001_0207a4a0(void)
{
    u32 context;
    u32 object;

    context = g_activeContext_020a04c4;
    object = *(u32 *)(g_activeContext_020a04c4 + 0xd4);
    if (object != 0) {
        func_ov001_020715ac(object);
        *(u32 *)(context + 0xd4) = 0;
    }
    NNSi_FndFreeFromDefaultHeap_0202a1c4((void *)*(u32 *)(context + 0xd0));
    g_activeContext_020a04c4 = 0;
}
