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

extern void *GetFieldSceneManager_0207123c(void);
extern void ClearTileTableRect_020b9d54(void *table, int layer, int x, int y, int width, int height);
extern void MarkTileTableRowDirty_020b9e00(void *table, int layer);
extern void MapStageCaptionLine_020ce75c(StageCaption *caption, StageTextLine *line, int palette);

void StageCaptionState0_020cedac(StageCaption *caption)
{
    int i;
    StageTextLine *line;

    if (!caption->hidden) {
        ClearTileTableRect_020b9d54(GetFieldSceneManager_0207123c(), 0xb, 0, 1, 0x20, 2);
    }
    for (i = 0; i < caption->lineCount; i++) {
        line = &caption->lines[i];
        if (line->charBase < line->charStart) {
            line->charStart -= 3;
            if (line->charStart < line->charBase) {
                line->charStart = line->charBase;
            }
        }
        MapStageCaptionLine_020ce75c(caption, line, 9);
    }
    if (!caption->hidden && caption->lineCount > 0) {
        MarkTileTableRowDirty_020b9e00(GetFieldSceneManager_0207123c(), 0xb);
    }
}
