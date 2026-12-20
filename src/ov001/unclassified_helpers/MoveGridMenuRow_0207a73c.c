#include "nitro/types.h"

typedef struct GridNavigation {
    s32 lastIndex;
    u8 reserved04[0xc];
    void *windows;
    u16 cellWidth, cellHeight;
    u16 pageRows, rowCount, columnCount;
    u16 x, y, width, height;
    u16 selectedCell, firstRow;
} GridNavigation;

typedef struct GridMenu {
    u8 reserved00[8];
    s32 mode;
    u8 reserved0c[0x54 - 0xc];
    GridNavigation grid;
} GridMenu;

typedef struct GridMenuRoot {
    u8 reserved00[4];
    GridMenu menu;
} GridMenuRoot;

typedef enum GridRowDirection {
    GRID_ROW_UP,
    GRID_ROW_DOWN,
    GRID_PAGE_UP,
    GRID_PAGE_DOWN
} GridRowDirection;

extern GridMenuRoot *gMessageWindowWork_020a04c4;
extern void DrawGridMenuCells_02079790(void *menu, s32 flag);
extern void PlaySoundEffect_0204d924(s32 sound, s32 arg);

BOOL MoveGridMenuRow_0207a73c(u32 direction)
{
    GridMenuRoot *root = gMessageWindowWork_020a04c4;
    GridMenu *menu = &root->menu;
    GridNavigation *grid = &menu->grid;
    BOOL changed = FALSE;
    s32 columns, selected, column, row;
    if (grid->windows == NULL || menu->mode != 6) {
        return FALSE;
    }
    columns = grid->columnCount;
    selected = grid->selectedCell;
    column = selected % columns;
    row = selected / columns;
    switch (direction) {
    case GRID_ROW_UP:
        if (row > 0) {
            row--;
        } else {
            row = grid->rowCount - 1;
        }
        changed = TRUE;
        break;
    case GRID_ROW_DOWN:
        if (row < grid->rowCount - 1) {
            row++;
            changed = TRUE;
            break;
        }
        row = 0;
        changed = TRUE;
        break;
    case GRID_PAGE_UP:
        if (row > 0) {
            grid->firstRow -= grid->pageRows;
            row -= grid->pageRows;
            if (row < 0) {
                grid->firstRow = 0;
                row = 0;
            }
            changed = TRUE;
        }
        break;
    case GRID_PAGE_DOWN:
        if (row < grid->rowCount - 1) {
            grid->firstRow += grid->pageRows;
            row += grid->pageRows;
            if (row > grid->rowCount - 1) {
                grid->firstRow = grid->rowCount - grid->pageRows;
                row = grid->rowCount - 1;
            }
            changed = TRUE;
        }
        break;
    }
    grid->selectedCell = column + row * grid->columnCount;
    if (changed) {
        DrawGridMenuCells_02079790(&root->menu, FALSE);
        PlaySoundEffect_0204d924(0, 0);
    }
    return changed;
}
