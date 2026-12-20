#include "nitro/types.h"
#include "nitro/fx_types.h"

typedef struct MenuImage {
    s16 width;
    s16 height;
    u32 texParams[2];
} MenuImage;

typedef struct {
    u8 columns;
    u8 rows;
    u8 column;
    u8 row;
} CellGrid;

typedef struct ImageQuad {
    const MenuImage *image;
    s16 x;
    s16 y;
    fx32 depth;
    u16 texOffsetS;
    u16 texOffsetT;
    u16 width;
    u16 height;
    u16 color;
} ImageQuad;

typedef union RecordHeader {
    u16 raw;
    struct {
        u16 kind : 2;
        u16 rank : 3;
        u16 progress : 11;
    } bits;
} RecordHeader;

typedef struct RecordEntry {
    RecordHeader header;
    u16 active : 1;
    u16 level : 7;
    u16 category : 8;
} RecordEntry;

typedef struct ItemDef {
    int handle;
    int kind;
    u32 maxValue;
    u32 unknown0c;
    u32 iconIndex;
} ItemDef;

typedef struct ItemStock {
    u16 total;
    u16 used;
    s16 recordIndex;
    u16 unknown06;
    ItemDef *def;
} ItemStock;

typedef struct SlotPair {
    u16 first;
    u16 second;
} SlotPair;

typedef struct SaveData {
    u8 unknown0000[0x2bd8];
    u32 ownedFlags[(0x2d84 - 0x2bd8) / 4];
    SlotPair slots[8];
    u8 unknown2da4[0x2dc0 - 0x2da4];
    u32 equippedProgress[8];
    u16 category4Values[16];
} SaveData;

typedef struct MessageWindowStorage {
    u8 unknown[0x9c64];
} MessageWindowStorage;

typedef struct MenuPanel {
    int mode;
    int state;
    int closing;
    u8 unknown000c[0x34 - 0xc];
    MenuImage itemIcons[(0x670 - 0x34) / 12];
    MenuImage leftBorder;
    MenuImage rightBorder;
    MenuImage ownershipIcon;
    MenuImage maximumIcon;
    MenuImage equippedIcon;
    MenuImage gaugeImage;
    MenuImage rankIcons[5];
    u8 unknown06f4[0x3c18 - 0x6f4];
    ItemStock *items[(0x4d84 - 0x3c18) / 4];
    s16 itemCount;
    s16 cursor;
    s16 topIndex;
    u8 scrollOffset;
    u8 visibleRows;
    u8 rowHeight;
    u8 unknown4d8d[0x4db8 - 0x4d8d];
    int scrollPixels;
    u8 unknown4dbc[0x7f9c - 0x4dbc];
    MessageWindowStorage messageWindow;
    u8 unknown11c00[0x11e5c - 0x11c00];
    int lastVBlankState;
    u8 unknown11e60[4];
    u32 ownedFlags[16];
} MenuPanel;

enum { MenuItemsOffset = (u32)&((MenuPanel *)0)->items };

extern const CellGrid gMatrixPickerIconGrid_020d1660;
extern SaveData *gSaveIoStateDataTail_0205fe0c;
extern int GetVBlankCounter_01ff80d4(void);
extern RecordEntry *GetActiveRecordEntryOrNull_02029548(int index);
extern ItemStock *MatrixMenu_GetStockForRecord_020d0f34(MenuPanel *panel, const RecordEntry *record);
extern int GetPackedBitMask(const u32 *words, int bit);
extern ImageQuad *InitGridImageQuad_020cd590(ImageQuad *quad, const MenuImage *image,
                                         s16 x, s16 y, fx32 depth, u16 color, CellGrid grid);
extern ImageQuad *InitImageQuad_020cd528(ImageQuad *quad, const MenuImage *image,
                                     s16 x, s16 y, fx32 depth, u16 color);
extern void DrawItemPickerTexturedQuad_020cd854(const ImageQuad *quad, BOOL decal);
extern void DrawMenuImageModulated_020d1264(const MenuImage *images, u32 select,
                                         u32 position, fx32 depth);
extern void DrawGaugeWithNumber_020cd73c(MenuPanel *panel, int row, u32 value, u32 maxValue, int x);
extern BOOL IsDialogTransitionDone_020cfbec(MessageWindowStorage *window);
extern void UpdateMessageDialog_020cf558(MessageWindowStorage *window, BOOL handleInput);
extern u32 _fp_init_02029570(u32 progress);

#pragma opt_common_subs off

static inline u16 ReadRecordGaugeValue(u16 recordIndex, u32 rawHeader)
{
    SaveData *save = gSaveIoStateDataTail_0205fe0c;
    const SlotPair *slots = save->slots;
    const u32 *values = save->equippedProgress;
    u16 result;
    if (slots[0].first == recordIndex) result = values[0];
    else if (slots[1].first == recordIndex) result = values[1];
    else if (slots[2].first == recordIndex) result = values[2];
    else if (slots[3].first == recordIndex) result = values[3];
    else if (slots[4].first == recordIndex) result = values[4];
    else if (slots[5].first == recordIndex) result = values[5];
    else if (slots[6].first == recordIndex) result = values[6];
    else if (slots[7].first == recordIndex) result = values[7];
    else result = _fp_init_02029570((rawHeader & 0xffffu) >> 5);
    return result;
}

