#include "nitro/types.h"

typedef struct LayerIdTable {
    int ids[3];
} LayerIdTable;

typedef struct EntrySummary EntrySummary;

typedef struct HudContext {
    u8 pad_000[0x2e4];
    s32 unk_2E4;
    s32 unk_2E8;
    u8 pad_2ec[0x2f4 - 0x2ec];
    u8 unk_2F4[0x450 - 0x2f4];
    void *layerBuffers[3];
    u8 pad_45c[0x480 - 0x45c];
    u32 unk_480_0 : 8;
    u32 layersRequested : 1;
    u32 layersLoaded : 1;
    u32 unk_480_10 : 10;
    u32 unk_480_20 : 1;
    u32 unk_480_21 : 11;
    u8 pad_484[0x51c - 0x484];
    u8 textWindow[0x6e4 - 0x51c];
    EntrySummary *entrySummaries;
    u16 *recordText;
} HudContext;

typedef struct HudGlobals {
    u32 unk_00;
    HudContext *context;
} HudGlobals;

extern HudGlobals gFieldSceneGlobals_020a04a4;
extern const LayerIdTable gFieldHudRestoreLayerIds_0209dbd0;
extern void *GetFieldSceneManager_0207123c(void);
extern void ReleaseSlotLabelWindowsAndMessages_0206fa2c(HudContext *context);
extern void *UpdateWidgetLayerDefault_020b9df0(void *widgets, int layer);
extern void MarkTileTableRowDirty_020b9e00(void *widgets, int layer);
extern void MIi_CpuCopyFast_01ff878c(const void *src, void *dst, u32 size);
extern void NNSi_FndFreeFromDefaultHeap_0202a1c4(void *memory);
extern void ShutDownStageCaption_020cf09c(void *object);
extern void ArmAreaSequence1AtGaugeMax_020bc3b8(void);
extern void RedrawFieldMenuPageAndSelectionTags_02078180(void);
extern void CallVirtualHandlerSlot1_02001574(void *object, int arg);
extern void Text_UploadTileBuffer_02001520(void *window);

void UnloadHudLayersAndRecordText_02072ec8(void)
{
    HudContext *context = gFieldSceneGlobals_020a04a4.context;
    void *widgets = GetFieldSceneManager_0207123c();
    LayerIdTable layers = gFieldHudRestoreLayerIds_0209dbd0;
    int i;
    int layer;
    void *tile;

    if (!context->layersRequested || !context->layersLoaded) {
        return;
    }
    ReleaseSlotLabelWindowsAndMessages_0206fa2c(context);
    context->layersLoaded = 0;
    context->unk_480_20 = 0;
    context->unk_2E4 = 0;
    context->unk_2E8 = 0;
    for (i = 0; i < 3; i++) {
        layer = layers.ids[i];
        tile = UpdateWidgetLayerDefault_020b9df0(widgets, layer);
        MIi_CpuCopyFast_01ff878c(context->layerBuffers[i], tile, 0x800);
        MarkTileTableRowDirty_020b9e00(widgets, layer);
        NNSi_FndFreeFromDefaultHeap_0202a1c4(context->layerBuffers[i]);
        context->layerBuffers[i] = NULL;
    }
    ShutDownStageCaption_020cf09c(context->unk_2F4);
    NNSi_FndFreeFromDefaultHeap_0202a1c4(context->entrySummaries);
    context->entrySummaries = NULL;
    NNSi_FndFreeFromDefaultHeap_0202a1c4(context->recordText);
    context->recordText = NULL;
    ArmAreaSequence1AtGaugeMax_020bc3b8();
    RedrawFieldMenuPageAndSelectionTags_02078180();
    CallVirtualHandlerSlot1_02001574(context->textWindow, 0);
    Text_UploadTileBuffer_02001520(context->textWindow);
}
