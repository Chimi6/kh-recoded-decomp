#include "nitro/types.h"

extern void AllocatorAllocForFrmHeap_02013698(void);
extern void AllocatorFreeForUnitHeap_020136d0(void);
extern void FND_AllocateUnitHeapBlock_020136b0(void);
extern void func_020136ac(void);

void (*const data_02052edc[4])(void) = {
    FND_AllocateUnitHeapBlock_020136b0,
    AllocatorFreeForUnitHeap_020136d0,
    AllocatorAllocForFrmHeap_02013698,
    func_020136ac,
};
