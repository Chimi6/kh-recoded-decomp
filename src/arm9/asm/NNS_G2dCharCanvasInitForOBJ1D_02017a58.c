#include "nitro/types.h"

typedef struct NNSG2dFont NNSG2dFont;

typedef struct NNSG2dGlyph NNSG2dGlyph;

typedef struct NNSG2dCharCanvas NNSG2dCharCanvas;

typedef void (*NNSiG2dDrawGlyphFunc)(const NNSG2dCharCanvas *canvas,
                                     const NNSG2dFont *font, int x, int y,
                                     int color, const NNSG2dGlyph *glyph);

typedef void (*NNSiG2dClearFunc)(const NNSG2dCharCanvas *canvas, int color);

typedef void (*NNSiG2dClearAreaFunc)(const NNSG2dCharCanvas *canvas, int color,
                                    int x, int y, int width, int height);

typedef struct NNSiG2dCharCanvasVTable {
    NNSiG2dDrawGlyphFunc pDrawGlyph;
    NNSiG2dClearFunc pClear;
    NNSiG2dClearAreaFunc pClearArea;
} NNSiG2dCharCanvasVTable;

typedef struct NNSiG2dObjectSize {
    u8 widthShift;
    u8 heightShift;
} NNSiG2dObjectSize;

struct NNSG2dCharCanvas {
    u8 *charBase;
    int areaWidth;
    int areaHeight;
    u8 dstBpp;
    u8 reserved[3];
    u32 param;
    const NNSiG2dCharCanvasVTable *vtable;
};

extern const NNSiG2dObjectSize sMaxObjectSizeTable_020530b4[4][4];

static inline int NNSi_G2dIntegerLog2(u32 value)
{
    int leadingZeros = (int)value;
#if defined(__MWERKS__)
    asm {
        clz leadingZeros, leadingZeros
    }
#else
    leadingZeros = value ? __builtin_clz(value) : 32;
#endif
    return 31 - leadingZeros;
}

typedef union NNSiG2dOBJ1DParam {
    u32 packed;
    struct {
        unsigned baseWidthShift : 8;
        unsigned baseHeightShift : 8;
    } fields;
} NNSiG2dOBJ1DParam;

extern const NNSiG2dCharCanvasVTable VTABLE_OBJ1D_020530a8;
extern void G2D_SetCanvasLayout_020178e8(NNSG2dCharCanvas *canvas, void *charBase,
                           int areaWidth, int areaHeight, int colorMode,
                           const NNSiG2dCharCanvasVTable *vtable, u32 param);

static inline const NNSiG2dObjectSize *GetMaxObjectSize(int width, int height)
{
    int logWidth = width >= 8 ? 3 : NNSi_G2dIntegerLog2((u32)width);
    int logHeight = height >= 8 ? 3 : NNSi_G2dIntegerLog2((u32)height);
    return &sMaxObjectSizeTable_020530b4[logHeight][logWidth];
}

void NNS_G2dCharCanvasInitForOBJ1D_02017a58(NNSG2dCharCanvas *canvas, void *charBase,
                                    int areaWidth, int areaHeight,
                                    int colorMode)
{
    NNSiG2dOBJ1DParam param;
    const NNSiG2dObjectSize *objectSize =
        GetMaxObjectSize(areaWidth, areaHeight);

    param.fields.baseWidthShift = objectSize->widthShift;
    param.fields.baseHeightShift = objectSize->heightShift;
    G2D_SetCanvasLayout_020178e8(canvas, charBase, areaWidth, areaHeight, colorMode,
                   &VTABLE_OBJ1D_020530a8, param.packed);
}
