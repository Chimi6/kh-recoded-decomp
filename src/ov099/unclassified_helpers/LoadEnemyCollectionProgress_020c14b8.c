#include "nitro/types.h"

typedef struct EnemyViewerEntryInfo {
    u32 messageId;
    u32 defeatCountBitOffset;
} EnemyViewerEntryInfo;

extern EnemyViewerEntryInfo gEnemyViewerEntryInfo_020c241c[40];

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

typedef struct EnemyDropIds {
    s32 itemId[4];
} EnemyDropIds;

extern EnemyDrop *GetRecordSlot5Entry_0205208c(int recordId);
extern u32 ReadGlobalPackedBits_02027348(u32 bitOffset, u32 bitCount);

#pragma opt_scalarize off

void LoadEnemyCollectionProgress_020c14b8(EnemyViewer *viewer)
{
    int enemyId;

    for (enemyId = 0; enemyId < 40; enemyId++) {
        EnemyProgress *progress = &viewer->progress[enemyId];
        EnemyDrop *drops = GetRecordSlot5Entry_0205208c(enemyId);
        EnemyDropIds ids = {{drops[0].itemId, drops[1].itemId,
                            drops[2].itemId, drops[3].itemId}};

        progress->defeatCount = ReadGlobalPackedBits_02027348(
            gEnemyViewerEntryInfo_020c241c[enemyId].defeatCountBitOffset, 17);
        progress->dropsComplete = FALSE;
        if (ids.itemId[0] == -1) {
            if (progress->defeatCount > 0) {
                progress->dropsComplete = TRUE;
            }
        } else {
            if (ReadGlobalPackedBits_02027348(0x5c0 + enemyId * 4, 4) == 0xf) {
                progress->dropsComplete = TRUE;
            }
        }
    }
}
