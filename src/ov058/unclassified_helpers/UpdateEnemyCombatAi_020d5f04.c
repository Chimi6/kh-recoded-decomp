#include "nitro/types.h"
#include "nitro/fx_types.h"

typedef struct Enemy Enemy;

typedef u32 (*EnemyFlagGetter)(Enemy *enemy);

typedef BOOL (*EnemyQuery)(Enemy *enemy, int arg);

typedef struct EnemyCommand {
    u8 pad_00[0xc];
    u16 actions;
    u16 moveFlags;
    u16 arrived;
} EnemyCommand;

typedef struct AiState {
    s32 mode;
    u32 flags;
    u8 pad_08[4];
    s32 kind;
    u8 pad_10[4];
    s32 timer;
    fx32 retreatTimer;
    u8 pad_1c[4];
    fx32 alertTimer;
    u8 pad_24[4];
    u16 result;
} AiState;

typedef struct WaitTarget {
    u8 kind;
    u8 pad_01[3];
    u16 eventId;
    u8 pad_06[2];
    VecFx32 position;
} WaitTarget;

typedef struct StageEventTargetInfo {
    u8 pad_00[8];
    VecFx32 position;
    u8 pad_14[8];
    s32 count;
    u8 pad_20[4];
} StageEventTargetInfo;

typedef struct ObjHandle {
    u8 pad_00[0x60];
    void *active;
} ObjHandle;

struct Enemy {
    u8 pad_000[0x21c];
    EnemyFlagGetter getMoveFlags;
    u8 pad_220[0x228 - 0x220];
    EnemyQuery canShareTarget;
    u8 pad_22c[0x234 - 0x22c];
    u32 behaviorFlags;
    u8 pad_238[0x9ac - 0x238];
    u64 stateFlags;
    u8 mode;
    u8 pad_9b5[0xa18 - 0x9b5];
    s32 turnSpeed;
    u8 pad_a1c[0xfc8 - 0xa1c];
    ObjHandle objHandle;
    u8 pad_102c[0x1034 - 0x102c];
    s8 partnerSlot;
    u8 pad_1035[0x1048 - 0x1035];
    WaitTarget waitTarget;
    u8 pad_105c[0x1258 - 0x105c];
    AiState ai;
};

extern Enemy *gOverlay058EntryZeroActor_020d8a20;
extern const VecFx32 gOverlay058EnemyAiCrossAxis_020d894c;
extern VecFx32 *GetActorModelPosition_020ceb54(Enemy *enemy);
extern Enemy *GetBoundedEntryField_0206db5c(int index);
extern fx32 VEC_Distance_01ffa0f4(const VecFx32 *a, const VecFx32 *b);
extern fx32 GetFieldActorUpdateStepFx12_0206db44(void);
extern void ProcessEnemyAiRequest_020d501c(Enemy *enemy);
extern void Enemy_SpawnEvent1EEffectAndDetachCollider_020d50ac(Enemy *enemy);
extern BOOL IsFacedByPlayer_020d46d8(Enemy *enemy, VecFx32 *out);
extern void VEC_MultAdd_01ffa09c(fx32 scale, const VecFx32 *a, const VecFx32 *b, VecFx32 *out);
extern void VEC_Add_01ff9e0c(const VecFx32 *a, const VecFx32 *b, VecFx32 *out);
extern void VEC_Subtract_01ff9e3c(const VecFx32 *a, const VecFx32 *b, VecFx32 *out);
extern void VEC_NormalizeUnchecked_01ff9f88(const VecFx32 *src, VecFx32 *dst);
extern void VEC_CrossProduct_01ff9ea8(const VecFx32 *a, const VecFx32 *b, VecFx32 *out);
extern BOOL SteerEnemyTowardPoint_020d4524(Enemy *enemy, EnemyCommand *command, const VecFx32 *dest, BOOL checkStuck);
extern void UpdateEnemyPlayerFacingMode_020d4fdc(Enemy *enemy, EnemyCommand *command);
extern void UpdateEnemyDistanceGatedAiMode_020d4a34(Enemy *enemy, EnemyCommand *command);
extern void UpdateEnemyTargetTracking_020d4b64(Enemy *enemy, EnemyCommand *command);
extern void RefreshAiModeFromFlags_020d4fac(Enemy *enemy, EnemyCommand *command);
extern BOOL IsWaitTargetReady_0206c3a4(WaitTarget *target);
extern VecFx32 *GetWaitTargetPosition_0206c3f4(WaitTarget *target);
extern BOOL HasReachedMoveTarget_020d483c(Enemy *enemy, VecFx32 *point);
extern BOOL IsEnemyTargetOutsideRaisedBand_020d4948(Enemy *enemy, VecFx32 *point);
extern BOOL IsObjHandleOverLimit_020aa674(ObjHandle *handle);
extern BOOL GetStageEventTargetInfo_02087960(u32 eventId, StageEventTargetInfo *info);

