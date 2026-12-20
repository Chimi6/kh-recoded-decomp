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

void ResetSubPanelGraphics_02062b10(void);

extern Ov002PanelState *gOv002ProfilePanelWork_0206c460;

#define gOv002PanelState gOv002ProfilePanelWork_0206c460

extern void *G2S_GetBG0ScrPtr_02006e14(void);
extern void *G2S_GetBG1ScrPtr_02006e68(void);
extern void *G2S_GetBG2ScrPtr_02006f0c(void);
extern void *G2S_GetBG3ScrPtr_02007004(void);
extern void *G2S_GetBG0CharPtr_020070ac(void);
extern void *G2S_GetBG1CharPtr_02007100(void);
extern void *G2S_GetBG2CharPtr_02007170(void);
extern void *G2S_GetBG3CharPtr_02007208(void);
extern void MIi_CpuClearFast_01ff8740(u32 value, void *destination, u32 byteCount);
extern void CreatePanelTextLayer6_02062638(NNSG2dFont *font);
extern void CreatePanelTextLayer_020625a0(NNSG2dFont *font);

static inline void SetBg0Priority(u32 priority)
{
    volatile u16 *control = (volatile u16 *)0x04001008;
    u32 value = *control;
    value &= ~3;
    value |= priority;
    *control = value;
}

static inline void SetBg1Priority(u32 priority)
{
    volatile u16 *control = (volatile u16 *)0x0400100a;
    u32 value = *control;
    value &= ~3;
    value |= priority;
    *control = value;
}

static inline void SetBg2Priority(u32 priority)
{
    volatile u16 *control = (volatile u16 *)0x0400100c;
    u32 value = *control;
    value &= ~3;
    value |= priority;
    *control = value;
}

static inline void SetBg3Priority(u32 priority)
{
    volatile u16 *control = (volatile u16 *)0x0400100e;
    u32 value = *control;
    value &= ~3;
    value |= priority;
    *control = value;
}

void ResetSubPanelGraphics_02062b10(void)
{
    MIi_CpuClearFast_01ff8740(0, G2S_GetBG0ScrPtr_02006e14(), 0x800);
    MIi_CpuClearFast_01ff8740(0, G2S_GetBG1ScrPtr_02006e68(), 0x800);
    MIi_CpuClearFast_01ff8740(0, G2S_GetBG2ScrPtr_02006f0c(), 0x800);
    MIi_CpuClearFast_01ff8740(0, G2S_GetBG3ScrPtr_02007004(), 0x800);
    MIi_CpuClearFast_01ff8740(0, G2S_GetBG0CharPtr_020070ac(), 0x40);
    MIi_CpuClearFast_01ff8740(0, G2S_GetBG1CharPtr_02007100(), 0x40);
    MIi_CpuClearFast_01ff8740(0, G2S_GetBG2CharPtr_02007170(), 0x40);
    MIi_CpuClearFast_01ff8740(0, G2S_GetBG3CharPtr_02007208(), 0x40);
    MIi_CpuClearFast_01ff8740(0xc0, (void *)0x07000400, 0x400);
    *(volatile u32 *)0x04001010 = 0;
    *(volatile u32 *)0x04001014 = 0;
    *(volatile u32 *)0x04001018 = 0;
    *(volatile u32 *)0x0400101c = 0;
    SetBg0Priority(1);
    SetBg1Priority(3);
    SetBg2Priority(2);
    SetBg3Priority(0);
    CreatePanelTextLayer6_02062638(&gOv002PanelState->fonts[0].font);
    CreatePanelTextLayer_020625a0(&gOv002PanelState->fonts[0].font);
    *(volatile u32 *)0x04001000 &= ~0xe000;
}
