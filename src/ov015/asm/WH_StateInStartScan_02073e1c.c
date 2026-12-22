#include "nitro/types.h"

typedef struct WMScanExParam {
    void *scanBuf;
    u16 scanBufSize;
    u16 channelList;
    u16 maxChannelTime;
    u8 bssid[6];
    u16 scanType;
    u16 ssidLength;
    u8 ssid[32];
    u16 ssidMatchLength;
    u16 rsv[7];
} WMScanExParam;

typedef struct WirelessHelperState {
    u8 pad_00[0xe];
    u16 channel;
} WirelessHelperState;

static inline u32 MATH_CountLeadingZeros(u32 x)
{
#if defined(__MWERKS__)
    asm {
        clz x, x
    }
    return x;
#else
    return x ? __builtin_clz(x) : 32;
#endif
}

static inline u32 MATH_CountTrailingZeros(u32 x)
{
    return 32 - MATH_CountLeadingZeros(~x & (x - 1));
}

extern WirelessHelperState gWhState_0207e980;
extern WMScanExParam gWhScanExParam_0207ea60;
extern u8 gWirelessScanBuffer_0207efa0[];
extern u16 GetTransitionFrame_020115ac(void);
extern u16 GetDispersionScanPeriod_02011610(void);
extern void WH_SetError_020737d4(int code);
extern void MI_CpuFill8_01ff8830(void *destination, u32 value, u32 size);
extern int WM_StartScanEx_02011868(void (*callback)(void *arg), const WMScanExParam *param);
extern void WH_StateOutStartScanEx_02073f34(void *arg);

BOOL WH_StateInStartScan_02073e1c(void)
{
    u16 allowed = GetTransitionFrame_020115ac();
    int result;

    if (allowed == 0x8000) {
        WH_SetError_020737d4(3);
        return FALSE;
    }
    if (allowed == 0) {
        WH_SetError_020737d4(0x16);
        return FALSE;
    }

    if (gWhState_0207e980.channel == 0) {
        u32 channel = MATH_CountTrailingZeros(gWhScanExParam_0207ea60.channelList) + 1;

        do {
            channel++;
            if (channel > 16) {
                channel = 1;
            }
        } while (!(allowed & (1 << (channel - 1))));
        gWhScanExParam_0207ea60.channelList = 1 << (channel - 1);
    } else {
        gWhScanExParam_0207ea60.channelList = 1 << (gWhState_0207e980.channel - 1);
    }

    gWhScanExParam_0207ea60.maxChannelTime = GetDispersionScanPeriod_02011610();
    gWhScanExParam_0207ea60.scanBuf = gWirelessScanBuffer_0207efa0;
    gWhScanExParam_0207ea60.scanBufSize = 0x400;
    gWhScanExParam_0207ea60.scanType = 1;
    gWhScanExParam_0207ea60.ssidLength = 0;
    MI_CpuFill8_01ff8830(gWhScanExParam_0207ea60.ssid, (u8)0xff, sizeof(gWhScanExParam_0207ea60.ssid));

    result = WM_StartScanEx_02011868(WH_StateOutStartScanEx_02073f34, &gWhScanExParam_0207ea60);
    if (result == 2) {
        return TRUE;
    }
    WH_SetError_020737d4(result);
    return FALSE;
}
