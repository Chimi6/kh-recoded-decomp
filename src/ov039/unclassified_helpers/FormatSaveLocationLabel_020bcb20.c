#include "nitro/types.h"

typedef struct RecordSaveData {
    u8 pad_0000[0x28d4];
    s8 worldId;
    s8 areaId;
} RecordSaveData;

extern u16 gGridLabelBuffer_020bea04[64];
extern RecordSaveData *gSaveIoStateDataTail_0205fe0c;
extern const u16 sGridLabelSpacedSeparator_020be8ac[];
extern const u16 sGridLabelSeparator_020be8b4[];
extern const u16 sGridLabelJoinedFormat_020be8bc[];
extern const u16 sGridLabelSingleFormat_020be8a4[];
extern int GetMenuSelection_020bc914(void);
extern u32 GetRuntimeStateFlags_020bc7f8(void);
extern int GetCurrentFieldStageCode_020644b0(void);
extern s16 GetLanguageIndex_0202b788(void);
extern const u16 *GetGridTableValue_02051f48(int worldId, int areaId);
extern int OS_SNPrintf_0202e080(u16 *dst, u32 len, const u16 *fmt, ...);

static inline BOOL IsInRoom900(void)
{
    return GetCurrentFieldStageCode_020644b0() == 900;
}

u16 *FormatSaveLocationLabel_020bcb20(RecordSaveData *save)
{
    int areaId;
    int worldId;
    BOOL joined;

    if (GetMenuSelection_020bc914() != 3) {
        if (!(GetRuntimeStateFlags_020bc7f8() & 0x4000) && IsInRoom900()) {
            OS_SNPrintf_0202e080(gGridLabelBuffer_020bea04, 0x40, sGridLabelSingleFormat_020be8a4,
                                GetGridTableValue_02051f48(8, -1));
            goto done;
        }
        if (GetRuntimeStateFlags_020bc7f8() == 0x4000 && save == gSaveIoStateDataTail_0205fe0c) {
            gGridLabelBuffer_020bea04[0] = 0;
            goto done;
        }
    }

    areaId = save->areaId;
    worldId = save->worldId;
    u32 location = (u32)areaId | ((u32)worldId << 16);

    if (location > 0x2000a) {
        goto higherLocation;
    }
    joined = TRUE;
    if (location >= 0x2000a) {
        goto languageRule;
    }
    if (location > 3) {
        goto formatLabel;
    }
    if (location < 1) {
        goto formatLabel;
    }
    switch (location) {
    case 1:
    case 2:
    case 3:
        goto singleLocationLabel;
    }
    goto formatLabel;

higherLocation:
    joined = TRUE;
    if (location > 0x2000b) {
        goto highestLocation;
    }
    if (location == 0x2000b) {
        goto languageRule;
    }
    goto formatLabel;

highestLocation:
    if (location != 0x2000c) {
        goto formatLabel;
    }
languageRule:

    joined = GetLanguageIndex_0202b788() != 4 && GetLanguageIndex_0202b788() != 5;
    goto formatLabel;

singleLocationLabel:
    joined = FALSE;

formatLabel:
    if (joined) {
        const u16 *worldName = GetGridTableValue_02051f48(worldId, -1);
        const u16 *areaName = GetGridTableValue_02051f48(worldId, areaId);

        OS_SNPrintf_0202e080(gGridLabelBuffer_020bea04, 0x40, sGridLabelJoinedFormat_020be8bc, worldName,
                            GetLanguageIndex_0202b788() == 2 ? sGridLabelSpacedSeparator_020be8ac : sGridLabelSeparator_020be8b4,
                            areaName);
    } else {
        OS_SNPrintf_0202e080(gGridLabelBuffer_020bea04, 0x40, sGridLabelSingleFormat_020be8a4,
                            GetGridTableValue_02051f48(worldId, areaId));
    }
done:
    return gGridLabelBuffer_020bea04;
}
