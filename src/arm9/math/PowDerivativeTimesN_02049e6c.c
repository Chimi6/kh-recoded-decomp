#include "nitro/types.h"

float PowDerivativeTimesN_02049e6c(float base, s32 n)
{
    s32 i;
    float result;

    result = base;
    i = 1;
    if (1 < n - 1) {
        do {
            result = result * base;
            i = i + 1;
        } while (i < n - 1);
    }
    return n * result;
}
