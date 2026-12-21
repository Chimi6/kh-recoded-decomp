#include "nitro/types.h"

extern u8 *g_soundWork_0206084c;
extern void func_0201d53c(int seqArcNo, int arg1, int arg2);

void StopSeqArcOrDefault_0204d960(int seqArcNo, int arg1, int arg2)
{
    if (seqArcNo == 0) {
        seqArcNo = *(int *)(g_soundWork_0206084c + 0xa4);
    }
    func_0201d53c(seqArcNo, arg1, arg2);
}
