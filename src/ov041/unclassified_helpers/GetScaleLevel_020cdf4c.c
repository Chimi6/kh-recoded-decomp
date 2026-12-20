#include "nitro/types.h"
#include "nitro/fx.h"

extern const fx32 gStageOrbValues_020cf86c[3];

int GetScaleLevel_020cdf4c(fx32 value)
{
    u32 level;

    for (level = 1; level < 3; level++) {
        if (value <= gStageOrbValues_020cf86c[level]) {
            return level - 1;
        }
    }
    return level - 1;
}
