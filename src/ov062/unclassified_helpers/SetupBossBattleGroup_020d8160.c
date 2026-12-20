#include "nitro/types.h"
#include "nitro/fx_types.h"

#pragma optimization_level 4

#pragma opt_lifetimes on

#pragma opt_common_subs on

#pragma opt_propagation on

typedef struct GroupSpawnParams {
    u32 flags;
    s32 unknown04;
    u8 unknown08[4];
    fx32 unknown0c;
    u8 unknown10[4];
    fx32 speedScale;
    fx32 maxDistance;
    s32 duration;
    s32 unknown20;
    s32 startHidden;
    u8 unknown28[8];
    s32 unknown30;
    u8 unknown34[0xc];
    VecFx32 position;
    s32 unknown4c;
    fx32 unknown50;
    fx32 unknown54;
    s16 linkA;
    s16 linkB;
    s8 unitCount;
    u8 unknown5d[3];
} GroupSpawnParams;

typedef struct GroupUnit GroupUnit;

typedef struct UnitGroup UnitGroup;

struct UnitGroup {
    u8 unknown00[0x2c];
    BOOL (*advance)(UnitGroup *, GroupUnit *, fx32);
};

extern void ResetMotionState_020ab04c(GroupSpawnParams *params);
extern void SetupOwnerAndEntries_020ab010(UnitGroup *group, u32 modelFile, u32 animationFile,
                                GroupSpawnParams *params, int descriptorCount, int slotCount);

typedef struct BossBattleObject {
    u8 unknown00[0x84];
    UnitGroup *group;
    u32 archive;
} BossBattleObject;

extern BOOL AdvanceGroupUnitPhase_020d81e4(UnitGroup *, GroupUnit *, fx32);

#define ARCHIVE_FILE(archive, index) \
    ((((archive) + 0x8000) & 0xfffffc) << 7 | 0x80000000 | ((index) & 0x1ff))

void SetupBossBattleGroup_020d8160(void *unused, BossBattleObject *object)
{
    GroupSpawnParams params;

    ResetMotionState_020ab04c(&params);
    params.flags = 2;
    params.unknown04 = 0;
    params.duration = 0x7fffffff;
    params.unknown20 = 0x1000;
    params.startHidden = 0x1000;
    params.unknown50 = 0x1800;
    params.unknown54 = 0x1800;
    params.linkA = -1;
    params.linkB = -1;
    params.unknown4c = 2;
    params.position.y = 0;
    params.position.x = 0x100;
    params.position.z = 0x100;
    params.unknown30 = 1;
    params.unitCount = 5;
    SetupOwnerAndEntries_020ab010(object->group, ARCHIVE_FILE(object->archive, 0),
                        ARCHIVE_FILE(object->archive, 1), &params, 1, 5);
    object->group->advance = AdvanceGroupUnitPhase_020d81e4;
}
