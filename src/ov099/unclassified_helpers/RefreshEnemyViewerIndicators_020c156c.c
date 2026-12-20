#include "nitro/types.h"

typedef struct EnemyDrop {
    s16 itemId;
    u8 bonus;
    u8 extra;
    u16 chance;
} EnemyDrop;

typedef struct EnemyProgress {
    s32 defeatCount;
    BOOL dropsComplete;
} EnemyProgress;

typedef struct EnemyListState {
    int screen;
    int pageSize;
    u8 unknown08[0x2c - 8];
    int scrollTop;
} EnemyListState;

typedef struct EnemyViewer {
    u8 unknown0000[0xcf04];
    int selectedEnemy;
    u8 unknowncf08[8];
    EnemyProgress progress[40];
    EnemyDrop *selectedDrops;
    EnemyListState list;
} EnemyViewer;

extern EnemyDrop *GetRecordSlot5Entry_0205208c(int recordId);
extern BOOL IsEntryFlagSet_020c168c(int flagSet, int enemyId);
extern void SetEntryFlag_020c16b4(int flagSet, int enemyId);
extern void SetGlobalPackedBit_02027320(int bitIndex);
extern void SetSlotObjVisible_020c0820(int screen, int slot, int visible, EnemyViewer *viewer);
extern void RefreshSlotObj_020c0a74(int screen, int slot, u32 value, EnemyViewer *viewer);

static inline BOOL DropsComplete(EnemyViewer *viewer, int enemyId)
{
    return viewer->progress[enemyId].dropsComplete;
}

#pragma opt_propagation off

void RefreshEnemyViewerIndicators_020c156c(EnemyViewer *viewer)
{
    EnemyListState *list = &viewer->list;
    EnemyDrop *drops = GetRecordSlot5Entry_0205208c(viewer->selectedEnemy);
    int selectedEnemy = viewer->selectedEnemy;
    int row;

    viewer->selectedDrops = drops;
    if (IsEntryFlagSet_020c168c(1, selectedEnemy)) {
        SetEntryFlag_020c16b4(2, selectedEnemy);
        SetGlobalPackedBit_02027320(0x1222 + selectedEnemy);
    }
    for (row = 0; row < list->pageSize; row++) {
        int firstEnemy = list->scrollTop;
        BOOL isNew = IsEntryFlagSet_020c168c(1, firstEnemy + row);
        BOOL acknowledged = IsEntryFlagSet_020c168c(2, firstEnemy + row) != 0;

        SetSlotObjVisible_020c0820(0, row + 12, isNew, viewer);
        RefreshSlotObj_020c0a74(0, row + 12, acknowledged, viewer);
    }
    for (row = 0; row < list->pageSize; row++) {
        SetSlotObjVisible_020c0820(0, row + 3,
            DropsComplete(viewer, list->scrollTop + row), viewer);
    }
}
