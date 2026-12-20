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

extern u16 *UpdateFieldWidgetLayer_020736b4(int layer);

void MapStageCaptionLine_020ce75c(StageCaption *caption, StageTextLine *line, int palette)
{
    u16 *map = UpdateFieldWidgetLayer_020736b4(0xb);
    int firstTile;
    int rowIndex;
    int x;
    int width;
    int tile;
    u16 *row;

    if (caption->hidden) {
        return;
    }
    firstTile = caption->tileBase + line->offset;
    tile = firstTile;
    width = line->width;
    row = map + 0x20;
    for (rowIndex = 0; rowIndex < 2; rowIndex++) {
        for (x = line->charStart; x < line->charStart + width; x++) {
            if (x < 0 || x > 0x1f) {
                tile++;
            } else {
                row[x] = tile | (palette << 12);
                tile++;
            }
        }
        tile = firstTile + 30;
        row += 0x20;
    }
}
