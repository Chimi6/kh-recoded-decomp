#include "nitro/types.h"
#include "nitro/fx_types.h"

typedef struct Enemy Enemy;

typedef void (*EnemyCallback)(Enemy *enemy, int value, int arg);

typedef void (*EnemyNotify)(Enemy *enemy, int value);

typedef struct {
    s32 mode;
    u32 flags;
    u8 pad_08[0x0c];
    s32 timer;
    u8 pad_18[0x12];
    s16 targetIndex;
} AiState;

struct Enemy {
    u8 pad_000[0x1f8];
    EnemyCallback onEnterState;
    EnemyNotify onAnimDone;
    u8 pad_200[0x210 - 0x200];
    EnemyNotify onTurn;
    u8 pad_214[0x230 - 0x214];
    void *model;
    u8 pad_234[0x75c - 0x234];
    s32 animId;
    s32 animFrame;
    u8 pad_764[0x9ac - 0x764];
    u64 stateFlags;
    u8 mode;
    u8 pad_9b5[0xa20 - 0x9b5];
    VecFx32 velocity;
    u8 pad_a2c[0x10ec - 0xa2c];
    EnemyNotify onReset;
    u8 pad_10f0[0x1258 - 0x10f0];
    AiState ai;
};

extern const s16 gSinFx12Table_0205356c[];
extern void ComputeApproachTarget_020d8814(VecFx32 *out, int mode);
extern int GetSceneIntroSequenceMode_020d893c(void);
extern u16 GetSceneSlotAngle_020d88e4(int mode);
extern void SetActorModelPosition_020ceb60(Enemy *enemy, VecFx32 *target);
extern void Obj_SetPosition_0203569c(void *entity, const VecFx32 *position);
extern void SetActorPaused_020d12f0(Enemy *enemy, int paused);
extern u16 GetLinkedAngleOffset_020ceb7c(Enemy *enemy);
extern void ScaleVecFx32_01ffafb4(fx32 scale, const VecFx32 *src, VecFx32 *dst);
extern void ResetGaugeDisplay_020734f8(void);
extern void SetManagerEnabled_0206e160(BOOL enabled);

static inline void VEC_Set(VecFx32 *v, fx32 x, fx32 y, fx32 z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

void UpdateRewardActorPhase_020d3230(Enemy *enemy)
{
    VecFx32 target;
    VecFx32 velocity;
    VecFx32 approach;
    int angle;

    ComputeApproachTarget_020d8814(&approach, enemy->mode);
    target = approach;
    enemy->stateFlags |= 1;
    switch (GetSceneIntroSequenceMode_020d893c()) {
    case 1:
    case 2:
    case 3:
        SetActorModelPosition_020ceb60(enemy, &target);
        angle = GetSceneSlotAngle_020d88e4(enemy->mode);
        if (enemy->onTurn != NULL) {
            enemy->onTurn(enemy, angle);
        }
        if (enemy->animFrame >= 0x1d000 && enemy->onAnimDone != NULL) {
            enemy->onAnimDone(enemy, 0);
        }
        break;
    case 4:
    case 5:
        SetActorModelPosition_020ceb60(enemy, &target);
        angle = GetSceneSlotAngle_020d88e4(enemy->mode);
        if (enemy->onTurn != NULL) {
            enemy->onTurn(enemy, angle);
        }
        if (enemy->animFrame >= 0x34000 && enemy->onAnimDone != NULL) {
            enemy->onAnimDone(enemy, 0x30000);
        }
        break;
    case 7:
        Obj_SetPosition_0203569c(enemy->model, &target);
        SetActorPaused_020d12f0(enemy, 0);
        enemy->stateFlags &= ~0x1000000ULL;
        angle = (u16)(GetLinkedAngleOffset_020ceb7c(enemy) + 0x8000) >> 4;
        VEC_Set(&velocity, 0, 0, 0);
        velocity.x = -gSinFx12Table_0205356c[angle];
        velocity.z = -gSinFx12Table_0205356c[(0x400 - angle) & 0xfff];
        ScaleVecFx32_01ffafb4(0x1000, &velocity, &velocity);
        enemy->velocity = velocity;
        enemy->onReset(enemy, 4);
        ResetGaugeDisplay_020734f8();
        SetManagerEnabled_0206e160(FALSE);
        enemy->stateFlags &= ~0x200000000ULL;
        break;
    case 6:
        SetActorModelPosition_020ceb60(enemy, &target);
        angle = GetSceneSlotAngle_020d88e4(enemy->mode);
        if (enemy->onTurn != NULL) {
            enemy->onTurn(enemy, angle);
        }
        if (enemy->animFrame >= 0x48000) {
            SetActorPaused_020d12f0(enemy, 1);
        }
        break;
    }
}
