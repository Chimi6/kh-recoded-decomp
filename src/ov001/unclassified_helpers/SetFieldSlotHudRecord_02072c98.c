#include "nitro/types.h"

typedef struct FieldSlotRecordIds {
    int ids[8];
} FieldSlotRecordIds;

extern const FieldSlotRecordIds gFieldSlotHudRecordIds_0209dd1c;

typedef struct FieldSlotHud {
    u8 reserved000[0x480];
    u32 reservedFlags : 20;
    u32 slotLabelsDirty : 1;
    u32 remainingFlags : 11;
    u8 reserved484[0x174];
    void *slotRecords[3];
} FieldSlotHud;

typedef struct FieldHudHandle {
    u32 reserved00;
    FieldSlotHud *manager;
} FieldHudHandle;

extern FieldHudHandle gFieldSceneGlobals_020a04a4;
extern BOOL gPanelActive_0205fde4;
extern BOOL IsHudFlag9Set_02072884(void);
extern void *GetSceneTagTracker_020711b0(void);
extern void *FindActiveRecordById_020b8184(void *pool, u32 recordId);
extern int MapFieldSlotIndex_02072c6c(int slot);
extern int CountAssignedFieldSlots_0207169c(void);
extern void SetTrackerRecordY_020b81e0(void *pool, void *record, s16 y);
extern void TagTracker_InvokeCallback_020b8210(void *pool, void *record);

void SetFieldSlotHudRecord_02072c98(int slot, int kind, BOOL useKind)
{
    FieldSlotRecordIds ids = gFieldSlotHudRecordIds_0209dd1c;
    int *recordIds = ids.ids;

    if (IsHudFlag9Set_02072884()) {
        void *pool = GetSceneTagTracker_020711b0();
        void *record;

        if (useKind) {
            record = FindActiveRecordById_020b8184(pool, (u16)recordIds[kind]);
        } else {
            record = FindActiveRecordById_020b8184(pool, 570);
        }

        int index = MapFieldSlotIndex_02072c6c(slot);
        FieldSlotHud *manager = gFieldSceneGlobals_020a04a4.manager;

        if (manager->slotLabelsDirty || gPanelActive_0205fde4) {
            manager->slotRecords[index] = record;
            return;
        }

        int top = 22 - CountAssignedFieldSlots_0207169c() * 2 + index * 2;
        SetTrackerRecordY_020b81e0(pool, record, (s16)top);
        TagTracker_InvokeCallback_020b8210(pool, record);
    }
}
