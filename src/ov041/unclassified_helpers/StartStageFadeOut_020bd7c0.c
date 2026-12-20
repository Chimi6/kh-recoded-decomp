#include "nitro/types.h"
#include "nitro/fx.h"

extern void SetStageDrawLayer_020bd740(int layer);
extern fx32 FX_Div_01ff9c84(fx32 numer, fx32 denom);
extern void SetScreenFadeBrightnessStepFx12_0206a8c8(u32 value);
extern void BeginScreenFadeOut_0206a7c0(int mode);
extern void StopStageBrightnessFade_020bcd58(void);
extern void SetStageState_020bd980(int state, BOOL runNow);

void StartStageFadeOut_020bd7c0(void)
{
    SetStageDrawLayer_020bd740(0x100);
    SetScreenFadeBrightnessStepFx12_0206a8c8(FX_Div_01ff9c84(16 * FX32_ONE, 64 * FX32_ONE));
    BeginScreenFadeOut_0206a7c0(2);
    StopStageBrightnessFade_020bcd58();
    SetStageState_020bd980(0x15, 0);
}
