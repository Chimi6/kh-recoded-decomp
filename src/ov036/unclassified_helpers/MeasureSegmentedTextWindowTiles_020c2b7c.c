#include "nitro/types.h"

typedef struct Ov036TextWindowSize {
    int width;
    int height;
} Ov036TextWindowSize;

typedef struct Ov036TextWindowFont {
    void *resource;
    u16 (*splitChar)(const void **text);
} Ov036TextWindowFont;

typedef struct Ov036TextWindowState {
    u8 pad_0000[0x644c];
    Ov036TextWindowFont mainFont;
    u8 pad_6454[0x68a0 - 0x6454];
    int choiceResult;
    u8 pad_68a4[4];
    Ov036TextWindowFont subFont;
} Ov036TextWindowState;

extern Ov036TextWindowState *gTextWindowResourceTable_020c3844;

void MeasureSegmentedTextWindowTiles_020c2b7c(Ov036TextWindowSize *outTiles, int screen, const u16 *text, int padX, int padY);

extern int LengthTerminatedHalfwords(const u16 *text);
extern u16 *copy_padded_utf16_string_02022a74(u16 *destination, const u16 *source, int count);
extern void *NNSi_FndAllocFromDefaultHeapEx_0202a19c(unsigned int bytes, int alignment);
extern void NNSi_FndFreeFromDefaultHeap_0202a1c4(void *buffer);
extern Ov036TextWindowSize G2D_MeasureTextRectangle_02016c18(const void *font, int horizontalSpacing, int verticalSpacing, const u16 *text);

static inline u16 *CopyWindowText(const u16 *text)
{
    int unitCount = LengthTerminatedHalfwords(text);
    u16 *copy = NNSi_FndAllocFromDefaultHeapEx_0202a19c((LengthTerminatedHalfwords(text) + 1) * sizeof(u16), -4);
    copy_padded_utf16_string_02022a74(copy, text, unitCount);
    copy[unitCount] = 0;
    return copy;
}

void MeasureSegmentedTextWindowTiles_020c2b7c(Ov036TextWindowSize *outTiles, int screen, const u16 *text, int padX, int padY)
{
    u16 *copy;
    u16 *segments[10];
    int count;
    u16 *cursor;
    void *font;
    int i;
    Ov036TextWindowSize tiles;
    Ov036TextWindowSize measured;

    font = &gTextWindowResourceTable_020c3844->mainFont;
    if (screen == 1) {
        font = &gTextWindowResourceTable_020c3844->subFont;
    }
    copy = CopyWindowText(text);
    count = 0;
    if (copy != NULL) {
        segments[count++] = copy;
        for (cursor = copy; *cursor != 0; cursor++) {
            if (*cursor == 3) {
                *cursor++ = 0;
                segments[count] = cursor;
                count += 1;
            }
        }
    }
    int maxWidth = 0;
    int maxHeight = 0;
    for (i = 0; i < count; i++) {
        measured = G2D_MeasureTextRectangle_02016c18(font, 0, 2, segments[i]);
        tiles = measured;
        if (tiles.width < 16) {
            tiles.width = 16;
        }
        tiles.width += padX;
        tiles.height += padY;
        tiles.width = (tiles.width + 7) / 8 < 28 ? (tiles.width + 7) / 8 : 28;
        tiles.height = (tiles.height + 7) / 8;
        if (tiles.width > 30) {
            tiles.width = 30;
        }
        if (tiles.height > 22) {
            tiles.height = 22;
        }
        if (maxWidth < tiles.width) {
            maxWidth = tiles.width;
        }
        if (maxHeight < tiles.height) {
            maxHeight = tiles.height;
        }
    }
    tiles.width = maxWidth;
    tiles.height = maxHeight;
    NNSi_FndFreeFromDefaultHeap_0202a1c4(copy);
    *outTiles = tiles;
}
