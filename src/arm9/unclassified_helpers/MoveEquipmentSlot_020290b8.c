#include "nitro/types.h"

typedef struct EquipmentRecordEntry {
    u16 kind : 2;
    u16 flags : 3;
    u16 levelProgress : 11;
    u16 active : 1;
    u16 level : 7;
    u16 category : 8;
} EquipmentRecordEntry;

typedef struct EquipmentSlotWork {
    s32 state;
    u32 limit;
    EquipmentRecordEntry entry;
} EquipmentSlotWork;

typedef union SlotHandlePair {
    u32 packed;
    struct {
        u16 first;
        u16 second;
    } handles;
} SlotHandlePair;

typedef struct InventorySlotData {
    u8 itemCounts[0x390];
    u8 extraSlotCount;
    u8 unknown391[0x4ac - 0x391];
    SlotHandlePair slotHandles[8];
} InventorySlotData;

typedef struct SlotSaveData {
    u8 unknown0000[0x28d8];
    InventorySlotData inventory;
} SlotSaveData;

extern SlotSaveData *gSaveIoStateDataTail_0205fe0c;
extern EquipmentSlotWork gEquipmentSlotWork_0205ffc8[];
extern void func_01ff8dc8(const void *source, void *destination, u32 size);

void MoveEquipmentSlot_020290b8(int sourceSlot, int destinationSlot)
{
    if (sourceSlot == destinationSlot) {
        return;
    }

    InventorySlotData *inventory = &gSaveIoStateDataTail_0205fe0c->inventory;
    int distance = sourceSlot < destinationSlot
        ? destinationSlot - sourceSlot : sourceSlot - destinationSlot;
    int sourceWorkIndex = sourceSlot * 2;
    int destinationWorkIndex = destinationSlot * 2;
    u32 savedHandles = inventory->slotHandles[sourceSlot].packed;
    u32 sourceWorkByteOffset = sourceWorkIndex * sizeof(EquipmentSlotWork);
    EquipmentSlotWork savedFirst = *(EquipmentSlotWork *)(
        (u8 *)gEquipmentSlotWork_0205ffc8 + sourceWorkByteOffset);
    EquipmentSlotWork savedSecond = *(EquipmentSlotWork *)(
        (u8 *)gEquipmentSlotWork_0205ffc8 + sourceWorkByteOffset + sizeof(EquipmentSlotWork));
    u32 *moveHandles;
    EquipmentSlotWork *moveWork;
    int direction;

    if (sourceSlot < destinationSlot) {
        moveHandles = &inventory->slotHandles[sourceSlot + 1].packed;
        moveWork = &gEquipmentSlotWork_0205ffc8[sourceWorkIndex + 2];
        direction = -1;
    } else {
        moveHandles = &inventory->slotHandles[destinationSlot].packed;
        moveWork = &gEquipmentSlotWork_0205ffc8[destinationWorkIndex];
        direction = 1;
    }

    func_01ff8dc8(moveHandles, moveHandles + direction, distance * sizeof(u32));
    func_01ff8dc8(moveWork, moveWork + direction * 2,
                 distance * (2 * sizeof(EquipmentSlotWork)));

    const EquipmentSlotWork *savedFirstSource = &savedFirst;
    inventory->slotHandles[destinationSlot].packed = savedHandles;
    u32 destinationWorkByteOffset = destinationWorkIndex * sizeof(EquipmentSlotWork);
    *(EquipmentSlotWork *)((u32)gEquipmentSlotWork_0205ffc8 + destinationWorkByteOffset) = *savedFirstSource;
    destinationWorkByteOffset += sizeof(EquipmentSlotWork);
    *(EquipmentSlotWork *)(destinationWorkByteOffset + (u32)gEquipmentSlotWork_0205ffc8) = savedSecond;
}
