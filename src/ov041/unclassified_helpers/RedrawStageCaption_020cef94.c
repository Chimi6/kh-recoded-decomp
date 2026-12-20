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

extern void DrawStageCaptionLines_020ce950(StageCaption *caption, StageTextLine *lines, int count, int palette);
extern void Text_UploadTileBuffer_02001520(void *layer);

void RedrawStageCaption_020cef94(StageCaption *caption)
{
    switch (caption->state) {
    case 0:
        DrawStageCaptionLines_020ce950(caption, caption->lines, caption->unk50, 9);
        break;
    case 1:
        DrawStageCaptionLines_020ce950(caption, &caption->line, 1, 9);
        break;
    case 2:
        DrawStageCaptionLines_020ce950(caption, caption->queued, caption->queuedCount, 1);
        break;
    case 3:
        DrawStageCaptionLines_020ce950(caption, &caption->notice, 1, 1);
        break;
    default:
        return;
    }
    Text_UploadTileBuffer_02001520(caption);
}
