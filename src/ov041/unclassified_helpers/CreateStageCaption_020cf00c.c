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

extern void MI_CpuFill8_01ff8830(void *dst, int value, u32 size);
extern BOOL HasPendingSceneValue_02072b84(void);
extern void InitStageCaption_020ce314(StageCaption *caption);
extern void LoadStageCaptionChars_020ce3a4(StageCaption *caption);

void CreateStageCaption_020cf00c(StageCaption *caption)
{
    MI_CpuFill8_01ff8830(caption, 0, sizeof(StageCaption));
    caption->line.fixedStart = TRUE;
    caption->notice.fixedStart = TRUE;
    caption->hidden = HasPendingSceneValue_02072b84();
    InitStageCaption_020ce314(caption);
    LoadStageCaptionChars_020ce3a4(caption);
}
