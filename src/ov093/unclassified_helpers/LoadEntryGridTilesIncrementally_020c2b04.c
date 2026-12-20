#include "nitro/types.h"

typedef struct EntryGridBatchBoundaries { int entries[7]; } EntryGridBatchBoundaries;

typedef struct EntryGridColumnStarts { int entries[5]; } EntryGridColumnStarts;

extern const EntryGridBatchBoundaries gEntryGridBatchBoundaries_020c3c98;
extern const EntryGridColumnStarts gEntryGridColumnStarts_020c3c54;

typedef struct EntryGridCharacterData {
    u8 reserved00[0x14];
    u8 *characters;
} EntryGridCharacterData;

typedef struct EntryGridScene {
    u8 reserved00[0x1c8];
    EntryGridCharacterData *background;
    u8 reserved1cc[0xd1bc - 0x1cc];
    int loadingTiles;
    int tileLoadStep;
} EntryGridScene;

extern EntryGridScene *gTrophySceneWork_020c50e0;
extern BOOL IsEntryFlagSet_020c22a4(int type, int entry);
extern void GX_LoadBG0Char_020078d0(const void *source, unsigned int destination, unsigned int size);

void LoadEntryGridTilesIncrementally_020c2b04(void)
{
    EntryGridScene *work = gTrophySceneWork_020c50e0;
    int first, limit, entry;
    int step;
    if (work->loadingTiles == 0) {
        return;
    }
    {
        EntryGridBatchBoundaries boundaries = gEntryGridBatchBoundaries_020c3c98;
        limit = boundaries.entries[work->tileLoadStep + 1];
        first = boundaries.entries[work->tileLoadStep];
        for (entry = first; entry < limit; entry++) {
            if (IsEntryFlagSet_020c22a4(0, entry) || IsEntryFlagSet_020c22a4(1, entry)) {
                int width = 5;
                int column = entry % 5;
                EntryGridColumnStarts columns = gEntryGridColumnStarts_020c3c54;
                int tile;
                int row;
                if (column % 2 == 1) {
                    width = 6;
                }
                tile = (entry / 5) * 162 + columns.entries[column];
                for (row = 0; row < 6; row++) {
                    GX_LoadBG0Char_020078d0(work->background->characters + tile * 64, tile * 64, width * 64);
                    tile += 27;
                }
            }
        }
    }
    step = ++work->tileLoadStep;
    if (step >= 6) {
        work->loadingTiles = 0;
    }
}
