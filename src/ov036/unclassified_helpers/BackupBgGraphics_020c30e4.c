#include "nitro/types.h"

#pragma opt_propagation off

typedef struct BgGraphics {
    u8 pad00[0xc];
    s32 windowMask;
    void *bg2Screen;
    void *bg3Screen;
    void *charData;
    void *palette;
} BgGraphics;

extern BgGraphics *gTextWindowBgTaskWorkPointerStorage_020ca1e4;
extern void *NNSi_FndAllocFromDefaultHeapEx_0202a19c(u32 size, s32 alignment);
extern void *G2_GetBG2ScrPtr_02006e88(void);
extern void *G2_GetBG3ScrPtr_02006f80(void);
extern void *G2_GetBG2CharPtr_02007120(void);
extern void MIi_CpuCopyFast_01ff878c(const void *src, void *dst, u32 size);

#define REG_DISPCNT (*(vu32 *)0x04000000)
#define REG_IME (*(vu16 *)0x04000208)

static inline u16 DisableMasterInterrupts(void)
{
    u16 enabled = REG_IME;
    REG_IME = 0;
    return enabled;
}

static inline void RestoreMasterInterrupts(u16 enabled)
{
    if (enabled) {

        (void)REG_IME;
        REG_IME = 1;
    }
}

void BackupBgGraphics_020c30e4(void)
{
    BgGraphics *graphics = gTextWindowBgTaskWorkPointerStorage_020ca1e4;
    u16 enabled;
    void *buffer;

    graphics->windowMask = (REG_DISPCNT & 0xe000) >> 13;
    enabled = DisableMasterInterrupts();

    graphics->bg2Screen = NNSi_FndAllocFromDefaultHeapEx_0202a19c(0x800, -32);
    buffer = graphics->bg2Screen;
    MIi_CpuCopyFast_01ff878c(G2_GetBG2ScrPtr_02006e88(), buffer, 0x800);

    graphics->bg3Screen = NNSi_FndAllocFromDefaultHeapEx_0202a19c(0x800, -32);
    buffer = graphics->bg3Screen;
    MIi_CpuCopyFast_01ff878c(G2_GetBG3ScrPtr_02006f80(), buffer, 0x800);

    buffer = graphics->charData = NNSi_FndAllocFromDefaultHeapEx_0202a19c(0x10000, -32);
    MIi_CpuCopyFast_01ff878c(G2_GetBG2CharPtr_02007120(), buffer, 0x10000);

    buffer = NNSi_FndAllocFromDefaultHeapEx_0202a19c(0x200, -32);
    graphics->palette = buffer;
    MIi_CpuCopyFast_01ff878c((const void *)0x05000000, buffer, 0x200);

    RestoreMasterInterrupts(enabled);
}
