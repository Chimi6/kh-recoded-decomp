#include "nitro/types.h"

typedef struct Session {
    u8 pad_0000[0x280c];
    u8 overlayWork[0x10];
} Session;

extern Session *data_ov001_020a0460;
extern void func_ov031_020bbf7c(void *work);

void func_ov001_02062af0(void) {
    func_ov031_020bbf7c(data_ov001_020a0460->overlayWork);
}
