#include "nitro/types.h"

typedef struct CardTransferThreadBlock CardTransferThreadBlock;

typedef int (*SaveIoCallback)(int slot);

typedef struct SaveGameData {
    u8 unknown0000[0x28c8];
    u32 playTimeSeconds;
    u8 unknown28cc[0x3760 - 0x28cc];
} SaveGameData;

typedef struct SaveSlotBuffer {
    u32 signature;
    u8 digest[20];
    SaveGameData data;
    u8 padding3778[0x3c18 - 0x3778];
} SaveSlotBuffer;

typedef struct SaveIoState {
    u8 blockCounter;
    u8 slot;
    u16 lockId;
    CardTransferThreadBlock *thread;
    SaveSlotBuffer *buffer;
    SaveGameData *save;
    SaveIoCallback doneCallback;
    s32 result;
    u64 startTick;
} SaveIoState;

extern SaveIoState gSaveIoStatePrefix_0205fe00;

int BeginSaveSlotWrite_02027110(int slot);

enum {
    SAVE_CLOCK_HZ = 33514000,
    SAVE_TICKS_PER_SECOND = 523656,
    SAVE_MAX_PLAY_TIME_SECONDS = 3599999,
    SAVE_AREA_OFFSET = 0x20
};

#define SAVE_SLOT_SIGNATURE 0xc3f793a3U

extern void CARD_UnlockBackup_020091ac(int lockId);
extern void CardUnlockAfterKeyShare_020091b8(int lockId);
extern void IncrementBusyCounter_020254a8(void);
extern void DecrementBusyCounterIfPositive_02025494(void);
extern int ReadCardBackupSync_02026b00(u32 source, void *destination, u32 size);
extern u64 OS_GetTick_02003fd4(void);
extern void ComputeHash_0200d9b0(void *digest, const void *data, u32 size);
extern void EmitCommandVariantA_02026c6c(u32 destination, const void *source, u32 size);

int BeginSaveSlotWrite_02027110(int slot)
{
    u8 probe;

    CARD_UnlockBackup_020091ac((u16)gSaveIoStatePrefix_0205fe00.lockId);
    IncrementBusyCounter_020254a8();
    if (ReadCardBackupSync_02026b00(0, &probe, 1) != 0) {
        CardUnlockAfterKeyShare_020091b8((u16)gSaveIoStatePrefix_0205fe00.lockId);
        DecrementBusyCounterIfPositive_02025494();
        return 0;
    }

    u64 elapsed = OS_GetTick_02003fd4() - gSaveIoStatePrefix_0205fe00.startTick;
    gSaveIoStatePrefix_0205fe00.save->playTimeSeconds += (elapsed * 64) / SAVE_CLOCK_HZ;
    if (gSaveIoStatePrefix_0205fe00.save->playTimeSeconds > SAVE_MAX_PLAY_TIME_SECONDS) {
        gSaveIoStatePrefix_0205fe00.save->playTimeSeconds = SAVE_MAX_PLAY_TIME_SECONDS;
    }
    gSaveIoStatePrefix_0205fe00.startTick += elapsed - elapsed % SAVE_TICKS_PER_SECOND;

    ComputeHash_0200d9b0(gSaveIoStatePrefix_0205fe00.buffer->digest, &gSaveIoStatePrefix_0205fe00.buffer->data,
                sizeof(gSaveIoStatePrefix_0205fe00.buffer->data));
    gSaveIoStatePrefix_0205fe00.buffer->signature = SAVE_SLOT_SIGNATURE;
    gSaveIoStatePrefix_0205fe00.blockCounter = 0;
    gSaveIoStatePrefix_0205fe00.slot = slot;
    EmitCommandVariantA_02026c6c((gSaveIoStatePrefix_0205fe00.slot * 2) * sizeof(SaveSlotBuffer) + SAVE_AREA_OFFSET,
                        gSaveIoStatePrefix_0205fe00.buffer, sizeof(SaveSlotBuffer));
    return 1;
}
