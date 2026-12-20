#include "nitro/types.h"
#include "nitro/fx.h"

typedef struct SpawnOwner SpawnOwner;

struct SpawnOwner {
    u8 unknown00[0x94];
    u16 yaw;
    u8 unknown96[0xbc - 0x96];
    VecFx32 position;
    u8 unknownc8[0x1f0 - 0xc8];
    int (*handler)(SpawnOwner *owner, int index, int argument, int mode);
};

typedef struct SpawnUnit {
    u8 unknown00[0x3c];
    s8 entryIndex;
    u8 unknown3d[3];
    s8 flags;
    u8 unknown41[3];
    u16 animationFlags;
    u8 unknown46[0xc0 - 0x46];
    u16 yaw;
    u8 unknownc2[0xe8 - 0xc2];
    VecFx32 position;
    VecFx32 scale;
    u8 unknown100[0x150 - 0x100];
    u8 animationTable[0x34];
    fx32 baseScale;
    s16 callbackIndex;
} SpawnUnit;

typedef struct SpawnPlacement {
    SpawnOwner *owner;
    VecFx32 position;
} SpawnPlacement;

extern const s16 gSinFx12Table_0205356c[];
extern u32 GetBoundedEntryField_0206db5c(int index);
extern void GetSelectionSlotPosition_020a91b8(VecFx32 *out, u32 entryIndex, int slot);
extern void MTX_RotY33__01ff923c(MtxFx33 *matrix, fx32 sinValue, fx32 cosValue);
extern void MTX_MultVec33_01ff9404(const VecFx32 *source, const MtxFx33 *matrix, VecFx32 *out);
extern void VEC_Add_01ff9e0c(const VecFx32 *a, const VecFx32 *b, VecFx32 *out);
extern void RebindAnimTracks_020aef64(void *state, void *table, int index);

static inline void CallSpawnOwnerHandler(SpawnOwner *owner, int index,
                                         int argument, int mode)
{
    if (owner->handler != NULL) {
        owner->handler(owner, index, argument, mode);
    }
}

VecFx32 ActivateSpawnUnit_020aed24(SpawnUnit *unit, int slot)
{
    MtxFx33 rotation;
    SpawnPlacement placement;
    placement.owner = (SpawnOwner *)GetBoundedEntryField_0206db5c(unit->entryIndex);
    u16 angle = placement.owner->yaw - 0x8000;
    u16 yaw = angle + 0x8000;
    int index;

    GetSelectionSlotPosition_020a91b8(&placement.position, unit->entryIndex, slot);
    index = yaw >> 4;
    MTX_RotY33__01ff923c(&rotation, gSinFx12Table_0205356c[index],
                gSinFx12Table_0205356c[(0x400 - index) & 0xfff]);
    MTX_MultVec33_01ff9404(&placement.position, &rotation, &placement.position);
    VEC_Add_01ff9e0c(&placement.position, &placement.owner->position, &placement.position);
    if (!(unit->flags & 2)) {
        CallSpawnOwnerHandler(placement.owner, unit->callbackIndex, 0, 2);
    }
    RebindAnimTracks_020aef64(&unit->animationFlags, unit->animationTable, 0);
    unit->position = placement.position;
    unit->yaw = yaw;
    unit->animationFlags |= 0x20;
    unit->scale.z = unit->baseScale;
    unit->scale.y = unit->scale.z;
    unit->scale.x = unit->scale.y;
    unit->flags |= 1;
    return placement.position;
}
