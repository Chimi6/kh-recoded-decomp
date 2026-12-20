#include "nitro/types.h"
#include "nnsys/g2d.h"

typedef struct StageTextLine {
    u32 messageId;
    s16 charStart;
    s16 charBase;
    u16 width;
    u16 rows;
    int offset;
    int fixedStart;
} StageTextLine;

typedef struct StageHudEntry {
    u32 id;
    u32 messageId;
    int rows;
} StageHudEntry;

typedef struct StageCaptionCombo {
    u32 first;
    u32 second;
    u32 combined;
} StageCaptionCombo;

typedef struct StageTextSurface {
    u8 reserved00[0x24];
    u8 *chars;
} StageTextSurface;

typedef struct StageCaption {
    u8 reserved000[0x20];
    StageTextSurface *surface;
    u8 reserved024[8];
    u16 tileBase;
    u8 reserved02e[0x44 - 0x2e];
    int charOffset;
    int lineCount;
    int unk4c;
    int unk50;
    int queuedCount;
    StageTextLine lines[3];
    StageTextLine queued[3];
    StageTextLine notice;
    StageTextLine line;
    int state;
    int previousState;
    void *charData;
    NNSG2dCharacterData *unpackedChars;
    void *messages;
    u8 reserved10c[8];
    BOOL hidden;
} StageCaption;

extern StageHudEntry *GetHudEntry_02072eb0(int id);
extern void SetStageCaptionLine_020ce3ec(StageCaption *caption, StageTextLine *line, u32 messageId, int rows, int columns,
                                BOOL fixedStart);
extern void DrawStageCaptionLine_020ce4ac(StageCaption *caption, StageTextLine *line, int arg);
extern StageCaptionCombo gStageCaptionPairs_020cfc10[64];

BOOL CombineStageCaptionLines_020cea34(StageCaption *caption, int index, BOOL checkOnly)
{
    BOOL found = FALSE;
    StageHudEntry *entries[2];
    int i;
    StageCaptionCombo *combo;

    for (i = 0; i < 2; i++) {
        entries[i] = GetHudEntry_02072eb0(caption->lines[index + i].messageId);
    }
    for (i = 0; i < sizeof(gStageCaptionPairs_020cfc10) / sizeof(gStageCaptionPairs_020cfc10[0]); i++) {
        combo = &gStageCaptionPairs_020cfc10[i];
        if (entries[0]->messageId == combo->first && entries[1]->messageId == combo->second) {
            if (!checkOnly) {
                SetStageCaptionLine_020ce3ec(caption, &caption->queued[index], combo->combined,
                                    entries[0]->rows + entries[1]->rows, 2, FALSE);
                DrawStageCaptionLine_020ce4ac(caption, &caption->queued[index], 2);
            }
            found = TRUE;
            break;
        }
    }
    return found;
}