static inline int GetItemOwnershipRow(MenuPanel *panel, int itemHandle)
{
    BOOL owned = GetPackedBitMask(gSaveIoStateDataTail_0205fe0c->ownedFlags, itemHandle) ? TRUE : FALSE;
    BOOL marked = GetPackedBitMask(panel->ownedFlags, itemHandle) ? TRUE : FALSE;
    return owned ? 2 : (marked ? 1 : 0);
}

static inline int GetFirstDrawnRow(MenuPanel *panel)
{
    s16 requested = panel->topIndex;
    int selected = requested;
    if (requested > panel->scrollPixels / panel->rowHeight) selected = requested - 1;
    return selected;
}

void MenuPanel_DrawItemRows_020d074c(MenuPanel *panel)
{
    ImageQuad quad;
    CellGrid grid = gMatrixPickerIconGrid_020d1660;
    int y = 24 - (s16)(panel->scrollPixels & 15);
    fx32 depth = 0x3fe000;
    int top = GetFirstDrawnRow(panel);
    int row;
    ItemStock *stock;
    ItemStock *source;
    RecordEntry *record;
    ItemDef *def;
    int group;
    u32 value;

    panel->lastVBlankState = GetVBlankCounter_01ff80d4();
    if (panel->state != 0) {
        if (panel->closing == 0) {
            row = 0;
            const u8 *itemRowBase = (const u8 *)panel + top * sizeof(panel->items[0]);
            for (; row < 10; depth += 0x200, y += 16, row = (s16)(row + 1)) {
                if (top + row < panel->itemCount) {
                    stock = *(ItemStock *const *)(itemRowBase + row * sizeof(ItemStock *) + MenuItemsOffset);
                    if (stock->recordIndex < 0) {
                        record = NULL;
                    } else {
                        record = GetActiveRecordEntryOrNull_02029548((u16)stock->recordIndex);
                    }
                    if (record != NULL) {
                        source = MatrixMenu_GetStockForRecord_020d0f34(panel, record);
                    } else {
                        source = stock;
                    }
                    def = source->def;
                    grid.row = GetItemOwnershipRow(panel, def->handle);
                    if (grid.row < 2) {
                        DrawItemPickerTexturedQuad_020cd854(InitGridImageQuad_020cd590(&quad, &panel->ownershipIcon,
                            0x50, (s16)y, depth, 0x7fff, grid), FALSE);
                    }
                    if (stock->used != 0) {
                        DrawItemPickerTexturedQuad_020cd854(InitImageQuad_020cd528(&quad, &panel->equippedIcon,
                            0x58, (s16)(y + 8), depth, 0x7fff), FALSE);
                    }
                    DrawMenuImageModulated_020d1264(panel->itemIcons,
                        ((u32)(u16)def->iconIndex << 16) | 0x7fff,
                        ((u32)0x58 << 16) | (u16)(s16)y, depth);
                    if (def->kind == 4) {
                        group = def->handle - 0xd0;
                        if (group % 5 == 4) {
                            DrawItemPickerTexturedQuad_020cd854(InitImageQuad_020cd528(&quad, &panel->maximumIcon,
                                0xd4, (s16)(y + 1), depth, 0x7fff), FALSE);
                        } else {
                            DrawGaugeWithNumber_020cd73c(panel, row,
                                gSaveIoStateDataTail_0205fe0c->category4Values[(u16)(group / 5)], def->maxValue, 0xd3);
                        }
                    } else if (record != NULL) {
                        if (record->level == 100) {
                            DrawItemPickerTexturedQuad_020cd854(InitImageQuad_020cd528(&quad, &panel->maximumIcon,
                                0xc3, (s16)(y + 1), depth, 0x7fff), FALSE);
                        }
                        const u32 rank = record->header.bits.rank;
                        if (rank != 0) {
                            DrawItemPickerTexturedQuad_020cd854(InitImageQuad_020cd528(&quad,
                                &panel->rankIcons[rank - 1], 0xd8, (s16)y, depth, 0x7fff), FALSE);
                        } else {
                            value = ReadRecordGaugeValue((u16)stock->recordIndex, record->header.raw);
                            DrawGaugeWithNumber_020cd73c(panel, row, value, def->maxValue, 0xd3);
                        }
                    }
                }
                DrawItemPickerTexturedQuad_020cd854(InitImageQuad_020cd528(&quad, &panel->leftBorder,
                    0x58, (s16)y, depth, 0x7fff), FALSE);
                DrawItemPickerTexturedQuad_020cd854(InitImageQuad_020cd528(&quad, &panel->rightBorder,
                    0xd8, (s16)y, depth, 0x7fff), FALSE);
            }
        } else {
            UpdateMessageDialog_020cf558(&panel->messageWindow, IsDialogTransitionDone_020cfbec(&panel->messageWindow));
        }
    }
}
