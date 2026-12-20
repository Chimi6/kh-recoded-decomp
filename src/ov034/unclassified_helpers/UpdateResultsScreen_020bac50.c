#include "ov034/ResultsScreen.h"

#pragma optimization_level 2

extern ResultsUpdateScreen gResultsScreenPointersPrefix_020c0f80;
extern ResultsStateHandler gResultsScreenHandlers_020be924[4];

int UpdateResultsScreen_020bac50(void);

extern u8 gBoardScreenTaskDescriptor_020b7480[];
extern void *CreateTaskObject_0202a448(void *descriptor, void *arg);
extern int FS_UnloadOverlayImage_0204f5dc(void *keyRepeat);
extern BOOL PlaySoundEffect_0204d924(int seqArcNo, int index);
extern void FlushDirtyTileTableRows_020b9e60(void *tileTable);

static inline int AbsoluteValue(int value)
{
    return value < 0 ? -value : value;
}

#define WORK (gResultsScreenPointersPrefix_020c0f80.work)

int UpdateResultsScreen_020bac50(void)
{
    int nextState;

    if (WORK->task == NULL) WORK->task = CreateTaskObject_0202a448(gBoardScreenTaskDescriptor_020b7480, (void *)0x7b);
    FS_UnloadOverlayImage_0204f5dc(&WORK->keyRepeat);

    if (WORK->targetValueA != WORK->currentValueA) {
        WORK->currentValueA += WORK->stepValueA;
        if (WORK->stepValueA == 0 ||
            AbsoluteValue(WORK->stepValueA) > AbsoluteValue(WORK->targetValueA - WORK->currentValueA)) {
            WORK->currentValueA = WORK->targetValueA;
        }
        PlaySoundEffect_0204d924(0, 0x11);
    }
    if (WORK->targetValueB != WORK->currentValueB) {
        WORK->currentValueB += WORK->stepValueB;
        if (WORK->stepValueB == 0 ||
            AbsoluteValue(WORK->stepValueB) > AbsoluteValue(WORK->targetValueB - WORK->currentValueB)) {
            WORK->currentValueB = WORK->targetValueB;
        }
        PlaySoundEffect_0204d924(0, 0x11);
    }

    if (WORK->fadeReady == 0 ||
        !((WORK->fadeMode == 0 && WORK->brightness > -16) ||
          (WORK->fadeMode == 2 && WORK->brightness < 16))) {
        do {
            WORK->flags &= ~0x8000;
            nextState = (int)gResultsScreenHandlers_020be924[WORK->state]();
            if (nextState >= 0) WORK->state = nextState;
        } while (WORK->flags & 0x8000);
    }
    WORK->fadeActive = 1;
    FlushDirtyTileTableRows_020b9e60(WORK->tileTable);
    return 0;
}
