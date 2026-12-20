#include "nitro/types.h"
#include "nitro/fx_types.h"

#pragma opt_common_subs off

typedef struct BlockPool BlockPool;

typedef struct CollisionShape {
    void *data;
    s32 bounds[6];
    s32 kind;
} CollisionShape;

typedef struct CollisionObject {
    u8 pad_00[0x24];
    CollisionShape shape;
    u8 pad_44[0x44];
} CollisionObject;

typedef struct BlockActor {
    u8 pad_00[0x10c];
    CollisionObject collision;
} BlockActor;

enum {
    STACK_ROOT = 1,
    STACK_INACTIVE = 0x8000
};

typedef struct StackedBlock {
    u32 state;
    BlockPool *pool;
    u8 pad_08[0x2a];
    u8 entityId;
    u8 pad_33[5];
    VecFx32 position;
    u8 pad_44[0x10];
    u16 flags;
    s16 upperIndex;
    s16 lowerIndex;
    s16 baseIndex;
} StackedBlock;

extern StackedBlock *GetEntryPoolObjectAtIndex_0208635c(BlockPool *pool, int index);
extern StackedBlock *FindLiveNextBlock_020a283c(StackedBlock *block);
extern BlockActor *ActorRegistry_GetEntityByIndex_02036240(u32 index);
extern void ResizeBoxCollisionObject_02033e6c(CollisionObject *object, fx32 sizeX,
                                     fx32 sizeY, fx32 sizeZ, s32 angle);
extern void Obj_SetPosition_0203569c(BlockActor *actor, const VecFx32 *position);

void RefreshStackedBlockCollision_020a3150(StackedBlock *block)
{
    StackedBlock *current;
    BlockActor *actor;
    fx32 height;

    if (block->flags & STACK_ROOT) {
        height = 0;
        current = block;
        for (;;) {
            if (!(current->flags & STACK_INACTIVE)) {
                height += 0x1800;
            }
            if (current->upperIndex < 0) {
                break;
            }
            current = GetEntryPoolObjectAtIndex_0208635c(current->pool, current->upperIndex);
        }
        if (height != 0) {
            actor = ActorRegistry_GetEntityByIndex_02036240(block->entityId);
            ResizeBoxCollisionObject_02033e6c(&actor->collision,
                                     0x1800, height, 0x1800, 0);
            Obj_SetPosition_0203569c(actor, &block->position);
        }
    } else if (!(block->flags & STACK_INACTIVE)) {
        current = FindLiveNextBlock_020a283c(block);
        if (current != NULL) {
            height = current->position.y + 0x1800;
        } else {
            height = GetEntryPoolObjectAtIndex_0208635c(block->pool, block->baseIndex)->position.y;
        }
        block->position.y = height;
        Obj_SetPosition_0203569c(ActorRegistry_GetEntityByIndex_02036240(block->entityId), &block->position);
    }
}
