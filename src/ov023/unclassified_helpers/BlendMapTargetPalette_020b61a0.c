#include "nitro/types.h"

typedef struct MapTargetPaletteState {
    u8 reserved00[0x6870];
    s32 paletteIndex;
} MapTargetPaletteState;

extern u16 gMapTargetBasePalettes_020b6eec[4][4];
extern u16 gMapTargetHighlightPalette_020b6ed4[4];
extern u16 gMapTargetPaletteWork_020b6f68[12];
extern BOOL GFXi_EnqueueCommand_02014090(int kind, u32 destination, const void *source, u32 size);

void BlendMapTargetPalette_020b61a0(MapTargetPaletteState *menu, int blend)
{
    int i;
    const u16 *source;
    const u16 *target;
    int index = menu->paletteIndex - 1;
    if (index <= 0) {
        index = 0;
    }
    source = gMapTargetBasePalettes_020b6eec[index];
    target = gMapTargetHighlightPalette_020b6ed4;
    for (i = 0; i < 4; ++i) {
        u16 red = *source & 0x1f;
        u16 green = (*source & 0x3e0) >> 5;
        u16 blue = (*source & 0x7c00) >> 10;
        ++source;
        u16 endColor = *target;
        u16 targetBlue = (endColor & 0x7c00) >> 10;
        u16 targetRed;
        u16 targetGreen;
        u32 blueBits;
        blueBits = blue + (targetBlue - blue) * blend / 16;
        blueBits = (u16)blueBits << 10;
        targetRed = endColor & 0x1f;
        red += (targetRed - red) * blend / 16;
        targetGreen = (endColor & 0x3e0) >> 5;
        ++target;
        green += (targetGreen - green) * blend / 16;
        gMapTargetPaletteWork_020b6f68[i] = red | (green << 5) | blueBits;
    }

    GFXi_EnqueueCommand_02014090(30, 2, gMapTargetPaletteWork_020b6f68, 8);
}
