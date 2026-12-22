#include "nitro/types.h"

float PowThenAddFloat_02049e30(float base, float addend, s32 exponent)
{
    float result;
    s32 i;

    i = 1;
    result = base;
    if (1 < exponent) {
        do {
            result = result * base;
            i = i + 1;
        } while (i < exponent);
    }
    return result - addend;
}
