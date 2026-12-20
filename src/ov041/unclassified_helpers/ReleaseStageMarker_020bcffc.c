#include "nitro/types.h"
#include "nitro/fx.h"

typedef struct StageScreenPoint {
    fx32 x;
    fx32 y;
} StageScreenPoint;

#define STAGE_MARKER_PERSISTENT 4

typedef struct StageMarker {
    u8 reserved00[0x10];
    StageScreenPoint screen;
    u8 reserved18[0x18];
    u8 timer;
    u8 flags;
    u8 reserved32[2];
} StageMarker;

void ReleaseStageMarker_020bcffc(StageMarker *marker)
{
    marker->flags &= (u8)~STAGE_MARKER_PERSISTENT;
    marker->flags = 0;
    marker->timer = 0;
}
