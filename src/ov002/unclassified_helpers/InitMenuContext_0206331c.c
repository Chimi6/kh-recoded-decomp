#include "nitro/types.h"
#include "nitro/fx_types.h"
#include "ov027/WidgetPoint.h"

struct WidgetPositionRecord;

void ClearWidgetRecordActiveBits_020b95e4(void *records, const struct WidgetPositionRecord *widget);

void SetWidgetRecordActiveBits(void *records, const struct WidgetPositionRecord *widget);

int GetWidgetAnimationFrame(void *records, const struct WidgetPositionRecord *widget);

void SetWidgetAnimationFrame_020b96a0(void *records, const struct WidgetPositionRecord *widget, int frame);

void SetWidgetRecordMode_020b97b8(void *records, const struct WidgetPositionRecord *widget, int mode);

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

void BuildSelectionViewRecords_02067c10(void *manager, RecordSelectionView *view);

typedef struct BgContainerConfig {
    u32 values[5];
} BgContainerConfig;

typedef struct ObjManagerConfig {
    u32 cellResourceId;
    u32 pad_04[4];
    u32 animResourceId;
} ObjManagerConfig;

typedef struct PaletteData {
    u32 format;
    BOOL isExtended;
    u32 size;
    void *data;
} PaletteData;

typedef struct CharacterData {
    u8 pad_00[0x10];
    u32 size;
    void *data;
} CharacterData;

typedef struct BgGraphicsData {
    void *screen;
    CharacterData *character;
    PaletteData *palette;
} BgGraphicsData;

typedef struct ScreenData {
    u8 pad_00[8];
    u32 size;
    u8 data[4];
} ScreenData;

typedef struct BgEntry {
    u8 pad_00[8];
    ScreenData *screen;
} BgEntry;

typedef struct BgRecord {
    u8 pad_00[4];
    s16 scrollY;
} BgRecord;

typedef struct ObjElement {
    u8 pad_00[0x14];
    s32 animIndex;
} ObjElement;

typedef struct ProfileBlock {
    u32 words[4];
} ProfileBlock;

typedef struct MenuFlags {
    u8 pad0 : 1;
    u8 hasProgress : 1;
    u8 hasCategory : 1;
    u8 hasUnlockedEntry : 1;
    u8 pad4_7 : 4;
} MenuFlags;

typedef struct MenuContext {
    s8 state;
    u8 mode;
    u8 pad_02;
    s8 selectedIndex;
    u8 pad_04[0x10 - 0x04];
    fx32 cloudSpeedX;
    fx32 cloudSpeedY;
    fx32 cloudOffsetX;
    fx32 cloudOffsetY;
    u8 pad_20[2];
    MenuFlags flags;
    u8 pad_23;
    int messageHandle;
    RecordSelectionView selection;
    u8 mainBg[0x4c];
    u8 subBg[0x4c];
    u8 mainObj[0x647c];
    u8 subObj[0x647c];
    u8 fileView[0xc];
    ProfileBlock profileCopy;
} MenuContext;

extern MenuContext *gOv002MenuWork_0206c464;
extern const BgContainerConfig gOv002MenuMainBgConfig_0206acc4;
extern const BgContainerConfig gOv002MenuSubBgConfig_0206acd8;
extern const ObjManagerConfig gOv002MenuMainObjConfig_0206acec;
extern const ObjManagerConfig gOv002MenuSubObjConfig_0206ad04;
extern u32 gPanelUiResourcePaths_0206c364[4];
extern const char sOv002_WxcWlmP2_0206c410[];
extern void InitOv002SubPanelGraphics_02062368(void);
extern void *NNSi_FndAllocFromDefaultHeap_0202a178(u32 size);
extern void MI_CpuFill8_01ff8830(void *dst, u32 value, u32 size);
extern void LoadPackedFileView_020ba25c(void *view, u32 path, BOOL fromTop);
extern int Msg_OpenContainerAndReadHeader_0202cc6c(const char *path, u32 kind, u32 fromTop);
extern void GX_SetBankForSubOBJExtPltt_02008c24(int bank);
extern void GX_SetBankForOBJExtPltt_02008784(int bank);
extern void FX_Div_020629a8(void);
extern void InitBackgroundContainer_020b7d58(void *container, const BgContainerConfig *config);
extern void LoadTagTrackerResourceFile_020b7e24(void *container, u32 resourceId);
extern void *LoadFileAllocFromHeapTail_0202c48c(u32 resourceId, u32 kind);
extern void GetBgDataFromArchive_0202b554(BgGraphicsData *out, void *archive, int screenIndex, int characterIndex,
                                 int paletteIndex);
