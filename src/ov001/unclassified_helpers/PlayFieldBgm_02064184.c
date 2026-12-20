#include "nitro/types.h"

#define GetCurrentFieldAreaIndex GetCurrentSceneEntryIndex_02067ed4
#define GetAreaNormalBgm GetSceneEntryPrimaryBgmId_02068094
#define GetAreaBattleBgm GetSceneEntrySecondaryBgmId_020680b0
#define QueueBgmTrackChange QueueSoundKind4_0204d8b8

typedef struct FieldBgmState {
    s8 mode;
    u8 track;
} FieldBgmState;

typedef struct FieldSession {
    u8 unknown00[0x27f8];
    FieldBgmState bgm;
} FieldSession;

enum { FIELD_BGM_NORMAL = 2 };

extern FieldSession *gFieldSessionWork_020a0460;
extern int GetCurrentFieldAreaIndex(void);
extern u8 GetAreaNormalBgm(int areaIndex);
extern u8 GetAreaBattleBgm(int areaIndex);
extern int QueueBgmTrackChange(int track, int fadeFrames);
extern u32 SetScriptBgmSelection_02025948(u32 value);

void PlayFieldBgm_02064184(BOOL useBattleTrack, int fadeFrames)
{
    FieldBgmState *bgm = &gFieldSessionWork_020a0460->bgm;

    if (useBattleTrack) {
        bgm->track = GetAreaBattleBgm(GetCurrentFieldAreaIndex());
        if (fadeFrames < 0) {
            fadeFrames = 30;
        }
        QueueBgmTrackChange(bgm->track, fadeFrames);
        bgm->mode = FIELD_BGM_NORMAL;
    } else {
        bgm->track = GetAreaNormalBgm(GetCurrentFieldAreaIndex());
        if (fadeFrames < 0) {
            fadeFrames = 30;
        }
        QueueBgmTrackChange(bgm->track, fadeFrames);
        bgm->mode = FIELD_BGM_NORMAL;
    }
    SetScriptBgmSelection_02025948(~0U);
}
