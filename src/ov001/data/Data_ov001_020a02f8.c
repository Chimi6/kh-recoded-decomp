#include "nitro/types.h"

#pragma explicit_zero_data on

extern void ControllerRunnerDone_020980b4(void);
extern void ControllerStateActive_02098028(void);
extern void func_ov001_02097d54(void);
extern void func_ov001_02097d5c(void);

void (*data_ov001_020a02f8[5])(void) = {
    NULL,
    func_ov001_02097d5c,
    ControllerStateActive_02098028,
    ControllerRunnerDone_020980b4,
    func_ov001_02097d54,
};
