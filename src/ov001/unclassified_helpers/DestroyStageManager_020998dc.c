#include "nitro/types.h"

typedef struct HeapRecord {
    void *heap;
    u32 allocator[4];
} HeapRecord;

extern HeapRecord *CreateHeapRecord(HeapRecord *record, void *memory, u32 size);
extern void NNS_SndPlayerPause_0202a168(HeapRecord *record);

struct NnsFndHeapHead;

extern u32 ResizeExpandedHeapBlock(struct NnsFndHeapHead *heap, void *memoryBlock,
                                   u32 requestedBytes);
extern u32 ResizeExpandedHeapBlockWithHeapRef(HeapRecord *record, void *memoryBlock,
                                              u32 requestedBytes);

typedef struct StageHeapBlock {
    void *memory;
    HeapRecord record;
    HeapRecord *activeRecord;
} StageHeapBlock;

typedef struct StageHeapScope {
    StageHeapBlock blocks[2];
    HeapRecord *savedHeap;
} StageHeapScope;

typedef struct StageManagerMemory {
    u32 flags;
    u8 reserved004[0x208 - 4];
    void *links;
    void *linkFlags;
    void *events;
    u8 reserved214[0x18d7c - 0x214];
    void *eventPool;
    void *pools[8];
    u8 reserved18da0[0x18dfc - 0x18da0];
    void *messageA;
    void *messageB;
    u8 reserved18e04[8];
    void *messageC;
    void *messageD;
    StageHeapScope heapScope;
} StageManagerMemory;

extern StageManagerMemory *gStageManager_020a0508;
extern void DestroyStageManager_020998dc(void);
extern void RemoveTaggedListEntries_0206c720(void (*callback)(void));
extern void DrawVisibleStageQuads_02099a84(void);
extern void ShutdownStageManager_0209b650(void);
extern HeapRecord *Heap_GetCurrent_0202a158(void);
extern HeapRecord *SetDefaultHeap_0202a134(HeapRecord *heap);
extern void StackAlloc_FreeIfSetB_0208f0b0(void *pool);
extern void ZeroHalfThenFree_0202cd78(void *file);
extern void NNSi_FndFreeFromDefaultHeap_0202a1c4(void *memory);

static inline void PushStageHeap(void)
{
    StageManagerMemory *manager = gStageManager_020a0508;
    if (manager != NULL && &manager->heapScope != NULL && manager->heapScope.savedHeap == NULL) {
        manager->heapScope.savedHeap = Heap_GetCurrent_0202a158();
        SetDefaultHeap_0202a134(manager->heapScope.blocks[0].activeRecord);
    }
}

static inline void PopStageHeap(void)
{
    StageManagerMemory *manager = gStageManager_020a0508;
    if (manager != NULL && &manager->heapScope != NULL && manager->heapScope.savedHeap != NULL) {
        SetDefaultHeap_0202a134(manager->heapScope.savedHeap);
        manager->heapScope.savedHeap = NULL;
    }
}

void DestroyStageManager_020998dc(void)
{
    StageManagerMemory *manager = gStageManager_020a0508;
    s32 i;
    if (manager == NULL) {
        return;
    }
    if (manager->flags & 0x80000000) {
        RemoveTaggedListEntries_0206c720(DrawVisibleStageQuads_02099a84);
        manager->flags &= 0x7fffffff;
    }

    ShutdownStageManager_0209b650();
    PushStageHeap();
    StackAlloc_FreeIfSetB_0208f0b0(manager->eventPool);
    StackAlloc_FreeIfSetB_0208f0b0(manager->pools[0]);
    StackAlloc_FreeIfSetB_0208f0b0(manager->pools[1]);
    StackAlloc_FreeIfSetB_0208f0b0(manager->pools[2]);
    StackAlloc_FreeIfSetB_0208f0b0(manager->pools[4]);
    StackAlloc_FreeIfSetB_0208f0b0(manager->pools[5]);
    StackAlloc_FreeIfSetB_0208f0b0(manager->pools[6]);
    StackAlloc_FreeIfSetB_0208f0b0(manager->pools[7]);
    PopStageHeap();
    if (manager->messageA != NULL) {
        ZeroHalfThenFree_0202cd78(manager->messageA);
        manager->messageA = NULL;
    }
    if (manager->messageB != NULL) {
        ZeroHalfThenFree_0202cd78(manager->messageB);
        manager->messageB = NULL;
    }
    if (manager->messageC != NULL) {
        ZeroHalfThenFree_0202cd78(manager->messageC);
        manager->messageC = NULL;
    }
    if (manager->messageD != NULL) {
        ZeroHalfThenFree_0202cd78(manager->messageD);
        manager->messageD = NULL;
    }
    if (gStageManager_020a0508->events != NULL) {
        NNSi_FndFreeFromDefaultHeap_0202a1c4(gStageManager_020a0508->events);
        gStageManager_020a0508->events = NULL;
    }
    if (gStageManager_020a0508->links != NULL) {
        NNSi_FndFreeFromDefaultHeap_0202a1c4(gStageManager_020a0508->links);
        gStageManager_020a0508->links = NULL;
    }
    if (gStageManager_020a0508->linkFlags != NULL) {
        NNSi_FndFreeFromDefaultHeap_0202a1c4(gStageManager_020a0508->linkFlags);
        gStageManager_020a0508->linkFlags = NULL;
    }

    for (i = 0; i < 2; i++) {
        if (manager->heapScope.blocks[i].activeRecord != NULL) {
            NNS_SndPlayerPause_0202a168(manager->heapScope.blocks[i].activeRecord);
            manager->heapScope.blocks[i].activeRecord = NULL;
        }
        if (manager->heapScope.blocks[i].memory != NULL) {
            NNSi_FndFreeFromDefaultHeap_0202a1c4(manager->heapScope.blocks[i].memory);
            manager->heapScope.blocks[i].memory = NULL;
        }
    }
    gStageManager_020a0508 = NULL;
}
