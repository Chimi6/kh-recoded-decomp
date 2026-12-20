#include "nitro/types.h"
#include "nitro/fx.h"

#define STAGE_ORB_BURST 0
#define STAGE_ORB_COUNT 0x80

typedef struct StageOrb {
    int phase;
    VecFx32 velocity;
    fx32 value;
    u32 link[2];
    void *sprite;
    VecFx32 position;
    s16 scale;
    s16 baseScale;
    u8 frame;
    u8 frameTimer;
    u8 width;
    u8 height;
    s16 alpha;
    s16 rotation;
} StageOrb;

typedef struct StageOrbPool {
    StageOrb orbs[STAGE_ORB_COUNT];
    u8 drawList[0x1d0];
    u8 sprite[4];
} StageOrbPool;

extern void SetStageOrbPhase_020cdfe4(StageOrb *orb, int phase);
extern int GetScaleLevel_020cdf4c(fx32 value);
extern fx32 GetScaleLevelFactor_020cdf6c(int level);
extern void LinkContainerListNode_020367b0(void *manager, void *node);

void StartStageOrb_020ce06c(StageOrb *orb, StageOrbPool *pool, const VecFx32 *position, fx32 value)
{
    SetStageOrbPhase_020cdfe4(orb, STAGE_ORB_BURST);
    orb->sprite = pool->sprite;
    orb->value = value;
    orb->position = *position;
    orb->baseScale = GetScaleLevelFactor_020cdf6c(GetScaleLevel_020cdf4c(value)) * 2;
    orb->scale = orb->baseScale;
    orb->frameTimer = 0;
    orb->frame = orb->frameTimer;
    orb->width = 0x20;
    orb->height = 0x20;
    orb->alpha = 0x1f;
    orb->rotation = 0;
    LinkContainerListNode_020367b0(pool->drawList, orb->link);
}
