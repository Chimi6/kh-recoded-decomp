#include "nitro/types.h"

#pragma opt_propagation off

typedef struct ScreenData {
    u16 pixelWidth;
    u16 pixelHeight;
    u16 colorMode;
    u16 screenFormat;
    u32 byteSize;
    u16 tiles[1];
} ScreenData;

extern int GetTiledPixelIndex_020bf2c8(int x, int y, int width, int height);

void CopyScreenRectRightToLeft_020bf350(void *unusedDestination, ScreenData *screen,
                             int sourceX, int sourceY, int destinationX, int destinationY,
                             int destinationWidth, int destinationHeight, int width, int height)
{
#pragma unused(unusedDestination)
    int sourceByteOffset;
    u16 *tiles;
    int x;
    int destinationColumn;
    int destinationRow = destinationY;
    const int sourceLimit = sourceX + width;
    const int destinationLimit = destinationX + width;
    const int sourceWidth = (u32)screen->pixelWidth >> 3;
    const int sourceHeight = (u32)screen->pixelHeight >> 3;
    tiles = screen->tiles;
    int endY = sourceY + height;

    if (sourceY < endY) {
        for (; sourceY < endY; ++sourceY, ++destinationRow) {
            x = sourceLimit - 1;
            destinationColumn = destinationLimit - 1;
            for (; x >= sourceX; --x, --destinationColumn) {
                sourceByteOffset = 2 * GetTiledPixelIndex_020bf2c8(x, sourceY, sourceWidth, sourceHeight);
                int destinationByteOffset = 2 * GetTiledPixelIndex_020bf2c8(destinationColumn, destinationRow,
                                                                  destinationWidth, destinationHeight);
                *(u16 *)((u8 *)tiles + destinationByteOffset) = *(u16 *)((u8 *)tiles + sourceByteOffset);
            }
        }
    }
}
