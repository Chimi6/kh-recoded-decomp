typedef struct { int a, b, c; } T3_020ad44c;
/* Ov022_GetEffectAnchor is defined in the value form. CodeWarrior passes the result's address in r0 either way,
   and this unit's form gives the ROM's code; other compilers declare the defining form and call it through
   Ov022_GetEffectAnchorInto. */
#if defined(__MWERKS__)
extern void Ov022_GetEffectAnchor(T3_020ad44c *out, int arg1, int arg2, int arg3);
#define Ov022_GetEffectAnchorInto Ov022_GetEffectAnchor
#else
extern T3_020ad44c Ov022_GetEffectAnchor(int arg1, int arg2, int arg3);
static inline void Ov022_GetEffectAnchorInto(T3_020ad44c *out, int arg1, int arg2, int arg3)
{
    *out = Ov022_GetEffectAnchor(arg1, arg2, arg3);
}
#endif
void func_02047ff8(int *arg0, int arg1, int arg2, int arg3) {
    T3_020ad44c tmp;
    Ov022_GetEffectAnchorInto(&tmp, arg1, arg2, arg3);
    *(T3_020ad44c *)arg0 = tmp;
}
