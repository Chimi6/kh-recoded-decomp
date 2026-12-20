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

extern void (*gStageCaptionStates_020cfaa8[])(StageCaption *caption);
extern void SetStageCaptionState_020ce3dc(StageCaption *caption, int state);
extern void CallVirtualHandlerSlot1_02001574(void *object, int arg);
extern void DrawStageCaptionLine_020ce4ac(StageCaption *caption, StageTextLine *line, int style);
extern void Text_UploadTileBuffer_02001520(void *layer);

void CloseStageCaptionNotice_020cf340(StageCaption *caption)
{
    int i;
    int count;
    StageTextLine *lines;
    int style;

    if (caption->state != 3) {
        return;
    }
    SetStageCaptionState_020ce3dc(caption, caption->previousState);
    switch (caption->state) {
    case 0:
        lines = caption->lines;
        count = caption->unk50;
        style = 1;
        break;
    case 1:
        count = 1;
        caption->lineCount = count;
        lines = &caption->line;
        style = 0;
        break;
    case 2:
        lines = caption->queued;
        count = caption->queuedCount;
        style = 2;
        break;
    default:
        count = 0;
        break;
    }
    caption->charOffset = 0;
    CallVirtualHandlerSlot1_02001574(caption, 0);
    for (i = 0; i < count; i++) {
        DrawStageCaptionLine_020ce4ac(caption, &lines[i], style);
        caption->charOffset += lines[i].width * 8;
    }
    Text_UploadTileBuffer_02001520(caption);
    gStageCaptionStates_020cfaa8[caption->state](caption);
}
