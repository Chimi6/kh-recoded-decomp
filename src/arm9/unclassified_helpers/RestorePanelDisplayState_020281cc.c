#include "nitro/types.h"

typedef struct PanelDisplayState {
    u8 unknown00[0x9c];
    s32 savedMainBrightness;
    s32 savedSubBrightness;
    u32 savedVisiblePlanes;
    u32 savedVisibleWindows;
    u32 savedBg3Priority;
    u8 unknownb0[0xc0 - 0xb0];
    s32 fadeEngine;
    s32 fadePending;
} PanelDisplayState;

extern PanelDisplayState *gPanelState_0205fe24;
extern char sMain_PoffRefresh_02055f54[];
extern void G2x_SetBlendBrightness_0200686c(u32 registerAddress, int planes, int brightness);
extern void G2x_SetBlendAlpha_02006850(u32 *registerAddress, u32 firstPlanes,
                             u32 secondPlanes, u32 firstWeight, u32 secondWeight);
extern void GXx_SetMasterBrightness__02006748(u16 *registerAddress, int brightness);
extern int GetFieldSessionState_02063a38(void);
extern void NotifyBothOrOne_02001154(u32 mask, const char *name, int index);

#define REG_DISPCNT (*(vu32 *)0x04000000)
#define REG_SUB_DISPCNT (*(vu32 *)0x04001000)
#define REG_BG3CNT (*(vu16 *)0x0400000e)

static inline u32 GetMainVisiblePlanes(void)
{
    return (REG_DISPCNT & 0x1f00) >> 8;
}

static inline u32 GetSubVisiblePlanes(void)
{
    return (REG_SUB_DISPCNT & 0x1f00) >> 8;
}

static inline void SetBg3Priority(int priority)
{
    REG_BG3CNT = (u16)((REG_BG3CNT & ~3) | priority);
}

void RestorePanelDisplayState_020281cc(void)
{
    volatile PanelDisplayState *panel = gPanelState_0205fe24;

    switch (panel->fadeEngine) {
    case 1:
        G2x_SetBlendBrightness_0200686c(0x04000050, GetMainVisiblePlanes(), 0);
        break;
    case 2:
        G2x_SetBlendBrightness_0200686c(0x04001050, GetSubVisiblePlanes(), 0);
        break;
    case 3:
        G2x_SetBlendBrightness_0200686c(0x04000050, GetMainVisiblePlanes(), 0);
        G2x_SetBlendBrightness_0200686c(0x04001050, GetSubVisiblePlanes(), 0);
        break;
    }

    panel->fadeEngine = 3;
    if (GetFieldSessionState_02063a38() == 8) {
        G2x_SetBlendAlpha_02006850((u32 *)0x04000050, 1, 0x22, 0, 16);
    }
    if (GetFieldSessionState_02063a38() == 8) {
        SetBg3Priority(panel->savedBg3Priority);
    }
    REG_DISPCNT = (REG_DISPCNT & ~0x1f00) | (panel->savedVisiblePlanes << 8);
    REG_DISPCNT = (REG_DISPCNT & ~0xe000) | (panel->savedVisibleWindows << 13);
    GXx_SetMasterBrightness__02006748((u16 *)0x0400006c, panel->savedMainBrightness);
    NotifyBothOrOne_02001154(1, sMain_PoffRefresh_02055f54, -1);
    panel->fadePending = 0;
}
