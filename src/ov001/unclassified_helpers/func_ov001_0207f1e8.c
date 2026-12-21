#include "nitro/types.h"

extern u32 func_0202a1c4(void *block);

void
func_ov001_0207f1e8(int self)
{
    int work = *(int *)(self + 8);
    void *block;

    block = *(void **)(work + 0x58);
    if (block != 0) {
        func_0202a1c4(block);
        *(u32 *)(work + 0x58) = 0;
    }
    block = *(void **)(work + 0x60);
    if (block != 0) {
        func_0202a1c4(block);
        *(u32 *)(work + 0x60) = 0;
    }
}
