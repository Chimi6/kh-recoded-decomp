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

extern void SelectFieldMenuPage_02072064(int page);
extern void SetStageCaptionLine_020ce3ec(StageCaption *caption, StageTextLine *line, u32 messageId, int rows, int columns,
                                BOOL fixedStart);
extern void ClearStageCaptionLayer_020ce460(StageCaption *caption);
extern void DrawStageCaptionLine_020ce4ac(StageCaption *caption, StageTextLine *line, int arg);
extern void UploadStageCaptionLayer_020ce494(StageCaption *caption);
extern void MapStageCaptionLine_020ce75c(StageCaption *caption, StageTextLine *line, int palette);

void ShowStageCaptionDefaultLine_020ce8e0(StageCaption *caption)
{
    SelectFieldMenuPage_02072064(0);
    SetStageCaptionLine_020ce3ec(caption, &caption->line, 0, 0, 3, FALSE);
    ClearStageCaptionLayer_020ce460(caption);
    DrawStageCaptionLine_020ce4ac(caption, &caption->line, 0);
    UploadStageCaptionLayer_020ce494(caption);
    MapStageCaptionLine_020ce75c(caption, &caption->line, 9);
}
