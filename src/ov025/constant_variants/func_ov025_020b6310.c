#include "nitro/types.h"

extern u32 data_ov025_020b7760;
extern int func_ov025_020b74d8(u32 slots);

int func_ov025_020b6310(void) {
    return func_ov025_020b74d8(data_ov025_020b7760 + 25844);
}