extern void GX_LoadBGPltt_02007250(void *data, u32 offset, u32 size);
extern void GX_LoadBG0Char_020078d0(void *data, u32 offset, u32 size);
extern void GX_LoadBG0Scr_02007550(void *data, u32 offset, u32 size);
extern void GX_LoadBG1Scr_02007630(void *data, u32 offset, u32 size);
extern void GXS_LoadBGPltt_020072b4(void *data, u32 offset, u32 size);
extern void GXS_LoadBG0Char_02007940(void *data, u32 offset, u32 size);
extern void GXS_LoadBG0Scr_020075c0(void *data, u32 offset, u32 size);
extern void GXS_LoadBG1Scr_020076a0(void *data, u32 offset, u32 size);
extern void NNSi_FndFreeFromDefaultHeap_0202a1c4(void *block);
extern BgEntry *FindActiveBackgroundScreenResourceById_020b8558(void *container, int entryId);
extern BgRecord *FindActiveRecordById_020b8184(void *container, int id);
extern void InitializeResourceContainer_020b8bd4(void *container, ObjManagerConfig *config);
extern void InitObjManagerAndMark_020b9060(void *container, ObjManagerConfig *config);
extern void PXI_Init_020b9078(void *container, u32 value);
extern void LoadWidgetDescriptorsFromFile_020b8f98(void *container, u32 resourceId, int count);
extern void SetAllElementObjectModes_020b97fc(void *container, int mode);
extern void *FindWidgetById_020b90a4(void *container, int id);
extern void SetIndexedRecordPriority_0204f178(void *container, int animIndex, int value);
extern void SetEntrySlotsVisible_020b9580(void *container, void *element, BOOL visible);
extern BOOL HasAnyMenuEntryUnlocked_020648d0(void);
extern int GetRecordFlagBits_02066fb0(void);
extern BOOL GetCategoryFlagState_020699e8(int category, int flag);
extern int DispatchContextCommand_02066c78(u32 command, int arg1, int arg2, int arg3);
extern void ApplySelectedSubitemValues_020b94fc(void *container, void *element, int useAlt);
extern void LoadAvatarObjPalette_02067b24(BOOL useSubScreen);
extern ProfileBlock *GetPackedFields_02066fc8(void);
extern void ResetSelectionView_02067a84(RecordSelectionView *view);
extern void SetGroupSlotsVisible_02068248(void *container, RecordSelectionView *view, BOOL visible);
extern void SetWidgetRootDpadEnabled_020b9874(void *container, BOOL enabled);
extern void SetWidgetRootTouchEnabled_020b984c(void *container, BOOL enabled);
extern void SetFocusedWidget_020b96e4(void *container, void *element);
extern void SetWidgetRootInputCallback_020b9098(void *container, void (*callback)(void *element));
extern void ResolveEntryStoreWord_020b9088(void *container, int id, void (*callback)(void *element));
extern fx32 NextSharedRandom16Scaled_0202a9d0(u32 range);
extern void ChangeMenuState(int state);
extern void OnPopupElementTouched(void *element);
extern void SelectMenuEntry1(void *element);
extern void SelectMenuEntry2(void *element);
extern void SelectMenuEntry3(void *element);
extern void SelectMenuEntry4(void *element);
extern void SetMenuStateFlag10(void *element);
extern void SetMenuSelection2(void *element);
extern void SetMenuSelection1(void *element);

