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

int AdvanceQueuedCaptionLine_020cf1d8(StageCaption *caption)
{
    int index = caption->lineCount;
    int width;
    int i;
    StageTextLine *line;

    if (index >= caption->queuedCount) {
        return 0;
    }
    width = caption->queued[index].width;
    caption->lineCount = index + 1;
    for (i = 0; i < caption->queuedCount; i++) {
        line = &caption->queued[i];
        if (i == caption->lineCount) {
            line->charBase = 1;
        } else if (i == caption->lineCount - 1) {
            line->charBase = line->charStart - width - 1;
        } else {
            line->charBase = line->charStart - width;
        }
    }
    return caption->queuedCount - caption->lineCount;
}
