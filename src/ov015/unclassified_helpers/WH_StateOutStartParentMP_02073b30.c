#include "nitro/types.h"

typedef struct WMStartMPCallback {
    u16 apiId;
    u16 error;
    u16 state;
} WMStartMPCallback;

typedef struct WirelessMPHelper {
    u8 reserved00[0x18];
    void (*connectCallback)(void *argument);
    u8 reserved1c[0x24];
    s32 mode;
    u8 reserved44[0xc];
    s32 systemState;
} WirelessMPHelper;

typedef struct WMDataSharingInfo WMDataSharingInfo;

extern WirelessMPHelper gWhState_0207e980;
extern WMDataSharingInfo gWirelessDataSharingStorage_0207fbc0;
extern u32 sWirelessDataSharingDoubleMode_0207e864;
extern void WH_SetError_020737d4(s32 error);
extern void SetPanelTransitionMode_020737c4(s32 state);
extern s32 WM_StartDataSharing_02011cc0(WMDataSharingInfo *info, u16 port,
                              u16 aidBitmap, u16 dataLength, BOOL doubleMode);

#pragma opt_propagation off

extern BOOL WH_StartPort13DataSharing_02073c48(void);

void WH_StateOutStartParentMP_02073b30(void *argument)
{
    WMStartMPCallback *callback = argument;
    s32 result;

    if (callback->error != 0) {
        WH_SetError_020737d4(callback->error);
        SetPanelTransitionMode_020737c4(9);
        return;
    }

    switch (callback->state) {
    case 10:
        if (gWhState_0207e980.mode == 2) {
            if (gWhState_0207e980.systemState == 4) {
                if (!WH_StartPort13DataSharing_02073c48()) {
                    SetPanelTransitionMode_020737c4(9);
                }
                return;
            }
            if (gWhState_0207e980.systemState == 6) {
                return;
            }
        } else if (gWhState_0207e980.mode == 4) {
            u16 sharingAidBitmap = 15;
            u16 sharingPort = 13;

            result = WM_StartDataSharing_02011cc0(&gWirelessDataSharingStorage_0207fbc0, sharingPort,
                                        sharingAidBitmap, 0,
                                        sWirelessDataSharingDoubleMode_0207e864);
            if (result != 0) {
                WH_SetError_020737d4(result);
                SetPanelTransitionMode_020737c4(9);
                return;
            }
            SetPanelTransitionMode_020737c4(5);
            if (gWhState_0207e980.connectCallback != NULL) {
                gWhState_0207e980.connectCallback(callback);
            }
            return;
        }

        SetPanelTransitionMode_020737c4(4);
        if (gWhState_0207e980.connectCallback != NULL) {
            gWhState_0207e980.connectCallback(callback);
        }
        break;
    case 11:
        break;
    case 12:
        break;
    case 13:
        break;
    }
}