static inline void SetElementEnabled(void *container, int elementId, BOOL enabled)
{
    SetEntrySlotsVisible_020b9580(container, FindWidgetById_020b90a4(container, elementId), enabled);
}

static inline void SetElementMode(void *container, int elementId, int mode)
{
    SetWidgetRecordMode_020b97b8(container, (const struct WidgetPositionRecord *)(FindWidgetById_020b90a4(container, elementId)), mode);
}

static inline void SetElementNumber(void *container, int elementId, int value)
{
    SetWidgetAnimationFrame_020b96a0(container, (const struct WidgetPositionRecord *)(FindWidgetById_020b90a4(container, elementId)), value);
}

static inline void SetElementPriority(void *container, int elementId, int priority)
{
    SetIndexedRecordPriority_0204f178(container, ((ObjElement *)FindWidgetById_020b90a4(container, elementId))->animIndex, priority);
}

static inline void GetElementPosition(void *container, int elementId, WidgetPoint *position)
{
    ResolveWidgetPositionComponents_020b9360(container, FindWidgetById_020b90a4(container, elementId), position,
                                    WIDGET_POSITION_COMBINED_XY);
}

static inline void SetElementPosition(void *container, int elementId, WidgetPoint *position)
{
    SetWidgetPosition_020b91c8(container, FindWidgetById_020b90a4(container, elementId), position, WIDGET_POSITION_COMBINED_XY);
}

#define RESOURCE_KEY(handle, index) (((((handle) + 0x8000U) & 0xfffffc) << 7) | 0x80000000 | (index))

