#include "nitro/types.h"
#include "nnsys/g2d.h"

typedef struct StageTextFrame {
    u16 x;
    u16 y;
    u16 width;
    u16 height;
    u16 charBase;
    u16 palette;
    u16 hSpace;
    u16 vSpace;
} StageTextFrame;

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

extern const StageTextFrame gStageCaptionFrame_020cf884;
extern void *GetSceneFont_020711bc(void);
extern BOOL InitTextLayerAt_020014b0(void *layer, int bgLayer, void *charBase, void *font, StageTextFrame *frame);
extern u32 MakePrimaryVramKey_02073634(u32 id);
extern void LoadPackedFileView_020ba25c(void **view, u32 fileId, BOOL compressed);

void InitStageCaption_020ce314(StageCaption *caption)
{
    StageTextFrame frame = gStageCaptionFrame_020cf884;

    InitTextLayerAt_020014b0(caption, 3, NULL, GetSceneFont_020711bc(), &frame);
    LoadPackedFileView_020ba25c(&caption->messages, MakePrimaryVramKey_02073634(1), TRUE);
}
