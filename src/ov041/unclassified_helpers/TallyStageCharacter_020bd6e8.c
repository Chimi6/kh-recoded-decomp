#include "nitro/types.h"

typedef struct FieldProgressState {
    u8 reserved0000[0x214];
    u32 sceneFlags;
    u8 reserved0218[0x2772 - 0x218];
    s16 pendingRegionProgress;
    s32 pendingExperience;
    u8 reserved2778[0x27b6 - 0x2778];
    u8 transitionFlags;
} FieldProgressState;

extern FieldProgressState *gFieldSessionWork_020a0460;
extern u8 LookupMovieCharacterValue_020bb2fc(int id);
extern BOOL AddClampedGlobalPackedBits_0202737c(u32 bitOffset, u32 bitCount, u32 amount, u32 maximum);
extern void SetGlobalPackedBit_02027320(int bitIndex);

void TallyStageCharacter_020bd6e8(int character, BOOL counted)
{
    int slot = LookupMovieCharacterValue_020bb2fc(character);
    int progress;

    if (slot == 0x28) {
        return;
    }
    progress = 1;
    AddClampedGlobalPackedBits_0202737c(slot * 17 + 0x680, 17, 1, 99999);
    if (!counted) {
        progress = 0;
    }
    gFieldSessionWork_020a0460->pendingRegionProgress += (s16)progress;
    if (character == 0x1a) {
        SetGlobalPackedBit_02027320(0xbe5);
    }
}
