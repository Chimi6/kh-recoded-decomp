#include "nitro/types.h"

extern void *PXI_InitFifo(void *data, u16 dataSize, void *callback);

void *PXI_Init_02074e74(void *data, u16 dataSize, void *callback) {
    return PXI_InitFifo(data, dataSize, callback);
}