void InitMenuContext_0206331c(int entryMode)
{
    BgContainerConfig mainBgConfig = gOv002MenuMainBgConfig_0206acc4;
    BgContainerConfig subBgConfig = gOv002MenuSubBgConfig_0206acd8;
    ObjManagerConfig mainObjConfig = gOv002MenuMainObjConfig_0206acec;
    ObjManagerConfig subObjConfig = gOv002MenuSubObjConfig_0206ad04;
    BgGraphicsData bgData;
    WidgetPoint highPosition;
    WidgetPoint midPosition;
    void *archive;
    void *subArchive;
    BgEntry *entry;
    int level;
    BgRecord *record;
    int focus;

    InitOv002SubPanelGraphics_02062368();
    gOv002MenuWork_0206c464 = NNSi_FndAllocFromDefaultHeap_0202a178(sizeof(MenuContext));
    MI_CpuFill8_01ff8830(gOv002MenuWork_0206c464, (u8)0, sizeof(MenuContext));
    gOv002MenuWork_0206c464->state = -1;
    gOv002MenuWork_0206c464->mode = 0;
    LoadPackedFileView_020ba25c(gOv002MenuWork_0206c464->fileView, gPanelUiResourcePaths_0206c364[2], TRUE);
    gOv002MenuWork_0206c464->messageHandle = Msg_OpenContainerAndReadHeader_0202cc6c(sOv002_WxcWlmP2_0206c410, 0x10, 0);
    GX_SetBankForSubOBJExtPltt_02008c24(0x100);
    GX_SetBankForOBJExtPltt_02008784(0);
    *(vu32 *)0x04000000 = (*(vu32 *)0x04000000 & ~0x1f00) | 0x1f00;
    *(vu32 *)0x04001000 = (*(vu32 *)0x04001000 & ~0x1f00) | 0x1e00;
    FX_Div_020629a8();

    mainObjConfig.cellResourceId = RESOURCE_KEY(gOv002MenuWork_0206c464->messageHandle, 2);
    mainObjConfig.animResourceId = RESOURCE_KEY(gOv002MenuWork_0206c464->messageHandle, 3);
    InitBackgroundContainer_020b7d58(gOv002MenuWork_0206c464->mainBg, &mainBgConfig);
    LoadTagTrackerResourceFile_020b7e24(gOv002MenuWork_0206c464->mainBg, RESOURCE_KEY(gOv002MenuWork_0206c464->messageHandle, 0));
    archive = LoadFileAllocFromHeapTail_0202c48c(RESOURCE_KEY(gOv002MenuWork_0206c464->messageHandle, 1), 0x10);
    GetBgDataFromArchive_0202b554(&bgData, archive, -1, 0, 0);
    GX_LoadBGPltt_02007250(bgData.palette->data, 0, bgData.palette->size);
    GX_LoadBG0Char_020078d0(bgData.character->data, 0, bgData.character->size);
    NNSi_FndFreeFromDefaultHeap_0202a1c4(archive);
    archive = LoadFileAllocFromHeapTail_0202c48c(gPanelUiResourcePaths_0206c364[0], 0x10);
    GetBgDataFromArchive_0202b554(&bgData, archive, -1, 0, 0);
    GX_LoadBG0Char_020078d0(bgData.character->data, 0x7000, bgData.character->size);
    NNSi_FndFreeFromDefaultHeap_0202a1c4(archive);
    entry = FindActiveBackgroundScreenResourceById_020b8558(gOv002MenuWork_0206c464->mainBg, 0);
    GX_LoadBG1Scr_02007630(entry->screen->data, 0, entry->screen->size);
    entry = FindActiveBackgroundScreenResourceById_020b8558(gOv002MenuWork_0206c464->mainBg, 2);
    GX_LoadBG0Scr_02007550(entry->screen->data, FindActiveRecordById_020b8184(gOv002MenuWork_0206c464->mainBg, 2)->scrollY << 6,
                  entry->screen->size);

    InitializeResourceContainer_020b8bd4(gOv002MenuWork_0206c464->mainObj, NULL);
    InitObjManagerAndMark_020b9060(gOv002MenuWork_0206c464->mainObj, &mainObjConfig);
    PXI_Init_020b9078(gOv002MenuWork_0206c464->mainObj, gPanelUiResourcePaths_0206c364[1]);
    LoadWidgetDescriptorsFromFile_020b8f98(gOv002MenuWork_0206c464->mainObj, mainObjConfig.animResourceId, 0x14);
    SetAllElementObjectModes_020b97fc(gOv002MenuWork_0206c464->mainObj, 3);
    SetElementMode(gOv002MenuWork_0206c464->mainObj, 4, 0);
    SetElementMode(gOv002MenuWork_0206c464->mainObj, 5, 0);
    SetElementMode(gOv002MenuWork_0206c464->mainObj, 6, 0);
    SetElementMode(gOv002MenuWork_0206c464->mainObj, 7, 0);
    SetElementMode(gOv002MenuWork_0206c464->mainObj, 8, 0);
    SetElementMode(gOv002MenuWork_0206c464->mainObj, 9, 0);
    SetElementMode(gOv002MenuWork_0206c464->mainObj, 10, 0);
    SetElementMode(gOv002MenuWork_0206c464->mainObj, 11, 0);
    SetElementMode(gOv002MenuWork_0206c464->mainObj, 12, 0);
    SetElementMode(gOv002MenuWork_0206c464->mainObj, 13, 0);
    SetElementMode(gOv002MenuWork_0206c464->mainObj, 14, 0);
    SetElementMode(gOv002MenuWork_0206c464->mainObj, 15, 0);
    SetElementMode(gOv002MenuWork_0206c464->mainObj, 16, 0);
    SetElementMode(gOv002MenuWork_0206c464->mainObj, 17, 0);
    SetElementMode(gOv002MenuWork_0206c464->mainObj, 18, 0);
    SetElementNumber(gOv002MenuWork_0206c464->mainObj, 15, 0);
    SetElementNumber(gOv002MenuWork_0206c464->mainObj, 16, 2);
    SetElementNumber(gOv002MenuWork_0206c464->mainObj, 17, 4);
    SetElementNumber(gOv002MenuWork_0206c464->mainObj, 18, 5);
    SetElementPriority(gOv002MenuWork_0206c464->mainObj, 6, 0xff);
    SetElementPriority(gOv002MenuWork_0206c464->mainObj, 7, 0xff);
    SetElementPriority(gOv002MenuWork_0206c464->mainObj, 8, 0xff);
    SetElementPriority(gOv002MenuWork_0206c464->mainObj, 9, 0xff);
    SetElementPriority(gOv002MenuWork_0206c464->mainObj, 10, 0xff);
    SetElementPriority(gOv002MenuWork_0206c464->mainObj, 11, 0xff);
    SetElementPriority(gOv002MenuWork_0206c464->mainObj, 12, 0xff);
    SetElementPriority(gOv002MenuWork_0206c464->mainObj, 13, 0xff);
    SetElementPriority(gOv002MenuWork_0206c464->mainObj, 4, 0);
    SetElementPriority(gOv002MenuWork_0206c464->mainObj, 5, 0);

    subObjConfig.cellResourceId = RESOURCE_KEY(gOv002MenuWork_0206c464->messageHandle, 6);
    subObjConfig.animResourceId = RESOURCE_KEY(gOv002MenuWork_0206c464->messageHandle, 7);
    InitBackgroundContainer_020b7d58(gOv002MenuWork_0206c464->subBg, &subBgConfig);
    LoadTagTrackerResourceFile_020b7e24(gOv002MenuWork_0206c464->subBg, RESOURCE_KEY(gOv002MenuWork_0206c464->messageHandle, 4));
    subArchive = LoadFileAllocFromHeapTail_0202c48c(RESOURCE_KEY(gOv002MenuWork_0206c464->messageHandle, 5), 0x10);
    GetBgDataFromArchive_0202b554(&bgData, subArchive, -1, 0, 0);
    GXS_LoadBGPltt_020072b4(bgData.palette->data, 0, bgData.palette->size);
    GXS_LoadBG0Char_02007940(bgData.character->data, 0, bgData.character->size);
    entry = FindActiveBackgroundScreenResourceById_020b8558(gOv002MenuWork_0206c464->subBg, 0);
    GXS_LoadBG1Scr_020076a0(entry->screen->data, 0, entry->screen->size);
    entry = FindActiveBackgroundScreenResourceById_020b8558(gOv002MenuWork_0206c464->subBg, 2);
    record = FindActiveRecordById_020b8184(gOv002MenuWork_0206c464->subBg, 2);
    GXS_LoadBG0Scr_020075c0(entry->screen->data, record->scrollY << 6, entry->screen->size);

    InitializeResourceContainer_020b8bd4(gOv002MenuWork_0206c464->subObj, NULL);
    InitObjManagerAndMark_020b9060(gOv002MenuWork_0206c464->subObj, &subObjConfig);
    PXI_Init_020b9078(gOv002MenuWork_0206c464->subObj, gPanelUiResourcePaths_0206c364[3]);
    LoadWidgetDescriptorsFromFile_020b8f98(gOv002MenuWork_0206c464->subObj, subObjConfig.animResourceId, 0xd);
    SetAllElementObjectModes_020b97fc(gOv002MenuWork_0206c464->subObj, 3);
    SetWidgetRecordMode_020b97b8(gOv002MenuWork_0206c464->subObj, (const struct WidgetPositionRecord *)(FindWidgetById_020b90a4(gOv002MenuWork_0206c464->subObj, 11)), 1);
    SetWidgetRecordMode_020b97b8(gOv002MenuWork_0206c464->subObj, (const struct WidgetPositionRecord *)(FindWidgetById_020b90a4(gOv002MenuWork_0206c464->subObj, 12)), 1);
    SetWidgetRecordMode_020b97b8(gOv002MenuWork_0206c464->subObj, (const struct WidgetPositionRecord *)(FindWidgetById_020b90a4(gOv002MenuWork_0206c464->subObj, 0)), 1);
    SetElementEnabled(gOv002MenuWork_0206c464->subObj, 5, TRUE);
    SetElementMode(gOv002MenuWork_0206c464->subObj, 5, 0);
    ClearWidgetRecordActiveBits_020b95e4(gOv002MenuWork_0206c464->subObj, (const struct WidgetPositionRecord *)(FindWidgetById_020b90a4(gOv002MenuWork_0206c464->subObj, 0x15)));
    ClearWidgetRecordActiveBits_020b95e4(gOv002MenuWork_0206c464->subObj, (const struct WidgetPositionRecord *)(FindWidgetById_020b90a4(gOv002MenuWork_0206c464->subObj, 0x16)));
    if (HasAnyMenuEntryUnlocked_020648d0()) {
        gOv002MenuWork_0206c464->flags.hasUnlockedEntry = TRUE;
    } else {
        SetEntrySlotsVisible_020b9580(gOv002MenuWork_0206c464->subObj, FindWidgetById_020b90a4(gOv002MenuWork_0206c464->subObj, 0x16), FALSE);
    }
    if (GetCategoryFlagState_020699e8(GetRecordFlagBits_02066fb0(), -1)) {
        gOv002MenuWork_0206c464->flags.hasCategory = TRUE;
    } else {
        SetEntrySlotsVisible_020b9580(gOv002MenuWork_0206c464->subObj, FindWidgetById_020b90a4(gOv002MenuWork_0206c464->subObj, 0x15), FALSE);
    }
    if (!DispatchContextCommand_02066c78(1, 0, 0, 0)) {
        gOv002MenuWork_0206c464->flags.hasProgress = TRUE;
        ApplySelectedSubitemValues_020b94fc(gOv002MenuWork_0206c464->subObj, FindWidgetById_020b90a4(gOv002MenuWork_0206c464->subObj, 2), 0);
    }

    level = DispatchContextCommand_02066c78(8, 0, 0, 0);
    if (DispatchContextCommand_02066c78(5, 0, 0, 0)) {
        level = 0;
    }
    if (level >= 80) {
        SetEntrySlotsVisible_020b9580(gOv002MenuWork_0206c464->subObj, FindWidgetById_020b90a4(gOv002MenuWork_0206c464->subObj, 0x18), TRUE);
        GetElementPosition(gOv002MenuWork_0206c464->subObj, 0x18, &highPosition);
        *(volatile fx32 *)&highPosition.y = ((highPosition.y >> 12) + 20) << 12;
        SetElementPosition((*(MenuContext *volatile *)&gOv002MenuWork_0206c464)->subObj, 0x18, &highPosition);
    } else if (level >= 50) {
        SetEntrySlotsVisible_020b9580(gOv002MenuWork_0206c464->subObj, FindWidgetById_020b90a4(gOv002MenuWork_0206c464->subObj, 0x17), TRUE);
        GetElementPosition(gOv002MenuWork_0206c464->subObj, 0x17, &midPosition);
        *(volatile fx32 *)&midPosition.y = ((midPosition.y >> 12) + 20) << 12;
        SetElementPosition((*(MenuContext *volatile *)&gOv002MenuWork_0206c464)->subObj, 0x17, &midPosition);
    }

    LoadAvatarObjPalette_02067b24(TRUE);
    {
        MenuContext *context = gOv002MenuWork_0206c464;

        context->profileCopy = *GetPackedFields_02066fc8();
        context->selection.selection = &context->profileCopy;
    }
    ResetSelectionView_02067a84(&gOv002MenuWork_0206c464->selection);
    gOv002MenuWork_0206c464->selection.basePriority = 200;
    gOv002MenuWork_0206c464->selection.flags.mode = 3;
    gOv002MenuWork_0206c464->selection.position.x = 200 << 12;
    gOv002MenuWork_0206c464->selection.position.y = 67 << 12;
    BuildSelectionViewRecords_02067c10(gOv002MenuWork_0206c464->subObj, &gOv002MenuWork_0206c464->selection);
    SetGroupSlotsVisible_02068248(gOv002MenuWork_0206c464->subObj, &gOv002MenuWork_0206c464->selection, TRUE);
    SetWidgetRootDpadEnabled_020b9874(gOv002MenuWork_0206c464->subObj, TRUE);
    SetWidgetRootTouchEnabled_020b984c(gOv002MenuWork_0206c464->subObj, TRUE);
    gOv002MenuWork_0206c464->selectedIndex = 0;
    focus = 1;
    switch (entryMode) {
    case 0:
    case 2:
        if (gOv002MenuWork_0206c464->flags.hasCategory) {
            SetWidgetAnimationFrame_020b96a0(gOv002MenuWork_0206c464->subObj, (const struct WidgetPositionRecord *)(FindWidgetById_020b90a4(gOv002MenuWork_0206c464->subObj, 0x15)), 1);
        }
        break;
    case 3:
        if (DispatchContextCommand_02066c78(1, 0, 0, 0)) {
            gOv002MenuWork_0206c464->selectedIndex = 1;
            focus = 2;
            if (gOv002MenuWork_0206c464->flags.hasUnlockedEntry) {
                SetWidgetAnimationFrame_020b96a0(gOv002MenuWork_0206c464->subObj, (const struct WidgetPositionRecord *)(FindWidgetById_020b90a4(gOv002MenuWork_0206c464->subObj, 0x16)),
                                    1);
            }
        } else if (gOv002MenuWork_0206c464->flags.hasCategory) {
            SetWidgetAnimationFrame_020b96a0(gOv002MenuWork_0206c464->subObj, (const struct WidgetPositionRecord *)(FindWidgetById_020b90a4(gOv002MenuWork_0206c464->subObj, 0x15)), 1);
        }
        break;
    case 6:
        gOv002MenuWork_0206c464->selectedIndex = 3;
        focus = 4;
        break;
    }
    SetFocusedWidget_020b96e4(gOv002MenuWork_0206c464->subObj, FindWidgetById_020b90a4(gOv002MenuWork_0206c464->subObj, focus));
    SetWidgetRootInputCallback_020b9098(gOv002MenuWork_0206c464->subObj, OnPopupElementTouched);
    ResolveEntryStoreWord_020b9088(gOv002MenuWork_0206c464->subObj, 1, SelectMenuEntry1);
    ResolveEntryStoreWord_020b9088(gOv002MenuWork_0206c464->subObj, 2, SelectMenuEntry2);
    ResolveEntryStoreWord_020b9088(gOv002MenuWork_0206c464->subObj, 3, SelectMenuEntry3);
    ResolveEntryStoreWord_020b9088(gOv002MenuWork_0206c464->subObj, 4, SelectMenuEntry4);
    ResolveEntryStoreWord_020b9088(gOv002MenuWork_0206c464->subObj, 5, SetMenuStateFlag10);
    ResolveEntryStoreWord_020b9088(gOv002MenuWork_0206c464->subObj, 11, SetMenuSelection2);
    ResolveEntryStoreWord_020b9088(gOv002MenuWork_0206c464->subObj, 12, SetMenuSelection1);
    gOv002MenuWork_0206c464->cloudSpeedX = NextSharedRandom16Scaled_0202a9d0(0x1000) + 0x1000;
    gOv002MenuWork_0206c464->cloudOffsetX = NextSharedRandom16Scaled_0202a9d0(0);
    gOv002MenuWork_0206c464->cloudSpeedY = NextSharedRandom16Scaled_0202a9d0(0x1000) + 0x1000;
    gOv002MenuWork_0206c464->cloudOffsetY = (NextSharedRandom16Scaled_0202a9d0(0) + 0x80) << 12;
    NNSi_FndFreeFromDefaultHeap_0202a1c4(subArchive);
    ChangeMenuState(0);
}
