#include "nitro/types.h"
#include "nitro/fx.h"

#define STAGE_ORB_BURST 0
#define STAGE_ORB_HOMING 1
#define STAGE_ORB_FREE 2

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

extern u32 random_next_scaled_0202aa04(u32 range);
extern void DirectionFromYawPitch_0204b4c0(fx32 yaw, fx32 pitch, VecFx32 *out);
extern fx32 VEC_Normalize_01ffaff4(const VecFx32 *source, VecFx32 *dest);
extern void ScaleVecFx32InPlace_0204a5e4(VecFx32 *vec, fx32 scale);

void SetStageOrbPhase_020cdfe4(StageOrb *orb, int phase)
{
    switch (phase) {
    case STAGE_ORB_BURST:
        DirectionFromYawPitch_0204b4c0(random_next_scaled_0202aa04(0x6488), random_next_scaled_0202aa04(0x595) + 0x138c, &orb->velocity);
        ScaleVecFx32InPlace_0204a5e4(&orb->velocity, 0x400);
        break;
    case STAGE_ORB_HOMING:
        VEC_Normalize_01ffaff4(&orb->velocity, &orb->velocity);
        ScaleVecFx32InPlace_0204a5e4(&orb->velocity, 0x666);
        break;
    case STAGE_ORB_FREE:
        break;
    }
    orb->phase = phase;
}
