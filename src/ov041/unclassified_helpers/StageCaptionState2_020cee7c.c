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

extern BOOL SlideStageCaptionLines_020ce7fc(StageCaption *caption, StageTextLine *lines, int count);
extern void ResetStageCaptionLines_020ce47c(StageCaption *caption);
extern void SetStageCaptionState_020ce3dc(StageCaption *caption, int state);

void StageCaptionState2_020cee7c(StageCaption *caption)
{
    if (!SlideStageCaptionLines_020ce7fc(caption, caption->queued, caption->queuedCount)) {
        return;
    }
    if (caption->lineCount < caption->queuedCount) {
        return;
    }
    ResetStageCaptionLines_020ce47c(caption);
    SetStageCaptionState_020ce3dc(caption, 5);
}
