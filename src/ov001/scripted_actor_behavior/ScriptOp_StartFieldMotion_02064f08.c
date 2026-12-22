#include "nitro/types.h"
#include "nitro/fx_types.h"

typedef struct ScriptOperand {
    u32 type;
    int raw;
} ScriptOperand;

typedef struct RangeTriggerParams {
    int room;
    VecFx32 place;
    int shape;
    VecFx32 extent;
    int value;
} RangeTriggerParams;

extern int ScriptVm_ReadOperandInt_02025de4(void *vm, ScriptOperand *operand);
extern fx32 ScriptVm_ReadOperandFx32_02025df8(void *vm, ScriptOperand *operand);
extern void func_ov001_02069274(int id, BOOL isSecondary, int type, RangeTriggerParams *params);

int ScriptOp_StartFieldMotion_02064f08(void *vm, ScriptOperand *operands)
{
    int isSecondary = ScriptVm_ReadOperandInt_02025de4(vm, &operands[0]);
    int id = ScriptVm_ReadOperandInt_02025de4(vm, &operands[1]);
    RangeTriggerParams params;

    params.room = ScriptVm_ReadOperandInt_02025de4(vm, &operands[2]);
    params.place.x = ScriptVm_ReadOperandFx32_02025df8(vm, &operands[3]);
    params.place.y = ScriptVm_ReadOperandFx32_02025df8(vm, &operands[4]);
    params.place.z = ScriptVm_ReadOperandFx32_02025df8(vm, &operands[5]);
    params.shape = ScriptVm_ReadOperandInt_02025de4(vm, &operands[6]);
    params.extent.x = ScriptVm_ReadOperandFx32_02025df8(vm, &operands[7]);
    params.extent.y = ScriptVm_ReadOperandFx32_02025df8(vm, &operands[8]);
    params.extent.z = ScriptVm_ReadOperandFx32_02025df8(vm, &operands[9]);
    params.value = ScriptVm_ReadOperandInt_02025de4(vm, &operands[10]);
    func_ov001_02069274(id, isSecondary != 0, 0, &params);
    return 1;
}
