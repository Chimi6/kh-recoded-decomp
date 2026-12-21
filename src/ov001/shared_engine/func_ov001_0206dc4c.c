#include "nitro/types.h"

extern int func_ov001_0206db5c(int index);

int func_ov001_0206dc4c(int index)
{
    int slot;

    slot = func_ov001_0206db5c(index);
    if (slot != 0) {
        return slot + 0xbc;
    }
    return 0;
}
