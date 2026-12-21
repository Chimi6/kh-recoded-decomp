#include "nitro/types.h"

extern u32 data_ov001_020a04ac;
extern void func_0202a1c4(void *block);

void func_ov001_02074cc0(void)
{
    u32 context;
    s32 index;
    void *block;

    context = data_ov001_020a04ac;
    block = *(void **)(context + 0x18);
    if (block != 0) {
        func_0202a1c4(block);
    }
    block = *(void **)(context + 0x1c);
    if (block != 0) {
        func_0202a1c4(block);
    }
    block = *(void **)(context + 0x20);
    if (block != 0) {
        func_0202a1c4(block);
    }
    index = 0;
    do {
        block = *(void **)(context + index * 4);
        if (block != 0) {
            func_0202a1c4(block);
        }
        block = *(void **)(context + index * 4 + 0xc);
        if (block != 0) {
            func_0202a1c4(block);
        }
        index = index + 1;
    } while (index < 3);
    *(u32 *)(context + 0x28) = 0;
    data_ov001_020a04ac = 0;
}
