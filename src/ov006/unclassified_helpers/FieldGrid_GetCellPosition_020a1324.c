#include "nitro/types.h"
#include "nitro/fx_types.h"

#define FX32_SHIFT 12

#pragma opt_propagation off

typedef struct GridInfo {
    fx32 originX;
    fx32 originZ;
    fx32 cellSize;
    s16 rows;
    s16 columns;
} GridInfo;

extern fx32 FixedPointMultiply12(fx32 left, fx32 right);

void FieldGrid_GetCellPosition_020a1324(
    GridInfo *grid, int row, int column, VecFx32 *out)
{
    fx32 halfRows = grid->rows;
    fx32 rowOffset = row << FX32_SHIFT;
    VecFx32 *position = out;
    fx32 halfColumns;
    fx32 top;
    fx32 left;

    halfRows <<= FX32_SHIFT;
    halfRows >>= 1;
    top = -halfRows;
    halfColumns = grid->columns;
    halfColumns <<= FX32_SHIFT;
    halfColumns >>= 1;
    left = -halfColumns;

    position->x = grid->originX +
                  FixedPointMultiply12(left + (column << FX32_SHIFT), grid->cellSize) +
                  (grid->cellSize >> 1);
    position->y = 0;
    position->z = grid->originZ +
                  FixedPointMultiply12(top + rowOffset, grid->cellSize) +
                  (grid->cellSize >> 1);
}
