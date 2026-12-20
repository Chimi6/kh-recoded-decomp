#include "nitro/types.h"

extern u16 GetCurrentSceneEntrySlotId_0206823c(void);
extern void SetSceneSlotResourceLoadingEnabled_02067d0c(int slot, BOOL arg);
extern void SetSceneSlotDrawingEnabled_02067cd0(int slot, BOOL arg);
extern void ResetSceneSlots_02067704(void);
extern void SetStageState_020bd980(int state, BOOL runNow);

void StageStateSetupSlots_020bf0cc(void)
{
    int last = GetCurrentSceneEntrySlotId_0206823c() - 1;
    int slot;

    for (slot = 0; slot < last; slot++) {
        SetSceneSlotResourceLoadingEnabled_02067d0c(slot, FALSE);
        SetSceneSlotDrawingEnabled_02067cd0(slot, FALSE);
    }
    SetSceneSlotResourceLoadingEnabled_02067d0c(last, TRUE);
    SetSceneSlotDrawingEnabled_02067cd0(last, TRUE);
    ResetSceneSlots_02067704();
    SetStageState_020bd980(1, FALSE);
}
