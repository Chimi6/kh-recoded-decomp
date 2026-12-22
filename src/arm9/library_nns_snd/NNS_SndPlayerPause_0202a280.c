#include "nitro/types.h"

extern u32 NNSi_SndPlayerPause(void *heap, void *block, u32 size);

u32 NNS_SndPlayerPause_0202a280(void **heap, void *block, u32 size)
{
    return NNSi_SndPlayerPause(*heap, block, size);
}
