#include "nitro/types.h"

extern u32 ResizeExpandedHeapBlock_02013164(void *heap, void *block, u32 size);

u32 ResizeExpandedHeapBlockWithHeapRef_0202a280(void **heap, void *block, u32 size)
{
    return ResizeExpandedHeapBlock_02013164(*heap, block, size);
}
