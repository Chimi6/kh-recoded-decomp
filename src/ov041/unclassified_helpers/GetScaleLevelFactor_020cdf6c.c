#include "nitro/types.h"
#include "nitro/fx.h"

typedef struct StageScaleFactors {
    fx32 values[3];
} StageScaleFactors;

extern const StageScaleFactors gStageScaleFactors_020cf878;

fx32 GetScaleLevelFactor_020cdf6c(int level)
{
    StageScaleFactors factors = gStageScaleFactors_020cf878;

    return factors.values[level];
}
