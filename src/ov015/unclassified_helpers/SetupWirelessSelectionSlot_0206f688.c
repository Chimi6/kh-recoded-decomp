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
    int recordIds[RECORD_SELECTION_GROUP_COUNT];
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

void BuildSelectionViewRecords_02067c10(void *manager, RecordSelectionView *view);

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
    int phaseDegrees;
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

void SetupWirelessSelectionSlot_0206f688(int slot, WidgetPoint *position);

void HandleWirelessPanelNavigation(WidgetPositionRecord *widget, unsigned int keys);

typedef struct PanelWidgetIds {
    int ids[3];
} PanelWidgetIds;

typedef struct SelectionWidget {
    u8 reserved00[0xc];
    int id;
    unsigned int reserved10;
    int recordIndex;
} SelectionWidget;

extern WirelessMenuContext *gWirelessMenuWork_0207e960;
extern const PanelWidgetIds gWirelessSelectionPriorityWidgetIds_02079f64;
extern void ResetSelectionView_02067a84(WirelessSelectionView *view);
extern void SetGroupSlotsVisible_02068248(void *manager, WirelessSelectionView *view, BOOL visible);
extern SelectionWidget *FindWidgetById_020b90a4(void *manager, int id);
extern void SetIndexedRecordPriority_0204f178(void *manager, int index, int priority);

static inline WirelessSelectionView *GetSelectionView(WirelessMenuContext *context,
                                                      int slot)
{
    return &context->views[slot];
}

void SetupWirelessSelectionSlot_0206f688(int slot, WidgetPoint *position)
{
    PanelWidgetIds widgetIds = gWirelessSelectionPriorityWidgetIds_02079f64;
    void *manager;
    SelectionWidget *widget;

    gWirelessMenuWork_0207e960->views[slot].selection =
        &gWirelessMenuWork_0207e960->selections[slot];
    ResetSelectionView_02067a84(&gWirelessMenuWork_0207e960->views[slot]);
    gWirelessMenuWork_0207e960->views[slot].basePriority = 200;
    gWirelessMenuWork_0207e960->views[slot].flags.mode = 1;
    gWirelessMenuWork_0207e960->views[slot].flags.flag2 = 1;
    if (position != NULL) {
        GetSelectionView(gWirelessMenuWork_0207e960, slot)->position = *position;
    }
    BuildSelectionViewRecords_02067c10(gWirelessMenuWork_0207e960->widgetManager,
                       &gWirelessMenuWork_0207e960->views[slot]);
    SetGroupSlotsVisible_02068248(gWirelessMenuWork_0207e960->widgetManager,
                         &gWirelessMenuWork_0207e960->views[slot], TRUE);
    manager = gWirelessMenuWork_0207e960->widgetManager;
    widget = FindWidgetById_020b90a4(manager, widgetIds.ids[slot]);
    SetIndexedRecordPriority_0204f178(manager, widget->recordIndex, 252);
}
