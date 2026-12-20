#include "nitro/types.h"
#include "nitro/fx_types.h"

struct WidgetPositionRecord;

void ClearWidgetRecordActiveBits(void *records, const struct WidgetPositionRecord *widget);

void SetWidgetRecordActiveBits(void *records, const struct WidgetPositionRecord *widget);

int GetWidgetAnimationFrame(void *records, const struct WidgetPositionRecord *widget);

void SetWidgetAnimationFrame_020b96a0(void *records, const struct WidgetPositionRecord *widget, int frame);

void SetWidgetRecordMode(void *records, const struct WidgetPositionRecord *widget, int mode);

typedef struct { u8 reserved[0x647c]; } PanelObjects;

typedef struct MsgContainerHeader MsgContainerHeader;

typedef struct { u8 primaryBits[0x67], secondaryBits[0x67]; } RecordFlagSets;

typedef struct {
    u8 reserved00[0x98];
    PanelObjects mainObjects;
    PanelObjects subObjects;
    u8 reservedC990[0x4c];
    RecordFlagSets flags;
    u8 reservedCAAA[0xcb50 - 0xcaaa];
    u8 *groupEntries[0x14];
    u8 reservedCBA0[0xcf68 - 0xcba0];
    s16 images[3];
    s16 slots[3];
    s16 group;
    u8 reservedCF76[2];
    s16 index;
    s16 groupWidth;
    s16 selection;
    s16 count;
} PanelState;

typedef struct { fx32 x, y; } SlotPosition;

extern PanelState *gOv014PanelGlobals_0206f9a0;
extern const u8 gPanelGroupCategories_0206f81c[][7];
extern const char sOv014_WxcWldLanguageBarP2_0206f960[];
extern const char sOv014_WxcWldLanguageBackP2_0206f974[];
extern void UnlinkActiveIndexedRecord_0204f0c0(PanelObjects *, int);
extern void ObjManager_FreeSlot_0204f014(PanelObjects *, int);
extern MsgContainerHeader *Msg_OpenContainerAndReadHeader_0202cc6c(const char *, u32, BOOL);
extern int PXI_Init_0204f00c(PanelObjects *, u32);
extern int PXI_Init_0204f0b4(PanelObjects *, int, int);
extern void Slot_SetMode2Bit_0204f480(PanelObjects *, int, int);
extern void SetIndexedRecordPriority_0204f178(PanelObjects *, int, int);
extern void IndexedRecord_SetPair_0204f13c(PanelObjects *, int, const SlotPosition *);
extern void ZeroHalfThenFree_0202cd78(void *);
extern void *FindWidgetById_020b90a4(PanelObjects *, int);
extern void SetEntrySlotsVisible_020b9580(PanelObjects *, void *, BOOL);
extern s32 GetMenuCategoryRecordFlagState_02069b8c(RecordFlagSets *, int, int, BOOL);
extern s32 SetRecordFlagFromTable_02069cd4(RecordFlagSets *, int, int, BOOL, BOOL);
extern int DispatchContextCommand_02066c78(u32, int, int, void *);
extern s32 GetCategoryFlagState_020699e8(RecordFlagSets *, int);

static inline u32 PackImageEntry(MsgContainerHeader *archive, int fileId)
{
    return (((u32)archive + 0x8000) & 0xfffffc) << 7 |
        0x80000000 | (fileId & 0x1ff);
}

