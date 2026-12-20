#include "nitro/types.h"
#include "nnsys/g2d.h"
typedef struct ItemScreen {
    u8 unknown00000[0x12d04];
    u8 hintBackground[0x1000];
    u8 hintTiles[0x1000];
} ItemScreen;
typedef struct ItemHintState {
    u32 unknown;
    u32 colors[2];
} ItemHintState;
extern ItemHintState gItemScreenSharedState_020ca380;
extern void MIi_CpuCopyFast_01ff878c(const void *source, void *destination, u32 size);
extern void G2D_InitializeLinearCanvas_02017a2c(NNSG2dCharCanvas *canvas, void *tiles, int width, int height, NNSG2dCharaColorMode mode);
extern NNSG2dFont *GetMenuFont10_020bc994(void);
extern int NNSi_G2dFontGetTextHeight_02016b4c(const NNSG2dFont *font, int spacing, const void *text);
extern void DrawNnsG2dText_02017ff0(const NNSG2dTextCanvas *canvas, int x, int y, int color,
    const void *text, NNSG2dTagCallback callback, void *context, NNSiG2dTextDirection direction);
extern void SelectChooserValueByIndex_020c5930(u16 tag, NNSG2dTagCallbackInfo *info);
extern void DC_FlushRange_0200344c(const void *start, u32 size);
extern void GX_LoadBG3Char_02007b70(const void *tiles, u32 offset, u32 size);
extern u16 *G2_GetBG3ScrPtr_02006f80(void);
extern void FillBackgroundTileRectangle_02017adc(u16 *screen, int width, int height, int x, int y, int screenWidth, int charOffset, int palette);
static inline const NNSG2dFont *CanvasFont(const NNSG2dTextCanvas *canvas)
{
    return canvas->pFont;
}
static inline u8 GlyphOrientation(const NNSG2dFont *font)
{
    return font->pRes->pGlyph->flags;
}
static inline int MeasureCanvasTextHeight(const NNSG2dTextCanvas *canvas, const void *text)
{
    return NNSi_G2dFontGetTextHeight_02016b4c(canvas->pFont, canvas->vSpace, text);
}
static inline void InitTextCanvas(NNSG2dTextCanvas *textCanvas, NNSG2dCharCanvas *charCanvas, NNSG2dFont *font, int hSpace, int vSpace)
{
    textCanvas->pCanvas = charCanvas;
    textCanvas->pFont = font;
    textCanvas->hSpace = hSpace;
    textCanvas->vSpace = vSpace;
}
static inline NNSiG2dTextDirection GetTextDirection(const NNSG2dFont *font)
{
    NNSiG2dTextDirection direction = {0, 0};
    switch (GlyphOrientation(font)) {
    case 0:
    case 7:
        direction.x = 1;
        break;
    case 2:
    case 1:
        direction.y = 1;
        break;
    case 4:
    case 3:
        direction.x = -1;
        break;
    case 6:
    case 5:
        direction.y = -1;
        break;
    }
    return direction;
}
static inline void DrawHintText(const NNSG2dTextCanvas *canvas, int x, int y, int color,
    const void *text, NNSG2dTagCallback callback, void *context)
{
    DrawNnsG2dText_02017ff0(canvas, x, y, color, text,
        callback, context, GetTextDirection(CanvasFont(canvas)));
}
void ItemScreen_DrawHintText_020c5944(ItemScreen *menu, const void *text)
{
    NNSG2dCharCanvas canvas;
    NNSG2dTextCanvas textCanvas;

    MIi_CpuCopyFast_01ff878c(menu->hintBackground, menu->hintTiles, sizeof(menu->hintTiles));
    G2D_InitializeLinearCanvas_02017a2c(&canvas, menu->hintTiles, 32, 2, NNS_G2D_CHARA_COLORMODE_256);
    InitTextCanvas(&textCanvas, &canvas, GetMenuFont10_020bc994(), 0, 1);
    if (text != NULL) {
        const int textHeight = MeasureCanvasTextHeight(&textCanvas, text);
        gItemScreenSharedState_020ca380.colors[0] = 0xf2;
        gItemScreenSharedState_020ca380.colors[1] = 0xfa;
        DrawHintText(&textCanvas, 3, 15 - textHeight, gItemScreenSharedState_020ca380.colors[0], text,
            SelectChooserValueByIndex_020c5930, gItemScreenSharedState_020ca380.colors);
    }
    DC_FlushRange_0200344c(menu->hintTiles, sizeof(menu->hintTiles));
    GX_LoadBG3Char_02007b70(menu->hintTiles, 0xc000, sizeof(menu->hintTiles));
    FillBackgroundTileRectangle_02017adc(G2_GetBG3ScrPtr_02006f80(), 32, 2, 0, 22, 32, 0x300, 0);
}