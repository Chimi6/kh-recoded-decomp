#include "nitro/types.h"

extern u16 *UpdateFieldWidgetLayer_020736b4(int layer);
extern void MIi_CpuClear16_01ff8684(u16 value, void *dest, u32 size);

void ClearStageCaptionRows_020ce720(void)
{
    int row;
    u16 *map = UpdateFieldWidgetLayer_020736b4(0xb);

    for (row = 1; row < 3; row++) {
        MIi_CpuClear16_01ff8684(0, map + row * 0x20, 0x40);
    }
}
