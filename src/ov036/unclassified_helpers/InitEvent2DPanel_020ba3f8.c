#include "nitro/types.h"

typedef int (*Event2DPanelStateFn)(void);

typedef struct Event2DPanelArgs {
    u8 reserved00;
    s8 value01;
    s16 value02;
    s16 value04;
} Event2DPanelArgs;

typedef struct Event2DPanelSlot { u8 data[0x9c]; } Event2DPanelSlot;

typedef struct Event2DPanelActor { u8 data[0x138]; } Event2DPanelActor;

typedef struct Event2DScreenLayer { u8 data[0x54]; } Event2DScreenLayer;

typedef struct Event2DPanelWork {
    u16 value00;
    u16 value02;
    u16 value04;
    u16 flags;
    s32 state;
    void *pxiHandle;
    u8 channels[2][0x648];
    u8 reserved0ca0[0x1048 - 0xca0];
    void *resourceD;
    void *characterArchive;
    void *backgroundArchive;
    void *objectArchive;
    u32 projection[14];
    Event2DPanelSlot *slots;
    Event2DPanelActor *actors;
    Event2DScreenLayer *layers;
    u8 reserved109c[0x10fc - 0x109c];
} Event2DPanelWork;

typedef struct Event2DPanelManager {
    void *buffer;
    Event2DPanelWork *work;
    void *extra;
} Event2DPanelManager;

extern Event2DPanelManager gEvent2DPanelManager_020c3920;

Event2DPanelStateFn InitEvent2DPanel_020ba3f8(Event2DPanelArgs *args);

#define GetCurrentTaskWork NNSi_FndGetCurrentRootHeap_0202a764
#define InitPcmChannel AllocateScriptVmBuffer_020257c4
#define CreateTask CreateTaskObject_0202a448
#define LoadOverlaySync LoadOverlayAfterGeometryTransfer_02029f78
#define UnloadOverlaySync UnloadOverlayAfterGeometryTransfer_02029f98

typedef void (*ProtectionCallback)(void);

typedef u32 (*ProtectionCallbackRunner)(ProtectionCallback callback);

typedef int (*ProtectionDetector)(ProtectionCallbackRunner runner, ProtectionCallback callback, void *userData);

extern void *gTextWindowControllerTaskClass_020c390c[5];
extern const char sOv036_Ev2DBgP2_020c36f8[];
extern const char sOv036_Ev2DChtexP2_020c3704[];
extern const char sOv036_Ev2DObjP2_020c3714[];
extern Event2DPanelWork *GetCurrentTaskWork(void);
extern void InitPcmChannel(void *channel, u32 bytes, u32 parameter);
extern void *CreateTask(void *descriptor, void *userData);
extern void InitPanelDisplay_020bc1b0(void);
extern void ClearStageManagerFlags31IfActive_020877dc(void);
extern void *Msg_OpenContainerAndReadHeader_0202cc6c(const char *path, int kind, BOOL fromEnd);
extern void *NNSi_FndAllocFromDefaultHeap_0202a178(u32 bytes);
extern void ResetSlotScene_020bb428(void);
extern void LoadDefaultProjectionValues_0202a7b4(u32 *projection);
extern char OVERLAY_104_ID_00000068[];
extern void LoadOverlaySync(int processor, int overlayId);
extern void UnloadOverlaySync(int processor, int overlayId);
extern u32 InvokeOptionalCallback_020ba3e0(ProtectionCallback callback);
extern int __DSProt_DetectDummy_020d1f90(ProtectionCallbackRunner runner, ProtectionCallback callback, void *userData);
extern int __DSProt_DetectNotEmulator_020d1f54(ProtectionCallbackRunner runner, ProtectionCallback callback, void *userData);
extern int __DSProt_DetectFlashcart_020d1ea0(ProtectionCallbackRunner runner, ProtectionCallback callback, void *userData);
extern int RunPanelStateMachine_020ba620(void);

static inline BOOL ProtectionCheckFailed(ProtectionDetector detector)
{
    ProtectionCallback callback = NULL;
    return detector(InvokeOptionalCallback_020ba3e0, callback, NULL) == ~(u32)callback;
}

Event2DPanelStateFn InitEvent2DPanel_020ba3f8(Event2DPanelArgs *args)
{
    gEvent2DPanelManager_020c3920.work = GetCurrentTaskWork();
    InitPcmChannel(gEvent2DPanelManager_020c3920.work->channels[0], 0x8000, 13);
    InitPcmChannel(gEvent2DPanelManager_020c3920.work->channels[1], 0x10000, 13);
    gEvent2DPanelManager_020c3920.work->value00 = args->value01;
    gEvent2DPanelManager_020c3920.work->value02 = args->value02;
    gEvent2DPanelManager_020c3920.work->value04 = args->value04;
    gEvent2DPanelManager_020c3920.work->flags = 3;
    gEvent2DPanelManager_020c3920.work->pxiHandle = CreateTask(gTextWindowControllerTaskClass_020c390c, NULL);
    InitPanelDisplay_020bc1b0();
    ClearStageManagerFlags31IfActive_020877dc();
    gEvent2DPanelManager_020c3920.work->backgroundArchive = Msg_OpenContainerAndReadHeader_0202cc6c(
        sOv036_Ev2DBgP2_020c36f8, 13, FALSE);
    gEvent2DPanelManager_020c3920.work->characterArchive = Msg_OpenContainerAndReadHeader_0202cc6c(
        sOv036_Ev2DChtexP2_020c3704, 13, FALSE);
    gEvent2DPanelManager_020c3920.work->objectArchive = Msg_OpenContainerAndReadHeader_0202cc6c(
        sOv036_Ev2DObjP2_020c3714, 13, FALSE);
    gEvent2DPanelManager_020c3920.work->layers = NNSi_FndAllocFromDefaultHeap_0202a178(2 * sizeof(Event2DScreenLayer));
    gEvent2DPanelManager_020c3920.work->slots = NNSi_FndAllocFromDefaultHeap_0202a178(8 * sizeof(Event2DPanelSlot));
    gEvent2DPanelManager_020c3920.work->actors = NNSi_FndAllocFromDefaultHeap_0202a178(5 * sizeof(Event2DPanelActor));
    ResetSlotScene_020bb428();
    LoadDefaultProjectionValues_0202a7b4(gEvent2DPanelManager_020c3920.work->projection);
    gEvent2DPanelManager_020c3920.work->projection[3] = 0;
    gEvent2DPanelManager_020c3920.work->projection[4] = 300 << 12;
    LoadOverlaySync(0, (int)OVERLAY_104_ID_00000068);
    BOOL failed = ProtectionCheckFailed(__DSProt_DetectDummy_020d1f90);
    if (failed) {
        NNSi_FndAllocFromDefaultHeap_0202a178(0xc00);
    }
    if (!ProtectionCheckFailed(__DSProt_DetectNotEmulator_020d1f54) ||
        ProtectionCheckFailed(__DSProt_DetectFlashcart_020d1ea0)) {
        NNSi_FndAllocFromDefaultHeap_0202a178(0x100fc);
    }
    UnloadOverlaySync(0, (int)OVERLAY_104_ID_00000068);
    gEvent2DPanelManager_020c3920.work->state = 0;
    return RunPanelStateMachine_020ba620;
}
