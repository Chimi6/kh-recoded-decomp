#include "nitro/types.h"

typedef struct ItemReportRoute {
    u32 kind;
    int id;
} ItemReportRoute;

typedef struct ItemReportTextLayer {
    u8 state[0x34];
} ItemReportTextLayer;

typedef struct ItemReportTextBank {
    void *archive;
    u32 count;
    void *data;
} ItemReportTextBank;

typedef struct ItemReportGridState {
    u8 unknown_00[0x20];
    u32 *cells;
    int width;
    u8 unknown_28[8];
    int cursor;
    int scrollPixels;
} ItemReportGridState;

typedef struct ItemReportMenu {
    int selectedIndex;
    u8 unknown_00004[0x20 - 4];
    ItemReportTextLayer summary;
    ItemReportTextLayer labels;
    ItemReportTextLayer title;
    ItemReportTextLayer description;
    u8 unknown_000f0[0x110a4 - 0xf0];
    ItemReportGridState grid;
    u8 unknown_110dc[12];
    ItemReportTextBank labelBank;
    ItemReportTextBank detailBank;
    u8 unknown_11100[8];
    BOOL detailOpen;
    u8 unknown_1110c[12];
    const u16 *itemName;
    const u16 *itemDescription;
    int detailKind;
} ItemReportMenu;

typedef struct ItemReportRecord {
    u32 unknown_00;
    int kind;
    u8 unknown_08[0x40 - 8];
    const u16 *name;
    const u16 *description;
} ItemReportRecord;

typedef struct ItemReportSecondaryRecord {
    u8 unknown_00[0x28];
    const u16 *name;
    const u16 *description;
} ItemReportSecondaryRecord;

typedef struct ItemReportRecipe {
    u32 unknown_00;
    int firstItem;
    int secondItem;
    int resultItem;
} ItemReportRecipe;

typedef struct ItemReportGridEntry {
    int id;
} ItemReportGridEntry;

extern u32 gItemReportIdentifiers_020c1998[];
extern u16 gItemReportRecipePairFormat_020c28ac[];
extern ItemReportRecord *GetRecordSlotPair0Entry_02051ec8(int);
extern ItemReportSecondaryRecord *GetRecordSlotPair1Entry_02051ef4(int);
extern ItemReportRecipe *GetRecordSlot6Entry_02052108(int);
extern int SPrintfUnbounded_0202e060(u16 *, const u16 *, ...);
extern void *GetPackedFileEntry_020ba2a8(ItemReportTextBank *, int);
extern void CallVirtualHandlerSlot1_02001574(ItemReportTextLayer *, int);
extern void Text_UploadTileBuffer_02001520(ItemReportTextLayer *);
extern void DrawShadowedAnchoredText_020bffe0(ItemReportTextLayer *, int, int, int, u32, const void *);
extern void DrawShadowedTextFitted_020c00a0(ItemReportTextLayer *, u32, u32, u32, u32, const void *, int);
extern void DrawItemGridTextWithShadow_020c0044(ItemReportTextLayer *, int, int, int, int, const void *);
extern u32 GetGridCell_020c0a48(int, int, ItemReportMenu *);
extern BOOL IsEntryFlagSet_020c1320(int, int);

