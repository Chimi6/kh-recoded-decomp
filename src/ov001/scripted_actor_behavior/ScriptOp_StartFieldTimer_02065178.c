#include "nitro/types.h"

typedef struct ScriptOperand {
    u8 data[8];
} ScriptOperand;

typedef struct EventTriggerParams {
    int value;
    int target;
} EventTriggerParams;

extern int ScriptVm_ReadOperandInt_02025de4(void *vm, void *operand);
extern int func_02025dac(void *vm, void *operand);
extern void func_ov001_02069370(int id, BOOL isSecondary, int type, int kind, u32 initialBit, void *params);

int ScriptOp_StartFieldTimer_02065178(void *vm, ScriptOperand *operands)
{
    int isSecondary = ScriptVm_ReadOperandInt_02025de4(vm, &operands[0]);
    int id = ScriptVm_ReadOperandInt_02025de4(vm, &operands[1]);
    EventTriggerParams params;
    int kind;
    int initialBit;

    params.value = ScriptVm_ReadOperandInt_02025de4(vm, &operands[2]);
    kind = ScriptVm_ReadOperandInt_02025de4(vm, &operands[3]);
    initialBit = ScriptVm_ReadOperandInt_02025de4(vm, &operands[4]);
    params.target = func_02025dac(vm, &operands[5]);
    func_ov001_02069370(id, isSecondary != 0, 0, kind != 0, initialBit != 0, &params);
    return 1;
}