#define CLAMP(x, lo, hi) ((x) > (hi) ? (hi) : ((x) < (lo) ? (lo) : (x)))

static inline u32 Enemy_GetMoveFlags(Enemy *enemy)
{
    if (enemy->getMoveFlags != NULL) {
        return enemy->getMoveFlags(enemy);
    }
    return 0;
}

static inline BOOL Enemy_CanShareTarget(Enemy *enemy)
{
    if (enemy->canShareTarget != NULL) {
        return enemy->canShareTarget(enemy, 0);
    }
    return FALSE;
}

u16 UpdateEnemyCombatAi_020d5f04(Enemy *enemy, EnemyCommand *command)
{
    AiState *ai = &enemy->ai;
    VecFx32 *pos = GetActorModelPosition_020ceb54(enemy);
    VecFx32 *playerPos;
    fx32 range;
    fx32 distance;

    range = 0x14000;
    if (ai->kind == 4) {
        range = 0xa000;
    }
    gOverlay058EntryZeroActor_020d8a20 = GetBoundedEntryField_0206db5c(0);
    playerPos = GetActorModelPosition_020ceb54(gOverlay058EntryZeroActor_020d8a20);
    distance = VEC_Distance_01ffa0f4(playerPos, pos);
    ai->alertTimer = CLAMP(ai->alertTimer - GetFieldActorUpdateStepFx12_0206db44(), 0, 0x1e000);
    ai->retreatTimer = CLAMP(ai->retreatTimer - GetFieldActorUpdateStepFx12_0206db44(), 0, 0x1e000);
    ProcessEnemyAiRequest_020d501c(enemy);
    if (enemy->stateFlags & 0x20820) {
        return 0;
    }
    if (ai->flags & 0x100000) {
        return 0;
    }
    switch (ai->mode) {
    case 4: {
        VecFx32 target = *playerPos;

        if (IsFacedByPlayer_020d46d8(enemy, &target)) {
            VEC_MultAdd_01ffa09c(0x3000, &target, pos, &target);
            enemy->turnSpeed = 0x19a;
            if (SteerEnemyTowardPoint_020d4524(enemy, command, &target, TRUE) || range < distance) {
                if (!(Enemy_GetMoveFlags(gOverlay058EntryZeroActor_020d8a20) & 8)) {
                    Enemy_SpawnEvent1EEffectAndDetachCollider_020d50ac(enemy);
                }
            }
        }
        UpdateEnemyPlayerFacingMode_020d4fdc(enemy, command);
        RefreshAiModeFromFlags_020d4fac(enemy, command);
        break;
    }
    case 3: {
        VecFx32 up = gOverlay058EnemyAiCrossAxis_020d894c;
        VecFx32 side;
        VecFx32 toPlayer;
        VecFx32 dir;
        BOOL checkStuck = TRUE;

        VEC_Subtract_01ff9e3c(playerPos, GetActorModelPosition_020ceb54(enemy), &toPlayer);
        VEC_NormalizeUnchecked_01ff9f88(&toPlayer, &dir);
        VEC_CrossProduct_01ff9ea8(&dir, &up, &side);
        if (enemy->mode >= 2) {
            {
                fx32 z = -side.z;
                fx32 y = -side.y;
                fx32 x = -side.x;

                side.x = x;
                side.y = y;
                side.z = z;
            }
        }
        if (!(side.x == 0 && side.y == 0 && side.z == 0)) {
            VEC_NormalizeUnchecked_01ff9f88(&side, &side);
        }
        VEC_MultAdd_01ffa09c(0x1800, &side, &toPlayer, &side);
        VEC_Add_01ff9e0c(GetActorModelPosition_020ceb54(enemy), &side, &side);
        if (gOverlay058EntryZeroActor_020d8a20->behaviorFlags & 4) {
            checkStuck = FALSE;
        }
        if (SteerEnemyTowardPoint_020d4524(enemy, command, &side, checkStuck) || range < distance) {
            if (!(Enemy_GetMoveFlags(gOverlay058EntryZeroActor_020d8a20) & 8)) {
                Enemy_SpawnEvent1EEffectAndDetachCollider_020d50ac(enemy);
            }
            ai->timer = 0;
        }
        UpdateEnemyDistanceGatedAiMode_020d4a34(enemy, command);
        UpdateEnemyTargetTracking_020d4b64(enemy, command);
        UpdateEnemyPlayerFacingMode_020d4fdc(enemy, command);
        RefreshAiModeFromFlags_020d4fac(enemy, command);
        break;
    }
    case 2:
        ai->timer += GetFieldActorUpdateStepFx12_0206db44();
        if (ai->timer > 0xf000) {
            ai->timer = 0;
            ai->mode = 1;
        }
        break;
    case 6: {
        BOOL alone = FALSE;

        if (enemy->partnerSlot == -1) {
            alone = TRUE;
        }
        if (!alone) {
            if (Enemy_CanShareTarget(gOverlay058EntryZeroActor_020d8a20)) {
                enemy->waitTarget = gOverlay058EntryZeroActor_020d8a20->waitTarget;
            }
            command->actions |= 0x400;
        } else {
            ai->flags &= ~0x81000;
            ai->timer = 0;
            ai->retreatTimer = 0xf000;
            ai->mode = 2;
        }
        RefreshAiModeFromFlags_020d4fac(enemy, command);
        break;
    }
    case 5: {
        VecFx32 *waitPos = NULL;
        BOOL arrived = FALSE;

        if (IsWaitTargetReady_0206c3a4(&enemy->waitTarget)) {
            waitPos = GetWaitTargetPosition_0206c3f4(&enemy->waitTarget);
        }
        if (waitPos != NULL) {
            VecFx32 goal = *waitPos;

            if (HasReachedMoveTarget_020d483c(enemy, &goal)) {
                if (IsEnemyTargetOutsideRaisedBand_020d4948(enemy, &goal)) {
                    arrived = TRUE;
                } else {
                    command->actions |= 2;
                }
            } else {
                VecFx32 facing;

                if (IsFacedByPlayer_020d46d8(enemy, &facing)) {
                    VEC_MultAdd_01ffa09c(0x900, &facing, &goal, &goal);
                }
                if (SteerEnemyTowardPoint_020d4524(enemy, command, &goal, FALSE)) {
                    Enemy_SpawnEvent1EEffectAndDetachCollider_020d50ac(enemy);
                }
            }
            if (arrived) {
                ObjHandle *handle = &enemy->objHandle;
                WaitTarget *wait = &enemy->waitTarget;

                command->arrived = 1;
                command->actions |= 1;
                ai->flags |= 0x1000;
                if (wait->kind == 1 && handle->active != NULL && !IsObjHandleOverLimit_020aa674(handle)) {
                    StageEventTargetInfo info;
                    BOOL near = FALSE;

                    ai->flags &= ~0x1000;
                    if (GetStageEventTargetInfo_02087960((u16)wait->eventId, &info) && info.count > 0 &&
                        VEC_Distance_01ffa0f4(playerPos, &info.position) < 0xf000) {
                        near = TRUE;
                    }
                    if (!near || (ai->flags & 0x4000)) {
                        ai->retreatTimer = 0xf000;
                        wait->kind = 0;
                    }
                }
            }
        }
        UpdateEnemyTargetTracking_020d4b64(enemy, command);
        RefreshAiModeFromFlags_020d4fac(enemy, command);
        break;
    }
    default:
        UpdateEnemyDistanceGatedAiMode_020d4a34(enemy, command);
        UpdateEnemyTargetTracking_020d4b64(enemy, command);
        UpdateEnemyPlayerFacingMode_020d4fdc(enemy, command);
        RefreshAiModeFromFlags_020d4fac(enemy, command);
        break;
    }
    return ai->result;
}
