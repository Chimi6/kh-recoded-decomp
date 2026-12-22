/* func_02021b08 is defined in the value form. CodeWarrior passes the result's address in r0 either way,
   and this unit's form gives the ROM's code; other compilers declare the defining form and call it through
   func_02021b08Into. */
#if defined(__MWERKS__)
extern void func_02021b08(int *out, int a, int b);
#define func_02021b08Into func_02021b08
#else
typedef struct {
    int quot;
    int rem;
} div_t;
extern div_t func_02021b08(int a, int b);
static inline void func_02021b08Into(int *out, int a, int b)
{
    div_t value = func_02021b08(a, b);
    out[0] = value.quot;
    out[1] = value.rem;
}
#endif
extern int func_02021a04(int *ptr, int addend);

int func_02022674(int *numerator, int denominator, int *accumulator, int unused)
{
    int out[2];
    func_02021b08Into(out, *numerator, denominator);
    *numerator = out[1];
    return func_02021a04(accumulator, out[0]);
}
