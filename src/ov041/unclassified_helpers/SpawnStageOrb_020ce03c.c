#include "nitro/types.h"
#include "nitro/fx.h"

#define STAGE_ORB_FREE 2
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

extern void StartStageOrb_020ce06c(StageOrb *orb, StageOrbPool *pool, const VecFx32 *position, fx32 value);

int SpawnStageOrb_020ce03c(StageOrbPool *pool, const VecFx32 *position, fx32 value)
{
    int i;

    for (i = 0; i < STAGE_ORB_COUNT; i++) {
        if (pool->orbs[i].phase == STAGE_ORB_FREE) {
            StartStageOrb_020ce06c(&pool->orbs[i], pool, position, value);
            return i;
        }
    }
    return -1;
}
