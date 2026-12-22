#include "nitro/types.h"

extern void *DestroyTaskObject_0202a638(u32 unused);
extern u8 data_0205fea8[];

void func_02028bf4(void)
{
    DestroyTaskObject_0202a638(*(u32 *)(data_0205fea8 + 0x14));
    DestroyTaskObject_0202a638(*(u32 *)(data_0205fea8 + 0x18));
}
