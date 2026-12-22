#include "nitro/types.h"

extern void func_ov001_020645dc(int bitOffset);
extern void func_ov001_020645e8(int bitOffset);

void func_ov001_02086978(int bitOffset, u32 unused, int enabled) {
    if (enabled != 0) {
        func_ov001_020645dc(bitOffset);
        return;
    }
    func_ov001_020645e8(bitOffset);
}
