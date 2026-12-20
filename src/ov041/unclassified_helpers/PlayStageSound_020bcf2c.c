#include "nitro/types.h"

extern BOOL PlaySoundEffect_0204d924(int seqArcNo, int index);
extern BOOL PlaySoundChecked_0204d8d0(int seqArcNo, int index);

void PlayStageSound_020bcf2c(int seqArcNo, int index, BOOL checked)
{
    if (index != 0xff && index != -1) {
        if (checked) {
            PlaySoundChecked_0204d8d0(seqArcNo, index);
        } else {
            PlaySoundEffect_0204d924(seqArcNo, index);
        }
    }
}
