#include "nitro/types.h"

typedef struct SlotPair {
    u16 first;
    u16 second;
} SlotPair;

typedef struct SaveData {
    u8 unknown0000[0x2c68];
    u8 extraSlotCount;
    u8 unknown2c69[0x2d84 - 0x2c69];
    SlotPair slotPairs[8];
} SaveData;

extern SaveData *gSaveIoStateDataTail_0205fe0c;
extern u16 GetPrimaryRecordCount_020291b4(void);

static inline BOOL IsPrimaryHandle(u32 handle)
{
    BOOL valid = FALSE;
    if (handle >= 0x200 && handle < 0x458) {
        valid = TRUE;
    }
    return valid;
}

static inline int ReadPairHandle(SaveData *save, int slot, BOOL secondary)
{
    if (secondary) {
        return save->slotPairs[slot].second;
    }
    return save->slotPairs[slot].first;
}

static inline void AccumulateSlotPair(u32 first, u32 second,
                                     int *occupiedCount, BOOL *unpaired)
{
    *occupiedCount += IsPrimaryHandle(first) ? 1 : 0;
    *occupiedCount += IsPrimaryHandle(second) ? 1 : 0;
    if (first != 0xffff && second == 0xffff) {
        *unpaired = TRUE;
    }
}

BOOL SlotMenu_HasUnpairedSlotAndStock_020c50e8(void *unusedMenu)
{
    SaveData *save = gSaveIoStateDataTail_0205fe0c;
    int occupiedCount;
    int slotCount;
    int slot;
    BOOL unpaired;

    slotCount = save->extraSlotCount + 3;
    unpaired = FALSE;
    occupiedCount = slot = 0;

    for (; slot < slotCount; slot++) {
        AccumulateSlotPair(ReadPairHandle(save, slot, FALSE),
                           ReadPairHandle(save, slot, TRUE),
                           &occupiedCount, &unpaired);
    }
    if (unpaired) {
        unpaired = occupiedCount < GetPrimaryRecordCount_020291b4() ? TRUE : FALSE;
    }
    return unpaired;
}
