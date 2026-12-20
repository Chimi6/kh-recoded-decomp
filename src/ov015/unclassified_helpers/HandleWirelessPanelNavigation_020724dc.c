#include "nitro/types.h"
#include "ov027/WidgetPoint.h"

typedef int fx32;

struct WidgetPositionRecord;

void ClearWidgetRecordActiveBits(void *records, const struct WidgetPositionRecord *widget);

void SetWidgetRecordActiveBits(void *records, const struct WidgetPositionRecord *widget);

int GetWidgetAnimationFrame(void *records, const struct WidgetPositionRecord *widget);

void SetWidgetAnimationFrame_020b96a0(void *records, const struct WidgetPositionRecord *widget, int frame);

void SetWidgetRecordMode(void *records, const struct WidgetPositionRecord *widget, int mode);

#pragma opt_propagation on

#pragma opt_common_subs on

typedef struct WidgetPositionRecord {
    unsigned char unknown00[0xc];
    int id;
    unsigned char unknown10[4];
    int recordIds[2];
    unsigned char unknown1c[0x18];
    WidgetPoint position;
    WidgetPoint offset;
} WidgetPositionRecord;

typedef enum WidgetPositionMode {
    WIDGET_POSITION_COMBINED_XY,
    WIDGET_POSITION_COMBINED_X,
    WIDGET_POSITION_COMBINED_Y,
    WIDGET_POSITION_OFFSET_XY,
    WIDGET_POSITION_OFFSET_X,

    WIDGET_POSITION_OFFSET_Y
} WidgetPositionMode;

WidgetPoint *GetWidgetPosition(void *context, WidgetPositionRecord *widget);

void SetWidgetPosition_020b91c8(void *context, const WidgetPositionRecord *widget,
                       const WidgetPoint *input, int mode);

WidgetPoint *ResolveWidgetPositionComponents_020b9360(void *context,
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

void BuildSelectionViewRecords(void *manager, RecordSelectionView *view);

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

void HandleWirelessPanelNavigation_020724dc(WidgetPositionRecord *widget, u32 keys);

extern const u32 gWirelessRandomChoiceLimits_0207a19c[11];
extern WirelessMenuContext *gWirelessMenuWork_0207e960;
extern int DispatchContextCommand_02066c78(int query, int a, int b, int c);
extern void DrawPanelInfoText_0206eba4(void);
extern BOOL PlaySoundEffect_0204d924(int group, int sound);
extern void *FindWidgetById_020b90a4(void *manager, int id);

void HandleWirelessPanelNavigation_020724dc(WidgetPositionRecord *widget, u32 keys)
{
    WidgetPoint position;
    s8 selectedType;
    WirelessMenuContext *volatile *contextSlot;
    u8 previousFocus;
    int delta;
    delta = 0;
    previousFocus = gWirelessMenuWork_0207e960->focusMode;
    ResolveWidgetPositionComponents_020b9360(gWirelessMenuWork_0207e960->widgetManager,
                                   widget, &position, WIDGET_POSITION_COMBINED_XY);
    switch (widget->id) {
    case 4: {
        WirelessMenuContext *context;
        int choiceIndex;
        if (keys & 0x40)
            delta--;
        if (keys & 0x80)
            delta++;
        gWirelessMenuWork_0207e960->choiceIndex += (s8)delta;
        context = gWirelessMenuWork_0207e960;
        choiceIndex = context->choiceIndex;
        if (choiceIndex >=
            (s32)gWirelessRandomChoiceLimits_0207a19c[DispatchContextCommand_02066c78(6, 0, 0, 0)]) {
            context->choiceIndex = 0;
        } else if (choiceIndex < 0) {
            gWirelessMenuWork_0207e960->choiceIndex =
                gWirelessRandomChoiceLimits_0207a19c[DispatchContextCommand_02066c78(6, 0, 0, 0)] - 1;
        }
        contextSlot = (WirelessMenuContext *volatile *)&gWirelessMenuWork_0207e960;
        if (delta != 0) {
            DrawPanelInfoText_0206eba4();
            PlaySoundEffect_0204d924(2, 1);
        }
        {

            fx32 y;
            fx32 x;
            x = *(volatile fx32 *)&position.x;
            y = position.y;
            x -= 0x34000;
            y -= 0x19000;
            *(volatile fx32 *)&position.x = x;
            *(volatile fx32 *)&position.y = y;
        }
        (*contextSlot)->focusMode = 2;
        break;
    }
    case 9:
        gWirelessMenuWork_0207e960->focusMode = 1;
        position.x -= 0x2c000;
        break;
    case 10:
        if (keys & 0x40)
            delta--;
        if (keys & 0x80)
            delta++;
        gWirelessMenuWork_0207e960->choiceType += (s8)delta;
        selectedType = gWirelessMenuWork_0207e960->choiceType;
        if (gWirelessMenuWork_0207e960->choiceType >= 6)
            gWirelessMenuWork_0207e960->choiceType = 0;
        else if (selectedType < 0)
            gWirelessMenuWork_0207e960->choiceType = 5;
        if (delta != 0) {
            WirelessMenuContext *context = gWirelessMenuWork_0207e960;
            void *manager = context->widgetManager;
            void *choiceWidget = FindWidgetById_020b90a4(manager, 10);
            SetWidgetAnimationFrame_020b96a0(manager, (const struct WidgetPositionRecord *)(choiceWidget), context->choiceType);
            PlaySoundEffect_0204d924(2, 1);
        }
        gWirelessMenuWork_0207e960->focusMode = 0;
        position.x -= 0x19000;
        break;
    }
    {
        void *cursor = FindWidgetById_020b90a4(gWirelessMenuWork_0207e960->widgetManager, 11);
        SetWidgetPosition_020b91c8(gWirelessMenuWork_0207e960->widgetManager,
                           cursor, &position, 0);
    }
    if (previousFocus != gWirelessMenuWork_0207e960->focusMode)
        PlaySoundEffect_0204d924(2, 0);
}
