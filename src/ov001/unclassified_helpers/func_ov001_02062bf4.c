#include "nitro/types.h"

extern u32 data_ov001_020a0460;
extern void func_ov029_020baadc(u32 work);

void func_ov001_02062bf4(void) {
    func_ov029_020baadc(data_ov001_020a0460 + 0x280c);
}
