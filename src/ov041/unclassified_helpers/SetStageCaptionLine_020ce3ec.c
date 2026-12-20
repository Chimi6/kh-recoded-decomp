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

void SetStageCaptionLine_020ce3ec(StageCaption *caption, StageTextLine *line, u32 messageId, int rows, int columns,
                         BOOL fixedStart)
{
    int offset;

    if (line->fixedStart != 0) {
        offset = 0;
    } else {
        offset = caption->charOffset / 8;
    }
    line->messageId = messageId;
    line->charStart = fixedStart ? 0x20 : offset + 1;
    line->charBase = offset + 1;
    line->width = columns * 10;
    line->rows = rows > 5 ? 5 : rows;
    line->offset = offset;
    caption->charOffset += line->width * 8;
}
