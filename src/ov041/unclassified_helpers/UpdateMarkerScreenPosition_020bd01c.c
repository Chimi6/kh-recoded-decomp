#include "nitro/types.h"
#include "nitro/fx.h"

typedef struct StageScreenPoint {
    fx32 x;
    fx32 y;
} StageScreenPoint;

typedef struct StageMarker {
    u8 reserved00[0x10];
    StageScreenPoint screen;
    u8 reserved18[0x18];
    u8 timer;
    u8 flags;
    u8 reserved32[2];
} StageMarker;

extern int ProjectWorldToScreenFx_0206ad34(const VecFx32 *world, StageScreenPoint *screen);

void UpdateMarkerScreenPosition_020bd01c(StageMarker *marker, const VecFx32 *world)
{
    StageScreenPoint screen;

    if (ProjectWorldToScreenFx_0206ad34(world, &screen) != -1) {
        marker->screen = screen;
    }
}
