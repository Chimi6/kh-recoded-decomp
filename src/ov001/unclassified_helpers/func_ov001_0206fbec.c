#include "nitro/types.h"

extern void PXI_Init_0202a638(u32 handle);

void func_ov001_0206fbec(u32 context)
{
    u32 handle;

    PXI_Init_0202a638(*(u32 *)(context + 0x418));
    PXI_Init_0202a638(*(u32 *)(context + 0x414));
    PXI_Init_0202a638(*(u32 *)(context + 0x41c));
    PXI_Init_0202a638(*(u32 *)(context + 0x420));
    PXI_Init_0202a638(*(u32 *)(context + 0x424));
    PXI_Init_0202a638(*(u32 *)(context + 0x428));
    handle = *(u32 *)(context + 0x430);
    if (handle != 0) {
        PXI_Init_0202a638(handle);
    }
    handle = *(u32 *)(context + 0x434);
    if (handle != 0) {
        PXI_Init_0202a638(handle);
    }
    PXI_Init_0202a638(*(u32 *)(context + 0x438));
}
