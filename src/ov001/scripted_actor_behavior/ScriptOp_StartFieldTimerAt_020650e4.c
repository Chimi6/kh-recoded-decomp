#include "nitro/types.h"

typedef struct ScriptOperand {
    u32 type;
    int raw;
} ScriptOperand;

typedef struct EventTriggerParams {
    int value;
    s16 x;
    s16 y;
    s16 z;
    s16 range;
} EventTriggerParams;

extern int ScriptVm_ReadOperandInt_02025de4(void *vm, void *operand);
extern void func_ov001_02069370(int id, BOOL isSecondary, int type, int kind, u32 initialBit, void *params);

int ScriptOp_StartFieldTimerAt_020650e4(void *vm, ScriptOperand *operands)
{
    int isSecondary = ScriptVm_ReadOperandInt_02025de4(vm, &operands[0]);
    int id = ScriptVm_ReadOperandInt_02025de4(vm, &operands[1]);
    EventTriggerParams params;
    int kind;
    int initialBit;
    int packed;

    params.value = ScriptVm_ReadOperandInt_02025de4(vm, &operands[2]);
    kind = ScriptVm_ReadOperandInt_02025de4(vm, &operands[3]);
    initialBit = ScriptVm_ReadOperandInt_02025de4(vm, &operands[4]);
    packed = operands[5].raw;
    params.x = packed;
    params.y = packed >> 16;
    params.z = ScriptVm_ReadOperandInt_02025de4(vm, &operands[6]);
    params.range = ScriptVm_ReadOperandInt_02025de4(vm, &operands[7]);
    func_ov001_02069370(id, isSecondary != 0, 1, kind != 0, initialBit != 0, &params);
    return 1;
}
