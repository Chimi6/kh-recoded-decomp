#include "nitro/types.h"

typedef struct NNSG2dCharCanvas {
    u8 *charBase;
    int areaWidth;
    int areaHeight;
    u8 dstBpp;
    u8 reserved[3];
    u32 param;
    const void *vtable;
} NNSG2dCharCanvas;

typedef struct TextSurface {
    struct TextSurface *prev;
    struct TextSurface *next;
    u32 reserved08;
    NNSG2dCharCanvas canvas;
    void *chars;
} TextSurface;

typedef struct TextSurfaceList {
    TextSurface *head;
    TextSurface *tail;
    u16 count;
    u16 linkOffset;
} TextSurfaceList;

typedef struct TextLayer {
    u32 reserved00;
    TextSurfaceList surfaces;
    NNSG2dCharCanvas *canvas;
    u8 reserved14[0xc];
    TextSurface *selected;
    u32 reserved24;
    u32 charBytes;
    u16 reserved2c;
    u16 areaWidth;
    u16 areaHeight;
    u8 charSize;
    u8 flags;
} TextLayer;

extern void *NNSi_FndAllocFromDefaultHeapEx_0202a19c(u32 size, int alignment);
extern void *NNSi_FndAllocFromDefaultHeap_0202a178(u32 size);
extern void MI_CpuFill8_01ff8830(void *dest, u32 value, u32 size);
extern void MIi_CpuClearFast_01ff8740(u32 value, void *dest, u32 size);
extern void NNS_G2dCharCanvasInitForOBJ1D_02017a58(NNSG2dCharCanvas *canvas, void *chars, int width, int height, int bpp);
extern void G2D_InitializeLinearCanvas_02017a2c(NNSG2dCharCanvas *canvas, void *chars, int width, int height, int bpp);
extern void AppendIntrusiveListObject_020128d0(TextSurfaceList *list, TextSurface *surface);
extern void SelectListNodeOrFirst_020019b8(TextLayer *layer, TextSurface *surface);

TextSurface *CreateTextSurface_02001914(TextLayer *layer, BOOL select, BOOL fromEnd)
{
    TextSurface *surface;
    void *chars;
    if (fromEnd) {
        surface = NNSi_FndAllocFromDefaultHeapEx_0202a19c(sizeof(TextSurface), -4);
        MI_CpuFill8_01ff8830(surface, (u8)0, sizeof(TextSurface));
        chars = NNSi_FndAllocFromDefaultHeapEx_0202a19c(layer->charBytes, -4);
        surface->chars = chars;
        MIi_CpuClearFast_01ff8740(0, chars, layer->charBytes);
    } else {
        surface = NNSi_FndAllocFromDefaultHeap_0202a178(sizeof(TextSurface));
        MI_CpuFill8_01ff8830(surface, (u8)0, sizeof(TextSurface));
        chars = NNSi_FndAllocFromDefaultHeapEx_0202a19c(layer->charBytes, 4);
        surface->chars = chars;
        MIi_CpuClearFast_01ff8740(0, chars, layer->charBytes);
    }
    if (layer->flags & 0x80) {
        NNS_G2dCharCanvasInitForOBJ1D_02017a58(&surface->canvas, surface->chars, layer->areaWidth, layer->areaHeight, 4);
    } else {
        G2D_InitializeLinearCanvas_02017a2c(&surface->canvas, surface->chars, layer->areaWidth, layer->areaHeight, layer->charSize == 32 ? 4 : 8);
    }
    AppendIntrusiveListObject_020128d0(&layer->surfaces, surface);
    if (select) {
        SelectListNodeOrFirst_020019b8(layer, surface);
    }
    return surface;
}
