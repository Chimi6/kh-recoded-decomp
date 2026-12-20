#include "nitro/types.h"
#include "ov027/WidgetPoint.h"

typedef struct WidgetPositionRecord {
    unsigned char unknown00[0xc];
    int id;
    unsigned char unknown10[4];
    int recordIds[2];
    unsigned char unknown1c[0x18];
    WidgetPoint position;
    WidgetPoint offset;
} WidgetPositionRecord;

typedef struct PanelScrollList {
    s8 itemCount;
    s8 visibleCount;
    s8 rowInView;
    s8 scrollOffset;
    s8 cursor;
    u8 flags;
    u8 reserved06[2];
    s32 scrollPixels;
    s32 maxScrollPixels;
    s32 rowPixels;
    s32 rowHeight;
} PanelScrollList;

typedef union PanelColor {
    u16 raw;
    struct {
        u16 red : 5;
        u16 green : 5;
        u16 blue : 5;
        u16 reserved : 1;
    };
} PanelColor;

typedef struct Ov013PanelState {
    s8 mode;
    u8 reserved01[2];
    u8 resultMode;
    s8 rowHeight;
    u8 reserved05[5];
    PanelColor baseColor;
    PanelColor pulseColor;
    u8 reserved0e[2];
    s32 selectedWidget;
    u8 reserved14[0x98 - 0x14];
    u8 moveCursorWithScroll : 1;
    u8 paletteAndScrollFlags : 6;
    u8 pulseIncreasing : 1;
    u8 reserved99;
    u8 flags;
    u8 reserved9b;
    WidgetPoint framePositions[9];
    WidgetPoint iconPositions[9];
    WidgetPoint digitPositions[9];
    WidgetPoint labelPositions[9];
    WidgetPoint valuePositions[9];
    u8 reserved204[0x2bc - 0x204];
    s32 step;
    u8 reserved2c0[0xc];
    s32 scrollOffset;
    u8 reserved2d0[4];
    s32 animationOffset;
    u8 reserved2d8[0x2ec - 0x2d8];
    PanelScrollList list;
    u8 reserved304[0x6818 - 0x304];
    u8 widgets[0x6470];
    u8 reservedcc88[0xd150 - 0xcc88];
    WidgetPositionRecord *frames[9];
    WidgetPositionRecord *icons[9];
    WidgetPositionRecord *digits[27];
    u8 reservedd204[0xd259 - 0xd204];
    u8 scrollStopped : 1;
    u8 scrollDown : 1;
    u8 scrollFlags : 6;
} Ov013PanelState;

void PulsePanelPaletteColor_020711f8(void);

extern Ov013PanelState *gOv013PanelGlobals_02074ce0;
extern void GX_BeginLoadOBJExtPltt_02007d90(void);
extern void GX_EndLoadOBJExtPltt_02007e48(void);

void PulsePanelPaletteColor_020711f8(void)
{
    PanelColor color;
    PanelColor limit;
    u16 red;

    limit = gOv013PanelGlobals_02074ce0->baseColor;
    color = gOv013PanelGlobals_02074ce0->pulseColor;
    red = color.red;
    if (red == 0) {
        gOv013PanelGlobals_02074ce0->pulseIncreasing = 1;
    } else if (red == limit.red) {
        gOv013PanelGlobals_02074ce0->pulseIncreasing = 0;
    }
    if (gOv013PanelGlobals_02074ce0->pulseIncreasing) {
        red = color.red++;
    } else {
        red = color.red--;
    }
    color.blue = red;
    color.green = color.blue;
    gOv013PanelGlobals_02074ce0->pulseColor = color;

    GX_BeginLoadOBJExtPltt_02007d90();
    *(vu16 *)0x06890002 = gOv013PanelGlobals_02074ce0->pulseColor.raw;
    GX_EndLoadOBJExtPltt_02007e48();
}
