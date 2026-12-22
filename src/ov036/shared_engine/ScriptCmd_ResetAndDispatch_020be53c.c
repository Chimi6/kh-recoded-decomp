#include "nitro/types.h"

extern void func_02025438(u32 value);
extern void ScriptCmd_SetElemField_02025e18(void *scriptContext, u32 value);
extern u32 func_ov036_020be50c(void *scriptContext, u32 value);

u32 ScriptCmd_ResetAndDispatch_020be53c(void *scriptContext, u32 value)
{
    func_02025438(0);
    ScriptCmd_SetElemField_02025e18(scriptContext, value);
    return func_ov036_020be50c(scriptContext, value);
}
