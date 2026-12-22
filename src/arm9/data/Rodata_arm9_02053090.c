#include "nitro/types.h"

extern void G2D_ClearCharacterCanvas2D_020174e4(void);
extern void G2D_DrawGlyphOnCanvas_020170f8(void);
extern void G2D_FillCanvasRectangle_02017564(void);

void (*const data_02053090[3])(void) = {
    G2D_DrawGlyphOnCanvas_020170f8,
    G2D_ClearCharacterCanvas2D_020174e4,
    G2D_FillCanvasRectangle_02017564,
};
