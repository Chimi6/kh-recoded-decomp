#include "nitro/types.h"

extern u32 data_ov001_020b7760;
extern u32 data_ov033_020b74d8;

int func_ov025_020b6310(void) {
    return ((int (*)(u32))&data_ov033_020b74d8)(data_ov001_020b7760 + 25844);
}
