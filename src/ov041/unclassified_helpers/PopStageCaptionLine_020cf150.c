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

int PopStageCaptionLine_020cf150(StageCaption *caption)
{
    int count;
    int last;

    if (caption->state != 0) {
        return caption->unk50;
    }
    if (caption->unk50 == 0) {
        return 0;
    }
    count = caption->unk50 - 1;
    last = caption->lineCount - 1;
    caption->lineCount = last;
    caption->unk50 = count;
    caption->charOffset -= caption->lines[last].width * 8;
    return count;
}
