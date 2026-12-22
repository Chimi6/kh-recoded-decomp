#include "nitro/types.h"

extern void DestroyTaskObject_0202a638(u32 handle);

void func_ov001_0206fbec(u32 context)
{
    u32 handle;

    DestroyTaskObject_0202a638(*(u32 *)(context + 0x418));
    DestroyTaskObject_0202a638(*(u32 *)(context + 0x414));
    DestroyTaskObject_0202a638(*(u32 *)(context + 0x41c));
    DestroyTaskObject_0202a638(*(u32 *)(context + 0x420));
    DestroyTaskObject_0202a638(*(u32 *)(context + 0x424));
    DestroyTaskObject_0202a638(*(u32 *)(context + 0x428));
    handle = *(u32 *)(context + 0x430);
    if (handle != 0) {
        DestroyTaskObject_0202a638(handle);
    }
    handle = *(u32 *)(context + 0x434);
    if (handle != 0) {
        DestroyTaskObject_0202a638(handle);
    }
    DestroyTaskObject_0202a638(*(u32 *)(context + 0x438));
}
