#include "nitro/types.h"

typedef struct Panel {
    u8 pad_0000[0x4c];
    s32 usedSlotCount;
    u8 pad_0050[0x6674 - 0x50];
    BOOL sessionFailed;
} Panel;

extern char OVERLAY_104_ID_00000068[];
extern BOOL IsSoundStreamActive_0204ded4(int stream);
extern void LoadOverlayAfterGeometryTransfer_02029f78(int processor, int overlayId);
extern void UnloadOverlayAfterGeometryTransfer_02029f98(int processor, int overlayId);
extern s32 __DSProt_DetectFlashcart_020d1ea0(void *task, void *callback, int arg);
extern s32 __DSProt_DetectEmulator_020d1f18(void *task, void *callback, int arg);
extern s32 __DSProt_DetectNotDummy_020d1fcc(void *task, void *callback, int arg);
extern u32 RunProtectionCallback_020613e0(void (*callback)(void));
extern void DSProt_OnDetection_02061b6c(void);
extern void StartSceneAfterTitle_02061b30(void);
extern int World_GetField4_02063630(void);
extern int IsSessionReady_0206364c(void);
extern void SetPanelState_02061db0(Panel *panel, s32 state, u32 param1, u32 param2);
extern void ApplyPanelMenuFlags_02061bf4(Panel *panel, BOOL selectContinue);

int WaitPanelWorldSession_02062a98(Panel *panel)
{
    int result = -1;

    if (panel->sessionFailed) {
        if (!IsSoundStreamActive_0204ded4(1)) {
            BOOL detected;
            void *callback;

            LoadOverlayAfterGeometryTransfer_02029f78(0, (int)OVERLAY_104_ID_00000068);
            detected = __DSProt_DetectFlashcart_020d1ea0(RunProtectionCallback_020613e0, DSProt_OnDetection_02061b6c, 0) ==
                       ~(u32)DSProt_OnDetection_02061b6c;
            if (!detected) {
                callback = NULL;
                detected = __DSProt_DetectEmulator_020d1f18(RunProtectionCallback_020613e0, callback, 0) == ~(u32)callback;
                if (detected) {
                    DSProt_OnDetection_02061b6c();
                } else {
                    detected = __DSProt_DetectNotDummy_020d1fcc(RunProtectionCallback_020613e0, StartSceneAfterTitle_02061b30, 0) ==
                               ~(u32)StartSceneAfterTitle_02061b30;
                    if (!detected) {
                        return -2;
                    }
                }
            }
            UnloadOverlayAfterGeometryTransfer_02029f98(0, (int)OVERLAY_104_ID_00000068);
            result = -2;
        }
    } else {
        switch (World_GetField4_02063630()) {
        case 1:
            SetPanelState_02061db0(panel, 1, 0, 0x10);
            panel->usedSlotCount = IsSessionReady_0206364c();
            ApplyPanelMenuFlags_02061bf4(panel, FALSE);
            result = 6;
            break;
        case 2:
            panel->sessionFailed = TRUE;
            break;
        }
    }
    return result;
}
