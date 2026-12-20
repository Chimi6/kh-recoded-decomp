#include "nitro/types.h"
#include "nnsys/g2d.h"

typedef struct StageTextLine {
    unsigned int messageId;
    s16 charStart;
    s16 charBase;
    u16 width;
    u16 rows;
    int offset;
    int fixedStart;
} StageTextLine;

typedef struct StageCaptionFrameTiles {
    unsigned int offsets[5];
} StageCaptionFrameTiles;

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

extern const StageCaptionFrameTiles gStageCaptionFrameTiles_020cf894;
extern const u16 gStageCaptionTextFormat_020cff10[];
extern void MIi_CpuCopyFast_01ff878c(const void *src, void *dest, unsigned int size);
extern const u16 *GetPackedFileEntry_020ba2a8(void *messages, int index);
extern u16 *FormatPackedWideText_020ba2e0(void *messages, int index, u16 *buffer, int capacity, ...);
extern int GetHudLabelId_02072d44(int labelIndex);
extern int OS_SNPrintf_0202e080(u16 *buffer, int capacity, const u16 *format, ...);
extern int GetTextLayerLineWidth_02001908(void *layer, const u16 *text, const u16 **nextLine);
extern void *GetFieldFont1_020711c8(void);
extern void *GetSceneFont_020711bc(void);
extern void Obj_SetField14_02001490(void *layer, void *font);
extern void DrawTextAnchored_020015a0(void *layer, int x, int y, int color, unsigned int flags, const u16 *text);

void DrawStageCaptionLine_020ce4ac(StageCaption *caption, StageTextLine *line, int style)
{
    u16 text[0x40];
    StageCaptionFrameTiles tiles;
    int last;
    u8 *chars;
    unsigned int frame;
    int i;
    u8 *dst;
    u8 *cursor;
    int width;

    chars = caption->unpackedChars->pRawData;
    tiles = gStageCaptionFrameTiles_020cf894;
    frame = tiles.offsets[style];
    last = line->width - 1;
    dst = caption->surface->chars + line->offset * 0x20;
    cursor = dst + 0x20;

    MIi_CpuCopyFast_01ff878c(chars + frame, dst, 0x20);
    MIi_CpuCopyFast_01ff878c(chars + frame + 0x60, dst + last * 0x20, 0x20);
    for (i = 0; i < line->width - 2; i++) {
        MIi_CpuCopyFast_01ff878c(chars + frame + 0x40, cursor, 0x20);
        cursor += 0x20;
    }

    cursor = dst + 0x3e0;
    MIi_CpuCopyFast_01ff878c(chars + frame + 0x20, dst + 0x3c0, 0x20);
    MIi_CpuCopyFast_01ff878c(chars + frame + 0xa0, dst + 0x3c0 + last * 0x20, 0x20);
    for (i = 0; i < line->width - 2; i++) {
        MIi_CpuCopyFast_01ff878c(chars + frame + 0x80, cursor, 0x20);
        cursor += 0x20;
    }

    if (style == 4) {
        return;
    }
    switch (style) {
    case 0:
        OS_SNPrintf_0202e080(text, 0x40, gStageCaptionTextFormat_020cff10, GetPackedFileEntry_020ba2a8(&caption->messages, line->messageId));
        break;
    case 2:
        FormatPackedWideText_020ba2e0(&caption->messages, 0xd, text, 0x40, GetHudLabelId_02072d44(line->messageId), line->rows);
        break;
    default:
        OS_SNPrintf_0202e080(text, 0x40, gStageCaptionTextFormat_020cff10, GetHudLabelId_02072d44(line->messageId));
        break;
    }
    width = GetTextLayerLineWidth_02001908(caption, text, 0);
    if (width >= line->width * 8 - 12) {
        Obj_SetField14_02001490(caption, GetFieldFont1_020711c8());
        width = GetTextLayerLineWidth_02001908(caption, text, 0);
    }
    DrawTextAnchored_020015a0(caption, line->offset * 8 + (line->width * 8 - width) / 2, 4, 2, 0x209, text);
    Obj_SetField14_02001490(caption, GetSceneFont_020711bc());
}
