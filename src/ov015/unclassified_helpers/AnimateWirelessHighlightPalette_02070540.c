#include "nitro/types.h"
#include "ov027/WidgetPoint.h"

#pragma opt_propagation off

#pragma opt_common_subs off

typedef struct WidgetPositionRecord {
    unsigned char unknown00[0xc];
    int id;
    unsigned char unknown10[4];
    int recordIds[2];
    unsigned char unknown1c[0x18];
    WidgetPoint position;
    WidgetPoint offset;
} WidgetPositionRecord;

WidgetPoint *GetWidgetPosition(void *context, WidgetPositionRecord *widget);

void SetWidgetPosition(void *context, const WidgetPositionRecord *widget,
                       const WidgetPoint *input, int mode);

WidgetPoint *ResolveWidgetPositionComponents(void *context,
                                            WidgetPositionRecord *widget,
                                            WidgetPoint *out, int mode);

enum {
    RECORD_SELECTION_GROUP_COUNT = 22,
    RECORD_SELECTION_GROUP_CAPACITY = 16
};

typedef struct RecordSelectionView {
    WidgetPoint position;
    WidgetPoint offset;
    WidgetPoint scale;
    void *selection;
    s32 recordIds[RECORD_SELECTION_GROUP_COUNT];
    u8 objSlots[RECORD_SELECTION_GROUP_COUNT][RECORD_SELECTION_GROUP_CAPACITY];
    u8 recordSlots[RECORD_SELECTION_GROUP_COUNT][RECORD_SELECTION_GROUP_CAPACITY];
    u8 priorities[RECORD_SELECTION_GROUP_COUNT][RECORD_SELECTION_GROUP_CAPACITY];
    u8 counts[RECORD_SELECTION_GROUP_COUNT];
    u8 basePriority;
    struct {
        u8 mode : 2;
        u8 flag2 : 1;
        u8 visible : 1;
        u8 flag4 : 1;
        u8 flag5 : 1;
        u8 flag6 : 1;
        u8 flag7 : 1;
    } flags;
} RecordSelectionView;

typedef union WirelessPaletteColor {
    u16 value;
    struct {
        u16 red : 5;
        u16 green : 5;
        u16 blue : 5;
        u16 unused : 1;
    } rgb;
} WirelessPaletteColor;

typedef struct WirelessSelectionResource {
    u8 data[0x70];
} WirelessSelectionResource;

typedef RecordSelectionView WirelessSelectionView;

typedef struct WirelessMenuContext {
    u8 reserved00[2];
    s8 choiceType;
    s8 choiceIndex;
    u8 reserved04[0xbc - 4];
    u8 focusMode;
    u8 reservedbd[0xc2 - 0xbd];
    WirelessPaletteColor baseColor;
    WirelessPaletteColor highlightColor;
    u8 reservedc6[0x16];
    s32 phaseDegrees;
    u8 reservede0[2];
    struct {
        u8 increasing : 1;
        u8 enabled : 1;
        u8 subEngine : 1;
        u8 reserved : 5;
    } paletteFlags;
    u8 reservede3;
    u8 reservede4[0x69dc];
    u8 widgetManager[0x6444];
    u16 touchCursor;
    u8 reservedcf06[0x52];
    WirelessSelectionResource selections[3];
    WirelessSelectionView views[3];
    u8 reserveddeac[0x18];
} WirelessMenuContext;

void HandleWirelessPanelNavigation(WidgetPositionRecord *widget, u32 keys);

extern WirelessMenuContext *gWirelessMenuWork_0207e960;
extern void GXS_BeginLoadOBJExtPltt_02007f3c(void);
extern void GXS_EndLoadOBJExtPltt_02007fbc(void);
extern void GX_BeginLoadOBJExtPltt_02007d90(void);
extern void GX_EndLoadOBJExtPltt_02007e48(void);

void AnimateWirelessHighlightPalette_02070540(void)
{
    WirelessMenuContext *context;
    WirelessPaletteColor color, base;
    base = gWirelessMenuWork_0207e960->baseColor;
    color = gWirelessMenuWork_0207e960->highlightColor;
    u16 red = color.rgb.red;

    if (red == 0) {
        gWirelessMenuWork_0207e960->paletteFlags.increasing = 1;
    } else if (red == base.rgb.red) {
        gWirelessMenuWork_0207e960->paletteFlags.increasing = 0;
    }

    context = gWirelessMenuWork_0207e960;
    if (context->paletteFlags.increasing) {
        color.rgb.red = red + 1;
        color.rgb.blue = red;
        color.rgb.green = color.rgb.blue;
    } else {
        color.rgb.red = red + (u16)-1;
        color.rgb.blue = red;
        color.rgb.green = color.rgb.blue;
    }
    context->highlightColor = color;

    if (gWirelessMenuWork_0207e960->paletteFlags.subEngine) {
        GXS_BeginLoadOBJExtPltt_02007f3c();
        *(volatile u16 *)0x068a0002 = gWirelessMenuWork_0207e960->highlightColor.value;
        GXS_EndLoadOBJExtPltt_02007fbc();
    } else {
        GX_BeginLoadOBJExtPltt_02007d90();
        *(volatile u16 *)0x06890002 = gWirelessMenuWork_0207e960->highlightColor.value;
        GX_EndLoadOBJExtPltt_02007e48();
    }
}