void RefreshPanelCategorySlots_0206ec14(void)
{
    PanelObjects *objects = &gOv014PanelGlobals_0206f9a0->subObjects;
    SlotPosition position;
    int i;
    int index;
    int image;
    int slot;
    MsgContainerHeader *archive;
    u32 archiveKey;
    BOOL multipleEntries;
    int category;
    int entry;
    s32 flagState;
    void *widget;

    for (i = 0; i < 3; i++) {
        slot = gOv014PanelGlobals_0206f9a0->slots[i];
        image = gOv014PanelGlobals_0206f9a0->images[i];
        if (slot != 0 || image != 0) {
            UnlinkActiveIndexedRecord_0204f0c0(objects, slot);
            ObjManager_FreeSlot_0204f014(objects, image);
        }
    }
    archive = Msg_OpenContainerAndReadHeader_0202cc6c(sOv014_WxcWldLanguageBarP2_0206f960, 16, 0);
    index = gOv014PanelGlobals_0206f9a0->index;
    image = PXI_Init_0204f00c(objects, PackImageEntry(archive,
        gPanelGroupCategories_0206f81c[gOv014PanelGlobals_0206f9a0->group][index]));
    slot = PXI_Init_0204f0b4(objects, 0, image);
    Slot_SetMode2Bit_0204f480(objects, slot, 1);
    SetIndexedRecordPriority_0204f178(objects, slot, 200);
    position.x = 0x8000;
    position.y = 0x78000;
    IndexedRecord_SetPair_0204f13c(objects, slot, &position);
    gOv014PanelGlobals_0206f9a0->images[0] = image;
    gOv014PanelGlobals_0206f9a0->slots[0] = slot;
    ZeroHalfThenFree_0202cd78(archive);

    archive = Msg_OpenContainerAndReadHeader_0202cc6c(sOv014_WxcWldLanguageBackP2_0206f974, 16, 0);
    index--;
    if (index < 0) index = gOv014PanelGlobals_0206f9a0->groupWidth - 1;
    archiveKey = PackImageEntry(archive, 0);
    image = PXI_Init_0204f00c(objects, archiveKey |
        (gPanelGroupCategories_0206f81c[gOv014PanelGlobals_0206f9a0->group][index] & 0x1ff));
    slot = PXI_Init_0204f0b4(objects, 0, image);
    Slot_SetMode2Bit_0204f480(objects, slot, 1);
    SetIndexedRecordPriority_0204f178(objects, slot, 210);
    position.x = 0x16000;
    position.y = 0x7d000;
    IndexedRecord_SetPair_0204f13c(objects, slot, &position);
    gOv014PanelGlobals_0206f9a0->images[1] = image;
    gOv014PanelGlobals_0206f9a0->slots[1] = slot;

    index = gOv014PanelGlobals_0206f9a0->index + 1;
    if (index >= gOv014PanelGlobals_0206f9a0->groupWidth) index = 0;
    image = PXI_Init_0204f00c(objects, archiveKey |
        (gPanelGroupCategories_0206f81c[gOv014PanelGlobals_0206f9a0->group][index] & 0x1ff));
    slot = PXI_Init_0204f0b4(objects, 0, image);
    Slot_SetMode2Bit_0204f480(objects, slot, 1);
    SetIndexedRecordPriority_0204f178(objects, slot, 210);
    position.x = 0x4000;
    position.y = 0x95000;
    IndexedRecord_SetPair_0204f13c(objects, slot, &position);
    gOv014PanelGlobals_0206f9a0->images[2] = image;
    gOv014PanelGlobals_0206f9a0->slots[2] = slot;

    multipleEntries = gOv014PanelGlobals_0206f9a0->count >= 2;
    widget = FindWidgetById_020b90a4(objects, 3);
    SetEntrySlotsVisible_020b9580(objects, widget, multipleEntries);
    widget = FindWidgetById_020b90a4(objects, 4);
    SetEntrySlotsVisible_020b9580(objects, widget, multipleEntries);
    category = gPanelGroupCategories_0206f81c[gOv014PanelGlobals_0206f9a0->group][gOv014PanelGlobals_0206f9a0->index];
    entry = gOv014PanelGlobals_0206f9a0->groupEntries[category][gOv014PanelGlobals_0206f9a0->selection];
    flagState = GetMenuCategoryRecordFlagState_02069b8c(&gOv014PanelGlobals_0206f9a0->flags, category, entry, TRUE);
    widget = FindWidgetById_020b90a4(objects, 8);
    SetEntrySlotsVisible_020b9580(objects, widget, flagState != 0);
    if (flagState != 0) {
        SetRecordFlagFromTable_02069cd4(&gOv014PanelGlobals_0206f9a0->flags, category, entry, FALSE, TRUE);
        SetWidgetAnimationFrame_020b96a0(objects, (const struct WidgetPositionRecord *)(widget), (u16)(1));
        if (flagState > 0) DispatchContextCommand_02066c78(0x80000018, category, entry, 0);
    }
    flagState = GetCategoryFlagState_020699e8(&gOv014PanelGlobals_0206f9a0->flags, category);
    widget = FindWidgetById_020b90a4(objects, 7);
    SetEntrySlotsVisible_020b9580(objects, widget, flagState != 0);
    if (flagState != 0) SetWidgetAnimationFrame_020b96a0(objects, (const struct WidgetPositionRecord *)(widget), (u16)(flagState <= 0));
    ZeroHalfThenFree_0202cd78(archive);
}
