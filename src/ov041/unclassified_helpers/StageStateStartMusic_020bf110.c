#include "nitro/types.h"

extern s32 UpdateMenuItemLoading_02067750(void);
extern BOOL IsSceneState1_0204d6d8(void);
extern BOOL IsSceneState4_0204d6fc(void);
extern void LoadFadeModel_020bb50c(int mode);
extern void InvokeSceneCallback_020677fc(void);
extern int GetCurrentSceneEntryIndex_02067ed4(void);
extern int GetSlotEntryValue_02068000(int index);
extern int GetMenuItemValue_0206802c(int index);
extern void SetCachedSoundParams_0204dcec(u32 param1, u32 param2, u16 param3);
extern void ForwardToActiveService_02087ee8(void);
extern void SetStageState_020bd980(int state, BOOL runNow);

void StageStateStartMusic_020bf110(void)
{
    int slotValue;

    if (UpdateMenuItemLoading_02067750() && !IsSceneState1_0204d6d8() && !IsSceneState4_0204d6fc()) {
        LoadFadeModel_020bb50c(1);
        InvokeSceneCallback_020677fc();
        slotValue = GetSlotEntryValue_02068000(GetCurrentSceneEntryIndex_02067ed4());
        SetCachedSoundParams_0204dcec(slotValue, GetMenuItemValue_0206802c(GetCurrentSceneEntryIndex_02067ed4()), 0x7f);
        ForwardToActiveService_02087ee8();
        SetStageState_020bd980(2, TRUE);
    }
}
