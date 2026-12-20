#include "nitro/types.h"
#include "nnsys/g2d.h"

#pragma opt_propagation off

#pragma opt_common_subs off

typedef struct Ov002PanelFontResource {
    NNSG2dFont font;
    void *buffer;
} Ov002PanelFontResource;

typedef struct Ov002PanelTextLayer {
    u8 reserved00[0x34];
} Ov002PanelTextLayer;

typedef struct Ov002PanelMessageResource {
    void *file;
    u8 reserved04[8];
} Ov002PanelMessageResource;

typedef struct Ov002PanelState {
    u8 pad_000[0x10];
    u8 active : 1;
    u8 modeDirty : 1;
    u8 mainBg3TextInitialized : 1;
    u8 mainBg2TextInitialized : 1;
    u8 subBg3TextInitialized : 1;
    u8 subBg2TextInitialized : 1;
    u8 pad_10_bits : 2;
    u8 stateFlags;
    u8 keyRepeat[0x1e];
    Ov002PanelFontResource fonts[2];
    Ov002PanelTextLayer textLayers[4];
    Ov002PanelMessageResource messageFiles[2];
} Ov002PanelState;

void ResetMainPanelGraphics_020629b8(void);

extern Ov002PanelState *gOv002ProfilePanelWork_0206c460;

#define gOv002PanelState gOv002ProfilePanelWork_0206c460

extern void *G2_GetBG0ScrPtr_02006de0(void);
extern void *G2_GetBG1ScrPtr_02006e34(void);
extern void *G2_GetBG2ScrPtr_02006e88(void);
extern void *G2_GetBG3ScrPtr_02006f80(void);
extern void *G2_GetBG0CharPtr_02007078(void);
extern void *G2_GetBG1CharPtr_020070cc(void);
extern void *G2_GetBG2CharPtr_02007120(void);
extern void *G2_GetBG3CharPtr_020071b0(void);
extern void MIi_CpuClearFast_01ff8740(u32 value, void *destination, u32 byteCount);
extern void InitOv002MainBg2TextLayer_02062504(NNSG2dFont *font);
extern void InitOv002MainBg3TextLayer_02062470(NNSG2dFont *font);

static inline void SetBg0Priority(u32 priority)
{
    volatile u16 *control = (volatile u16 *)0x04000008;
    u32 value = *control;
    value &= ~3;
    value |= priority;
    *control = value;
}

static inline void SetBg1Priority(u32 priority)
{
    volatile u16 *control = (volatile u16 *)0x0400000a;
    u32 value = *control;
    value &= ~3;
    value |= priority;
    *control = value;
}

static inline void SetBg2Priority(u32 priority)
{
    volatile u16 *control = (volatile u16 *)0x0400000c;
    u32 value = *control;
    value &= ~3;
    value |= priority;
    *control = value;
}

static inline void SetBg3Priority(u32 priority)
{
    volatile u16 *control = (volatile u16 *)0x0400000e;
    u32 value = *control;
    value &= ~3;
    value |= priority;
    *control = value;
}

void ResetMainPanelGraphics_020629b8(void)
{
    MIi_CpuClearFast_01ff8740(0, G2_GetBG0ScrPtr_02006de0(), 0x800);
    MIi_CpuClearFast_01ff8740(0, G2_GetBG1ScrPtr_02006e34(), 0x800);
    MIi_CpuClearFast_01ff8740(0, G2_GetBG2ScrPtr_02006e88(), 0x800);
    MIi_CpuClearFast_01ff8740(0, G2_GetBG3ScrPtr_02006f80(), 0x800);
    MIi_CpuClearFast_01ff8740(0, G2_GetBG0CharPtr_02007078(), 0x40);
    MIi_CpuClearFast_01ff8740(0, G2_GetBG1CharPtr_020070cc(), 0x40);
    MIi_CpuClearFast_01ff8740(0, G2_GetBG2CharPtr_02007120(), 0x40);
    MIi_CpuClearFast_01ff8740(0, G2_GetBG3CharPtr_020071b0(), 0x40);
    MIi_CpuClearFast_01ff8740(0xc0, (void *)0x07000000, 0x400);
    *(volatile u32 *)0x04000010 = 0;
    *(volatile u32 *)0x04000014 = 0;
    *(volatile u32 *)0x04000018 = 0;
    *(volatile u32 *)0x0400001c = 0;
    SetBg0Priority(1);
    SetBg1Priority(3);
    SetBg2Priority(2);
    SetBg3Priority(0);
    InitOv002MainBg2TextLayer_02062504(&gOv002PanelState->fonts[0].font);
    InitOv002MainBg3TextLayer_02062470(&gOv002PanelState->fonts[0].font);
    *(volatile u32 *)0x04000000 &= ~0xe000;
}
