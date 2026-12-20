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

extern void SetStageCaptionLine_020ce3ec(StageCaption *caption, StageTextLine *line, u32 messageId, int rows, int columns,
                                BOOL fixedStart);
extern void DrawStageCaptionLine_020ce4ac(StageCaption *caption, StageTextLine *line, int arg);
extern void UploadStageCaptionLayer_020ce494(StageCaption *caption);
extern void MapStageCaptionLine_020ce75c(StageCaption *caption, StageTextLine *line, int palette);
extern void *GetFieldSceneManager_0207123c(void);
extern void MarkTileTableRowDirty_020b9e00(void *table, int layer);
extern void SetStageCaptionState_020ce3dc(StageCaption *caption, int state);

void ShowStageCaptionNotice_020cf2c4(StageCaption *caption, u32 messageId)
{
    SetStageCaptionLine_020ce3ec(caption, &caption->notice, messageId, 0, 3, FALSE);
    DrawStageCaptionLine_020ce4ac(caption, &caption->notice, 3);
    UploadStageCaptionLayer_020ce494(caption);
    MapStageCaptionLine_020ce75c(caption, &caption->notice, 9);
    if (!caption->hidden) {
        MarkTileTableRowDirty_020b9e00(GetFieldSceneManager_0207123c(), 0xb);
    }
    SetStageCaptionState_020ce3dc(caption, 3);
}
