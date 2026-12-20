#include "nitro/types.h"

#pragma opt_dead_assignments off

typedef struct ItemDefinition ItemDefinition;

typedef struct ItemListPanel ItemListPanel;

typedef struct WidgetManager WidgetManager;

typedef struct Widget Widget;

typedef struct ItemStock {
    u16 total;
    u16 used;
    s16 recordIndex;
    u16 unknown06;
    ItemDefinition *definition;
} ItemStock;

typedef struct ScreenSprite {
    s32 x;
    s32 y;
    s32 unknown08;
    s32 animation;
    s32 unknown10;
    s32 spriteIndex;
} ScreenSprite;

typedef struct ItemScreen {
    s32 panelFileId;
    s32 frameFileId;
    u8 unknown00008[0x14 - 8];

    u8 panelHeader[0x80c - 0x14];
    ItemStock stocks[512 + 600];
    u8 unknown03c2c[0x11c28 - 0x3c2c];
    u16 panelValue11c28;
    u16 panelValue11c2a;
    u8 unknown11c2c[0x11ed0 - 0x11c2c];
    s32 mode;
    ScreenSprite sprites[12];
    s32 state;
    s32 slot;
    u8 unknown11ffc[0x14d04 - 0x11ffc];
    ItemStock *lastStock;
    ItemStock *equipped;
    u8 unknown14d0c[0x14d2c - 0x14d0c];
} ItemScreen;

typedef struct ItemScreenGlobals {
    ItemScreen *screen;
    u32 hintColors[2];
} ItemScreenGlobals;

typedef struct SaveState {
    u8 unknown0000[0x2db4];
    u16 partySlots[8];
} SaveState;

extern ItemScreenGlobals gItemScreenSharedState_020ca380;
extern SaveState *gSaveIoStateDataTail_0205fe0c;
extern const char sOv077_UiMenuEqumtxP2_020ca2d0[];
extern const char sOv077_UiMenuLanguageEqumtxP2_020ca2e4[];
extern void MI_CpuFill8_01ff8830(void *destination, int value, u32 size);
extern void ItemListPanel_Create_020c8d00(ItemListPanel *panel, int recordIndex, void (*callback)(void));
extern void PXI_Init_020c5f5c(void);
extern WidgetManager *GetMenuWork_020bc1bc(void);
extern Widget *FindWidgetById_020b90a4(WidgetManager *manager, int id);
extern void SetEntrySlotsVisible_020b9580(WidgetManager *manager, Widget *widget, BOOL visible);
extern s32 Msg_OpenContainerAndReadHeader_0202cc6c(const char *path, int heap, int mode);
extern void SetupItemScreenBackgrounds_020c4dd4(ItemScreen *screen);
extern void InitScreenSpriteSlots_020c5094(ItemScreen *screen);
extern void UpdateItemCountDigits_020c52a0(ItemScreen *screen);
extern void DrawPartySlotLabel_020c5a4c(ItemScreen *screen, int slot);

BOOL InitItemScreen_020c4284(ItemScreen *screen)
{
    WidgetManager *manager;
    int slot;
    u16 equippedItem;

    MI_CpuFill8_01ff8830(screen, 0, sizeof(*screen));
    gItemScreenSharedState_020ca380.screen = screen;
    *(vu16 *)0x04000304 &= ~0x8000;
    ItemListPanel_Create_020c8d00((ItemListPanel *)screen->panelHeader, 2, PXI_Init_020c5f5c);
    screen->mode = 0;
    screen->panelValue11c28 = 2;
    screen->panelValue11c2a = 2;

    manager = GetMenuWork_020bc1bc();
    SetEntrySlotsVisible_020b9580(manager, FindWidgetById_020b90a4(manager, 6), FALSE);
    SetEntrySlotsVisible_020b9580(manager, FindWidgetById_020b90a4(manager, 0), FALSE);
    screen->slot = 0;
    screen->panelFileId = Msg_OpenContainerAndReadHeader_0202cc6c(sOv077_UiMenuEqumtxP2_020ca2d0, 14, 0);
    screen->frameFileId = Msg_OpenContainerAndReadHeader_0202cc6c(sOv077_UiMenuLanguageEqumtxP2_020ca2e4, 14, 0);
    SetupItemScreenBackgrounds_020c4dd4(screen);
    InitScreenSpriteSlots_020c5094(screen);
    UpdateItemCountDigits_020c52a0(screen);
    for (slot = 0; slot < 6; ++slot) {
        DrawPartySlotLabel_020c5a4c(screen, slot);
    }

    screen->state = 0;
    equippedItem = gSaveIoStateDataTail_0205fe0c->partySlots[0];
    screen->equipped = &screen->stocks[equippedItem];
    return TRUE;
}
