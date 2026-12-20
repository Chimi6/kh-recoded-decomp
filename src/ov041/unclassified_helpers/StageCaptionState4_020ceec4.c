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

extern BOOL CombineStageCaptionTriple_020cec8c(StageCaption *caption);
extern BOOL QueueCombinedCaptionPair_020ceb24(StageCaption *caption);
extern void QueueStageCaptionLines_020ce9a0(StageCaption *caption);
extern void MapStageCaptionLine_020ce75c(StageCaption *caption, StageTextLine *line, int palette);
extern void PlaySoundEffect_0204d924(int seqArcNo, int index);
extern void SetBrightnessAndSyncMain_02029e7c(int brightness);
extern void SetStageCaptionState_020ce3dc(StageCaption *caption, int state);

void StageCaptionState4_020ceec4(StageCaption *caption)
{
    int i;
    int brightness;

    if (caption->unk4c == 0) {
        if (!CombineStageCaptionTriple_020cec8c(caption) && !QueueCombinedCaptionPair_020ceb24(caption)) {
            QueueStageCaptionLines_020ce9a0(caption);
        }
        for (i = 0; i < caption->queuedCount; i++) {
            MapStageCaptionLine_020ce75c(caption, &caption->queued[i], 1);
        }
        PlaySoundEffect_0204d924(0x1a0, 0x2d);
    }
    if (++caption->unk4c >= 10) {
        SetStageCaptionState_020ce3dc(caption, 2);
        brightness = 0;
    } else {
        brightness = 16 - caption->unk4c * 16 / 10;
    }
    SetBrightnessAndSyncMain_02029e7c(brightness);
}
