#include "nitro/types.h"
#include "ov027/WidgetPoint.h"
#include "nitro/fx.h"

#pragma opt_propagation off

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

void SetWidgetPosition_020b91c8(void *context, const WidgetPositionRecord *widget,
                       const WidgetPoint *input, int mode);

WidgetPoint *ResolveWidgetPositionComponents_020b9360(void *context,
                                            WidgetPositionRecord *widget,
                                            WidgetPoint *out, int mode);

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

void ScrollPanelSlotWidgets_020704a0(void);

extern Ov013PanelState *gOv013PanelGlobals_02074ce0;
extern void SetScrollListPixels_020631e0(PanelScrollList *list, int pixels, BOOL keepCursor);
extern void PositionOv013CursorWidget_0206fbbc(void);
extern void SetEntrySlotsVisible_020b9580(int root, int *widget, int visible);
extern WidgetPositionRecord *FindWidgetById_020b90a4(void *root, int id);
extern void RefreshPanelSlotDigits_0206fe50(void);
extern void RefreshProgressCaption_0206f06c(void);

void ScrollPanelSlotWidgets_020704a0(void)
{
    int slot;
    int span;
    int offset;
    int remainder;
    int digitBase;
    BOOL keepCursor;
    WidgetPoint position;
    Ov013PanelState *state;
    void *widgets;
    WidgetPositionRecord *widget;

    keepCursor = TRUE;
    state = gOv013PanelGlobals_02074ce0;
    offset = state->scrollOffset + state->animationOffset;
    remainder = offset % state->rowHeight;
    if (state->moveCursorWithScroll) {
        keepCursor = FALSE;
    }
    SetScrollListPixels_020631e0(&state->list, -offset, keepCursor);
    PositionOv013CursorWidget_0206fbbc();

    slot = 0;
    span = gOv013PanelGlobals_02074ce0->list.itemCount - gOv013PanelGlobals_02074ce0->list.scrollOffset;
    if (gOv013PanelGlobals_02074ce0->list.scrollOffset == 0) {
        slot = 1;
        SetEntrySlotsVisible_020b9580((int)gOv013PanelGlobals_02074ce0->widgets, (int *)gOv013PanelGlobals_02074ce0->frames[0], 0);
        SetEntrySlotsVisible_020b9580((int)gOv013PanelGlobals_02074ce0->widgets, (int *)gOv013PanelGlobals_02074ce0->icons[0], 0);
        SetEntrySlotsVisible_020b9580((int)gOv013PanelGlobals_02074ce0->widgets, (int *)gOv013PanelGlobals_02074ce0->digits[0], 0);
        SetEntrySlotsVisible_020b9580((int)gOv013PanelGlobals_02074ce0->widgets, (int *)gOv013PanelGlobals_02074ce0->digits[1], 0);
        SetEntrySlotsVisible_020b9580((int)gOv013PanelGlobals_02074ce0->widgets, (int *)gOv013PanelGlobals_02074ce0->digits[2], 0);
        widgets = gOv013PanelGlobals_02074ce0->widgets;
        widget = FindWidgetById_020b90a4(widgets, 200);
        SetEntrySlotsVisible_020b9580((int)widgets, (int *)widget, 0);
        widgets = gOv013PanelGlobals_02074ce0->widgets;
        widget = FindWidgetById_020b90a4(widgets, 100);
        SetEntrySlotsVisible_020b9580((int)widgets, (int *)widget, 0);
    }
    for (; slot < 9; slot++) {
        if (slot < span + 1) {
            SetEntrySlotsVisible_020b9580((int)gOv013PanelGlobals_02074ce0->widgets, (int *)gOv013PanelGlobals_02074ce0->frames[slot], 1);
            position = gOv013PanelGlobals_02074ce0->framePositions[slot];
            position.y += remainder * FX32_ONE;
            SetWidgetPosition_020b91c8(gOv013PanelGlobals_02074ce0->widgets, gOv013PanelGlobals_02074ce0->frames[slot], &position, 0);
            SetEntrySlotsVisible_020b9580((int)gOv013PanelGlobals_02074ce0->widgets, (int *)gOv013PanelGlobals_02074ce0->icons[slot], 1);
            position = gOv013PanelGlobals_02074ce0->iconPositions[slot];
            position.y += remainder * FX32_ONE;
            SetWidgetPosition_020b91c8(gOv013PanelGlobals_02074ce0->widgets, gOv013PanelGlobals_02074ce0->icons[slot], &position, 0);
            digitBase = slot * 3;
            SetEntrySlotsVisible_020b9580((int)gOv013PanelGlobals_02074ce0->widgets, (int *)gOv013PanelGlobals_02074ce0->digits[digitBase], 1);
            ResolveWidgetPositionComponents_020b9360(gOv013PanelGlobals_02074ce0->widgets, gOv013PanelGlobals_02074ce0->digits[digitBase], &position, 0);
            position.y = gOv013PanelGlobals_02074ce0->digitPositions[slot].y + (remainder * FX32_ONE);
            SetWidgetPosition_020b91c8(gOv013PanelGlobals_02074ce0->widgets, gOv013PanelGlobals_02074ce0->digits[digitBase], &position, 0);
            SetEntrySlotsVisible_020b9580((int)gOv013PanelGlobals_02074ce0->widgets, (int *)gOv013PanelGlobals_02074ce0->digits[digitBase + 1], 1);
            ResolveWidgetPositionComponents_020b9360(gOv013PanelGlobals_02074ce0->widgets, gOv013PanelGlobals_02074ce0->digits[digitBase + 1], &position, 0);
            position.y = gOv013PanelGlobals_02074ce0->digitPositions[slot].y + (remainder * FX32_ONE);
            SetWidgetPosition_020b91c8(gOv013PanelGlobals_02074ce0->widgets, gOv013PanelGlobals_02074ce0->digits[digitBase + 1], &position, 0);
            SetEntrySlotsVisible_020b9580((int)gOv013PanelGlobals_02074ce0->widgets, (int *)gOv013PanelGlobals_02074ce0->digits[digitBase + 2], 1);
            ResolveWidgetPositionComponents_020b9360(gOv013PanelGlobals_02074ce0->widgets, gOv013PanelGlobals_02074ce0->digits[digitBase + 2], &position, 0);
            position.y = gOv013PanelGlobals_02074ce0->digitPositions[slot].y + (remainder * FX32_ONE);
            SetWidgetPosition_020b91c8(gOv013PanelGlobals_02074ce0->widgets, gOv013PanelGlobals_02074ce0->digits[digitBase + 2], &position, 0);
            widgets = gOv013PanelGlobals_02074ce0->widgets;
            widget = FindWidgetById_020b90a4(widgets, slot + 200);
            SetEntrySlotsVisible_020b9580((int)widgets, (int *)widget, 1);
            state = gOv013PanelGlobals_02074ce0;
            position = state->labelPositions[slot];
            position.y += remainder * FX32_ONE;
            widgets = state->widgets;
            widget = FindWidgetById_020b90a4(widgets, slot + 200);
            SetWidgetPosition_020b91c8(widgets, widget, &position, 0);
            widgets = gOv013PanelGlobals_02074ce0->widgets;
            widget = FindWidgetById_020b90a4(widgets, slot + 100);
            SetEntrySlotsVisible_020b9580((int)widgets, (int *)widget, 1);
            state = gOv013PanelGlobals_02074ce0;
            position = state->valuePositions[slot];
            position.y += remainder * FX32_ONE;
            widgets = state->widgets;
            widget = FindWidgetById_020b90a4(widgets, slot + 100);
            SetWidgetPosition_020b91c8(widgets, widget, &position, 0);
        } else {
            SetEntrySlotsVisible_020b9580((int)gOv013PanelGlobals_02074ce0->widgets, (int *)gOv013PanelGlobals_02074ce0->frames[slot], 0);
            SetEntrySlotsVisible_020b9580((int)gOv013PanelGlobals_02074ce0->widgets, (int *)gOv013PanelGlobals_02074ce0->icons[slot], 0);
            digitBase = slot * 3;
            SetEntrySlotsVisible_020b9580((int)gOv013PanelGlobals_02074ce0->widgets, (int *)gOv013PanelGlobals_02074ce0->digits[digitBase], 0);
            SetEntrySlotsVisible_020b9580((int)gOv013PanelGlobals_02074ce0->widgets, (int *)gOv013PanelGlobals_02074ce0->digits[digitBase + 1], 0);
            SetEntrySlotsVisible_020b9580((int)gOv013PanelGlobals_02074ce0->widgets, (int *)gOv013PanelGlobals_02074ce0->digits[digitBase + 2], 0);
            widgets = gOv013PanelGlobals_02074ce0->widgets;
            widget = FindWidgetById_020b90a4(widgets, slot + 200);
            SetEntrySlotsVisible_020b9580((int)widgets, (int *)widget, 0);
            widgets = gOv013PanelGlobals_02074ce0->widgets;
            widget = FindWidgetById_020b90a4(widgets, slot + 100);
            SetEntrySlotsVisible_020b9580((int)widgets, (int *)widget, 0);
        }
    }
    RefreshPanelSlotDigits_0206fe50();
    RefreshProgressCaption_0206f06c();
}
