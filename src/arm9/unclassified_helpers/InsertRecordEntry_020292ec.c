#include "nitro/types.h"

#pragma opt_dead_assignments off

typedef struct RecordEntry {
    u16 kind : 2;
    u16 variant : 3;
    u16 levelProgress : 11;
    union {
        u16 flags;
        struct {
            u16 active : 1;
            u16 level : 7;
            u16 category : 8;
        };
    };
} RecordEntry;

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

typedef union RecordCounterStorage {
    RecordCounterState fields;
    u16 words[0x82];
} RecordCounterStorage;

extern RecordSaveData *gSaveIoStateDataTail_0205fe0c;
extern RecordCounterStorage gRuntimeRecordCategoryCounters_0205fec4;
extern void SetFlagAndBumpCounter_02028dec(u8 *flag);
extern void InitActiveRecordEntryFromTemplate_02028dc4(u16 *destination, const void *source);

s16 InsertRecordEntry_020292ec(const RecordEntry *source)
{
    u16 category = source->category;
    RecordSaveData *save = gSaveIoStateDataTail_0205fe0c;
    u16 *totalCounter = gRuntimeRecordCategoryCounters_0205fec4.words;
    totalCounter += 0x80;
    RecordEntry *entry = save->records;
    u16 *categoryCounter = (u16 *)((u8 *)&gRuntimeRecordCategoryCounters_0205fec4 + category * sizeof(u16));
    RecordEntry *end = entry + 600;

    u8 *ownedFlag = &save->itemCounts[(u8)category];
    u16 index = 0;

    SetFlagAndBumpCounter_02028dec(ownedFlag);
    if (gRuntimeRecordCategoryCounters_0205fec4.fields.totalCount >= gRuntimeRecordCategoryCounters_0205fec4.fields.capacity) {
        return 0;
    }
    do {
        if (!entry->active) {
            InitActiveRecordEntryFromTemplate_02028dc4((u16 *)entry, source);
            break;
        }
        ++index;
        ++entry;
    } while (entry < end);
    ++*totalCounter;
    ++*categoryCounter;
    return (s16)index;
}