void RefreshItemReportText_020bfa18(int refresh, ItemReportMenu *menu)
{
    u16 recipes[10][50];
    ItemReportTextBank *labelBank = &menu->labelBank;
    ItemReportTextBank *detailBank = &menu->detailBank;
    ItemReportRecord *record;
    ItemReportRecipe *recipe;
    ItemReportSecondaryRecord *secondary;
    int recipeCount = 0;
    BOOL showRecipeLabel = FALSE;

    const ItemReportRoute *route = (const ItemReportRoute *)gItemReportIdentifiers_020c1998 + menu->selectedIndex;
    int resultId;
    int i;
    const u16 *firstName;
    const void *text;
    int y;
    int columns;
    int selectedCell;
    int id;

    menu->detailKind = 0;
    switch (route->kind) {
    case 0:
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
        resultId = route->id;
        record = GetRecordSlotPair0Entry_02051ec8(resultId);
        menu->itemName = record->name;
        menu->itemDescription = record->description;
        switch (route->kind) {
        case 3:
        case 4:
            menu->detailKind = 2;
            break;
        }
        switch (record->kind) {
        case 2:
        case 3: {
            for (i = 0; i < 333; i++) {
                recipe = GetRecordSlot6Entry_02052108(i);
                if (recipe->resultItem == resultId) {
                    firstName = GetRecordSlotPair0Entry_02051ec8(recipe->firstItem)->name;
                    SPrintfUnbounded_0202e060(recipes[recipeCount], gItemReportRecipePairFormat_020c28ac,
                                     firstName, GetRecordSlotPair0Entry_02051ec8(recipe->secondItem)->name);
                    recipeCount++;
                    menu->detailKind = 1;
                    if (recipeCount >= 10) break;
                }
            }

            showRecipeLabel = TRUE;
            break;
        }
        }
        break;
    case 1:
        secondary = GetRecordSlotPair1Entry_02051ef4(route->id);
        menu->itemName = secondary->name;
        menu->itemDescription = secondary->description;
        break;
    case 2:
        menu->itemName = GetPackedFileEntry_020ba2a8(detailBank, route->id);
        menu->itemDescription = GetPackedFileEntry_020ba2a8(detailBank, route->id + 1);
        break;
    }

    if ((u32)(refresh + 1) <= 1) {
        text = GetPackedFileEntry_020ba2a8(labelBank, 1);
        CallVirtualHandlerSlot1_02001574(&menu->summary, 0);
        if (showRecipeLabel) {
            DrawShadowedAnchoredText_020bffe0(&menu->summary, 4, 2, 3, 0, text);
        }
        Text_UploadTileBuffer_02001520(&menu->summary);
        y = 4 - menu->grid.scrollPixels;
        CallVirtualHandlerSlot1_02001574(&menu->labels, 0);
        DrawShadowedAnchoredText_020bffe0(&menu->labels, 4, y, 5, 0,
                                         GetPackedFileEntry_020ba2a8(labelBank, 2));
        DrawShadowedAnchoredText_020bffe0(&menu->labels, 4, y + 0x70, 5, 0,
                                         GetPackedFileEntry_020ba2a8(labelBank, 3));
        DrawShadowedAnchoredText_020bffe0(&menu->labels, 4, y + 0xc0, 5, 0,
                                         GetPackedFileEntry_020ba2a8(labelBank, 4));
        DrawShadowedAnchoredText_020bffe0(&menu->labels, 4, y + 0xf0, 5, 0,
                                         GetPackedFileEntry_020ba2a8(labelBank, 5));
        DrawShadowedAnchoredText_020bffe0(&menu->labels, 4, y + 0x160, 5, 0,
                                         GetPackedFileEntry_020ba2a8(labelBank, 6));
        DrawShadowedAnchoredText_020bffe0(&menu->labels, 4, y + 0x1b0, 5, 0,
                                         GetPackedFileEntry_020ba2a8(labelBank, 7));
        DrawShadowedAnchoredText_020bffe0(&menu->labels, 4, y + 0x1e0, 5, 0,
                                         GetPackedFileEntry_020ba2a8(labelBank, 8));
        DrawShadowedAnchoredText_020bffe0(&menu->labels, 4, y + 0x210, 5, 0,
                                         GetPackedFileEntry_020ba2a8(labelBank, 9));
        DrawShadowedAnchoredText_020bffe0(&menu->labels, 4, y + 0x250, 5, 0,
                                         GetPackedFileEntry_020ba2a8(labelBank, 10));
        Text_UploadTileBuffer_02001520(&menu->labels);
    }
    if (refresh != 1 && refresh != -1) return;

    ItemReportGridState *grid = &menu->grid;
    columns = grid->width;
    selectedCell = grid->cursor;
    id = ((ItemReportGridEntry *)GetGridCell_020c0a48(selectedCell % columns,
                                            selectedCell / columns, menu))->id;
    if (!menu->detailOpen) {
        CallVirtualHandlerSlot1_02001574(&menu->title, 0);
        if (IsEntryFlagSet_020c1320(0, id)) text = menu->itemName;
        else text = GetPackedFileEntry_020ba2a8(labelBank, 11);
        DrawShadowedTextFitted_020c00a0(&menu->title, 4, 4, 3, 0, text, 104);
        Text_UploadTileBuffer_02001520(&menu->title);
        CallVirtualHandlerSlot1_02001574(&menu->description, 0);
        if (IsEntryFlagSet_020c1320(0, id)) {
            DrawItemGridTextWithShadow_020c0044(&menu->description, 0, 4, 1, 8, menu->itemDescription);
        }
        Text_UploadTileBuffer_02001520(&menu->description);
        return;
    }

    text = GetPackedFileEntry_020ba2a8(labelBank, 12);
    int rowY;
    int line = 0;
    CallVirtualHandlerSlot1_02001574(&menu->title, 0);
    rowY = 4;
    DrawShadowedAnchoredText_020bffe0(&menu->title, rowY, rowY, 3, 0, text);
    Text_UploadTileBuffer_02001520(&menu->title);
    CallVirtualHandlerSlot1_02001574(&menu->description, 0);
    if (menu->detailKind == 1) {
        if (IsEntryFlagSet_020c1320(0, id)) {
            for (; line < recipeCount; line++, rowY += 16) {
                DrawShadowedAnchoredText_020bffe0(&menu->description, 0, rowY, 1, 0, recipes[line]);
            }
        } else {
            DrawShadowedAnchoredText_020bffe0(&menu->description, 0, 4, 1, 0,
                                             GetPackedFileEntry_020ba2a8(labelBank, 11));
        }
    } else {
        if (IsEntryFlagSet_020c1320(0, id)) {
            text = GetPackedFileEntry_020ba2a8(labelBank, 13);
        } else {
            text = GetPackedFileEntry_020ba2a8(labelBank, 11);
        }
        DrawShadowedAnchoredText_020bffe0(&menu->description, 0, 4, 1, 0, text);
    }
    Text_UploadTileBuffer_02001520(&menu->description);
}
