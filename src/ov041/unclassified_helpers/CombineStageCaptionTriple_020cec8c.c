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

typedef struct StageCaptionTriple {
    u32 first;
    u32 second;
    u32 third;
    u32 combined;
} StageCaptionTriple;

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
extern int GetItemMenuIcon_020cec54(int itemId);
extern void SetStageCaptionLine_020ce3ec(StageCaption *caption, StageTextLine *line, u32 messageId, int rows, int columns,
                                BOOL fixedStart);
extern void DrawStageCaptionLine_020ce4ac(StageCaption *caption, StageTextLine *line, int arg);
extern void UploadStageCaptionLayer_020ce494(StageCaption *caption);
extern StageCaptionTriple gStageCaptionTriples_020cfac0[21];

BOOL CombineStageCaptionTriple_020cec8c(StageCaption *caption)
{
    BOOL found = FALSE;
    StageHudEntry *entries[3];
    int i;
    StageCaptionTriple *triple;

    if (caption->unk50 < 3) {
        return FALSE;
    }
    for (i = 0; i < 3; i++) {
        entries[i] = GetHudEntry_02072eb0(caption->lines[i].messageId);
    }
    for (i = 0; i < sizeof(gStageCaptionTriples_020cfac0) / sizeof(gStageCaptionTriples_020cfac0[0]); i++) {
        triple = &gStageCaptionTriples_020cfac0[i];
        if (triple->first == GetItemMenuIcon_020cec54(entries[0]->messageId) &&
            triple->second == GetItemMenuIcon_020cec54(entries[1]->messageId) &&
            triple->third == GetItemMenuIcon_020cec54(entries[2]->messageId)) {
            SetStageCaptionLine_020ce3ec(caption, &caption->queued[0], triple->combined,
                                (u32)(entries[0]->rows + entries[1]->rows + entries[2]->rows + 1) / 2, 3, FALSE);
            DrawStageCaptionLine_020ce4ac(caption, &caption->queued[0], 2);
            UploadStageCaptionLayer_020ce494(caption);
            caption->queuedCount = 1;
            found = TRUE;
            break;
        }
    }
    return found;
}
