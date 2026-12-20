#include "nitro/types.h"
#include "ov027/WidgetPoint.h"

struct WidgetPositionRecord;

void ClearWidgetRecordActiveBits_020b95e4(void *records, const struct WidgetPositionRecord *widget);

void SetWidgetRecordActiveBits(void *records, const struct WidgetPositionRecord *widget);

int GetWidgetAnimationFrame(void *records, const struct WidgetPositionRecord *widget);

void SetWidgetAnimationFrame_020b96a0(void *records, const struct WidgetPositionRecord *widget, int frame);

void SetWidgetRecordMode(void *records, const struct WidgetPositionRecord *widget, int mode);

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

typedef struct PanelWidget {
    u8 reserved00[0xc];
    s32 id;
} PanelWidget;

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

void ChangePanelMenuState_020716e4(char nextState);

extern Ov013PanelState *gOv013PanelGlobals_02074ce0;

#define gOv013PanelState gOv013PanelGlobals_02074ce0

extern void RefreshProgressCaption_0206f06c(void);
extern void DrawPanelResultCaption_0206f3d8(int mode);
extern PanelWidget *FindWidgetById_020b90a4(void *root, int id);
extern void SetFocusedWidget_020b96e4(void *root, PanelWidget *widget);
extern int DispatchContextCommand_02066c78(int command, int arg1, int arg2, int arg3);
extern void PlaySoundEffect_0204d924(int id, int flag);
extern void ApplyOv013SubitemValuesToWidgets_02070e40(s32 useAlt);
extern void UploadOv013SubBg0ScreenEntry1_02070a50(void);
extern void SetEntrySlotsVisible_020b9580(int root, int *widget, int visible);

struct Ov008SubitemBlock;

extern void ApplySelectedSubitemValues_020b94fc(int root, struct Ov008SubitemBlock *widget, int useAlt);
extern void SetWidgetRootInputCallback_020b9098(void *root, u32 callback);
extern void SetOv013WidgetSelectionAWithSound_02074420(int context);

void OpenPanelSelectionMenu_0207225c(void)
{
    Ov013PanelState *state;
    u8 *root;

    gOv013PanelState->flags |= 8;
    RefreshProgressCaption_0206f06c();
    DrawPanelResultCaption_0206f3d8(2);
    SetFocusedWidget_020b96e4(gOv013PanelState->widgets,
                     FindWidgetById_020b90a4(gOv013PanelState->widgets, 10));
    gOv013PanelState->selectedWidget = FindWidgetById_020b90a4(gOv013PanelState->widgets, 10)->id;

    state = gOv013PanelState;
    if (DispatchContextCommand_02066c78(7, 0, 0, 0) < state->list.cursor) {
        PlaySoundEffect_0204d924(2, 5);
        ChangePanelMenuState_020716e4(1);
        return;
    }
    state->resultMode = 0;
    ApplyOv013SubitemValuesToWidgets_02070e40(0);
    UploadOv013SubBg0ScreenEntry1_02070a50();

    SetEntrySlotsVisible_020b9580((int)gOv013PanelState->widgets,
                        (int *)FindWidgetById_020b90a4(gOv013PanelState->widgets, 9), 1);
    SetEntrySlotsVisible_020b9580((int)gOv013PanelState->widgets,
                        (int *)FindWidgetById_020b90a4(gOv013PanelState->widgets, 10), 1);
    ClearWidgetRecordActiveBits_020b95e4(gOv013PanelState->widgets,
                      (const struct WidgetPositionRecord *)(FindWidgetById_020b90a4(gOv013PanelState->widgets, 0)));
    ClearWidgetRecordActiveBits_020b95e4(gOv013PanelState->widgets,
                      (const struct WidgetPositionRecord *)(FindWidgetById_020b90a4(gOv013PanelState->widgets, 2)));
    ClearWidgetRecordActiveBits_020b95e4(gOv013PanelState->widgets,
                      (const struct WidgetPositionRecord *)(FindWidgetById_020b90a4(gOv013PanelState->widgets, 3)));
    root = gOv013PanelState->widgets;
    ApplySelectedSubitemValues_020b94fc((int)root, (struct Ov008SubitemBlock *)FindWidgetById_020b90a4(root, 2), 0);
    root = gOv013PanelState->widgets;
    ApplySelectedSubitemValues_020b94fc((int)root, (struct Ov008SubitemBlock *)FindWidgetById_020b90a4(root, 3), 0);
    SetWidgetRootInputCallback_020b9098(gOv013PanelState->widgets, (u32)SetOv013WidgetSelectionAWithSound_02074420);
    PlaySoundEffect_0204d924(2, 1);
    root = gOv013PanelState->widgets;
    ClearWidgetRecordActiveBits_020b95e4(root, (const struct WidgetPositionRecord *)(FindWidgetById_020b90a4(root, 5)));
    root = gOv013PanelState->widgets;
    SetWidgetAnimationFrame_020b96a0(root, (const struct WidgetPositionRecord *)(FindWidgetById_020b90a4(root, 5)), 0);
    gOv013PanelState->step = 0;
}
