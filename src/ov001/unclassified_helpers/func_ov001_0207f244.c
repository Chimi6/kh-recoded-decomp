#include "nitro/types.h"

extern u32 func_0202a1c4(void *block);

void
func_ov001_0207f244(int self)
{
    void *block = *(void **)(self + 0x18);

    if (block != 0) {
        func_0202a1c4(block);
        *(u32 *)(self + 0x18) = 0;
    }
}
