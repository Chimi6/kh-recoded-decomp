#include "nitro/types.h"

typedef struct Ov028FieldState {
    s16 areaId;
    s16 posX;
    s16 posY;
    u16 flags;
    s8 mode;
} Ov028FieldState;

extern Ov028FieldState *gOv028FieldSceneWorkStorage_020bb380;

#define gOv028FieldState gOv028FieldSceneWorkStorage_020bb380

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
extern void SetFieldEntriesPaused_0206e444(s32 paused);
extern void SetMenuHighlight_0206c2f8(s32 highlight);
extern void PlaySoundChecked_0204d8d0(s32 channel, s32 soundId);
extern BOOL IsEntryFlag2Active_020642d0(s32 index);
extern void QueueOrUpdateSoundKind3_0204d7f4(s32 flags);
extern u32 GetPendingWorldEntryData_0206e644(void);
extern s32 GetMainBrightnessSetting_02029f48(void);
extern void AwardSlotLevelProgress_0206dfbc(s32 amount);
extern void AddRegionProgress_0206e074(s32 amount);

s32 PollFieldTransition_020ba97c(void)
{
    if (gOv028FieldState->flags & 0x4000) {
        SetFieldEntriesPaused_0206e444(1);
        SetMenuHighlight_0206c2f8(1);
        gOv028FieldState->flags |= 0x8000;
        return 14;
    }
    if (gOv028FieldState->flags & 0x12) {
        return -1;
    }
    if (gOv028FieldState->flags & 0x40) {
        PlaySoundChecked_0204d8d0(0, 0x4e);
        gOv028FieldState->flags |= 0x8000;
        return 13;
    }
    if (gOv028FieldState->mode >= 0) {
        return 9;
    }
    if (IsEntryFlag2Active_020642d0(0)) {
        gOv028FieldState->flags |= 0x10;
        QueueOrUpdateSoundKind3_0204d7f4(0x20);
        return 11;
    }
    if (GetPendingWorldEntryData_0206e644()) {
        gFieldSessionWork_020a0460->transitionFlags |= 0x10;
        SetFieldEntriesPaused_0206e444(1);
        SetMenuHighlight_0206c2f8(1);
        gOv028FieldState->flags |= 0x8000;
        return 8;
    }
    if (!GetMainBrightnessSetting_02029f48()) {
        if (gFieldSessionWork_020a0460->pendingExperience > 0) {
            AwardSlotLevelProgress_0206dfbc(gFieldSessionWork_020a0460->pendingExperience);
            gFieldSessionWork_020a0460->pendingExperience = 0;
        }
        if (gFieldSessionWork_020a0460->pendingRegionProgress > 0) {
            AddRegionProgress_0206e074((u8)gFieldSessionWork_020a0460->pendingRegionProgress);
            gFieldSessionWork_020a0460->pendingRegionProgress = 0;
        }
    }
    return -1;
}
