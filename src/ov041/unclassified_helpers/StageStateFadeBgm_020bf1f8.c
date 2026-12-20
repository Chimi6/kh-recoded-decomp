#include "nitro/types.h"

extern void BeginFieldScreenModeTransition_0206a72c(int arg);
extern void FadeBgmVolume_0204d9a8(int targetVolume, int frames);
extern void SetStageState_020bd980(int state, BOOL runNow);

void StageStateFadeBgm_020bf1f8(void)
{
    BeginFieldScreenModeTransition_0206a72c(2);
    FadeBgmVolume_0204d9a8(0x7f, 15);
    SetStageState_020bd980(4, TRUE);
}
