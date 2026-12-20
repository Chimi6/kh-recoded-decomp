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

extern void ClearStageCaptionLayer_020ce460(StageCaption *caption);
extern StageHudEntry *GetHudEntry_02072eb0(int id);
extern void SetStageCaptionLine_020ce3ec(StageCaption *caption, StageTextLine *line, u32 messageId, int rows, int columns,
                                BOOL fixedStart);
extern void DrawStageCaptionLine_020ce4ac(StageCaption *caption, StageTextLine *line, int arg);
extern void UploadStageCaptionLayer_020ce494(StageCaption *caption);
extern BOOL CombineStageCaptionLines_020cea34(StageCaption *caption, int index, BOOL checkOnly);

BOOL QueueCombinedCaptionPair_020ceb24(StageCaption *caption)
{
    BOOL combined = FALSE;
    StageHudEntry *entry;

    if (caption->unk50 < 2) {
        return FALSE;
    }
    ClearStageCaptionLayer_020ce460(caption);
    if (CombineStageCaptionLines_020cea34(caption, 0, FALSE)) {
        caption->queuedCount = 1;
        if (caption->unk50 == 3) {
            entry = GetHudEntry_02072eb0(caption->lines[2].messageId);
            SetStageCaptionLine_020ce3ec(caption, &caption->queued[1], entry->messageId, entry->rows, 1, FALSE);
            DrawStageCaptionLine_020ce4ac(caption, &caption->queued[1], 2);
            caption->queuedCount++;
        }
        UploadStageCaptionLayer_020ce494(caption);
        return TRUE;
    }
    if (caption->unk50 == 2) {
        return FALSE;
    }
    if (CombineStageCaptionLines_020cea34(caption, 1, TRUE)) {
        entry = GetHudEntry_02072eb0(caption->lines[0].messageId);
        SetStageCaptionLine_020ce3ec(caption, &caption->queued[0], entry->messageId, entry->rows, 1, FALSE);
        DrawStageCaptionLine_020ce4ac(caption, &caption->queued[0], 2);
        UploadStageCaptionLayer_020ce494(caption);
        CombineStageCaptionLines_020cea34(caption, 1, FALSE);
        caption->queuedCount = 2;
        combined = TRUE;
    }
    return combined;
}
