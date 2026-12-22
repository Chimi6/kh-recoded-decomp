#include "nitro/types.h"

typedef float (*NewtonFunc)(float x, float arg, s32 n);
typedef float (*NewtonDeriv)(float x, s32 n);

extern double Fabs_02022ac4(double x);
extern float DoubleToFloat_02023538(double x);

float NewtonSolveFloat_0204c0e0(float x, s32 n, float arg, NewtonFunc func, NewtonDeriv deriv, float epsilon)
{
    u16 iter;
    float next;

    for (iter = 0; iter < 1000; iter++) {
        next = x - func(x, arg, n) / deriv(x, n);
        if (DoubleToFloat_02023538(Fabs_02022ac4(next - x)) < epsilon) {
            return next;
        }
        x = next;
    }
    return next;
}
