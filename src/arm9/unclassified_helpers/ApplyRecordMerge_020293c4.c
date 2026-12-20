#include "nitro/types.h"

typedef struct RecordEntry {
    u16 kind : 2;
    u16 variant : 3;
    u16 levelProgress : 11;
    u16 active : 1;
    u16 level : 7;
    u16 category : 8;
} RecordEntry;

typedef struct RecordMergeResult {
    u16 firstIndex;
    u16 secondIndex;
    RecordEntry result;
} RecordMergeResult;

typedef struct RecordSaveData {
    u8 unknown0000[0x28d8];
    u8 itemCounts[0x390];
    u8 extraSlotCount;
    u8 unknown2c69[0x2e00 - 0x2c69];
    RecordEntry records[600];
} RecordSaveData;

typedef struct RecordCounterState {
    u16 categoryCounts[0x80];
    u16 totalCount;
    u16 capacity;
} RecordCounterState;

extern RecordSaveData *gSaveIoStateDataTail_0205fe0c;
extern RecordCounterState gRuntimeRecordCategoryCounters_0205fec4;
extern void InitActiveRecordEntryFromTemplate_02028dc4(u16 *destination, const void *source);
extern void SetFlagAndBumpCounter_02028dec(u8 *flag);

int ApplyRecordMerge_020293c4(const RecordMergeResult *merge)
{
    RecordEntry *records = gSaveIoStateDataTail_0205fe0c->records;
    u16 *counts = gRuntimeRecordCategoryCounters_0205fec4.categoryCounts;
    u32 firstByteOffset = merge->firstIndex * sizeof(RecordEntry);
    RecordEntry *first = (RecordEntry *)((u8 *)records + firstByteOffset);

    --counts[first->category];
    InitActiveRecordEntryFromTemplate_02028dc4((u16 *)first, &merge->result);
    first->levelProgress = merge->result.levelProgress;

    ++counts[merge->result.category];
    u16 newCategory = merge->result.category;
    newCategory = (u8)newCategory;
    SetFlagAndBumpCounter_02028dec(&gSaveIoStateDataTail_0205fe0c->itemCounts[newCategory]);

    RecordEntry *second = &gSaveIoStateDataTail_0205fe0c->records[merge->secondIndex];
    --counts[second->category];
    --gRuntimeRecordCategoryCounters_0205fec4.totalCount;
    second->active = 0;
    return merge->firstIndex;
}
