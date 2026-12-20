#include "nitro/types.h"

typedef enum HudGaugeMarkerStyle {
    HUD_GAUGE_MARKER_FILLED_PAIR = 0,
    HUD_GAUGE_MARKER_PARTIAL_PAIR = 1,
    HUD_GAUGE_MARKER_EMPTY_PAIR = 2,
    HUD_GAUGE_MARKER_FILLED_SINGLE = 3,
    HUD_GAUGE_MARKER_EMPTY_SINGLE = 4,
    HUD_GAUGE_MARKER_NONE = -1
} HudGaugeMarkerStyle;

typedef struct HudGaugeLayout {
    u32 offset;
    u32 size;
    s32 cellCount;
} HudGaugeLayout;

typedef struct HudGaugeTable {
    s32 markerStyle;
    HudGaugeLayout layouts[3];
} HudGaugeTable;

extern HudGaugeTable gHudGaugeTable_0209edcc;

typedef struct SceneRecord {
    u16 id;
    s16 originX;
    s16 originY;
    u16 width;
    u16 height;
    s16 offsetX;
    s16 offsetY;
    u16 reserved0e;
    s32 userData;
    s32 active;
    u32 attributes;
    u8 reserved1c[0x1c];
} SceneRecord;

typedef struct GaugeState {
    u8 reserved00[0x44];
    s32 rowCount;
    u8 reserved48[0x144 - 0x48];
    SceneRecord *markerTemplates[5];
} GaugeState;

typedef struct SceneTagTracker SceneTagTracker;

extern GaugeState *gFieldHudGaugeState_020a04ac;
extern SceneTagTracker *GetSceneTagTracker_020711b0(void);
extern SceneRecord *FindActiveRecordById_020b8184(SceneTagTracker *tracker, u32 id);
extern SceneRecord *CopyElementLayout_020b7f2c(SceneTagTracker *tracker, SceneRecord *record, const SceneRecord *layout);
extern SceneRecord *AddRecordFromTemplate_020b7ecc(SceneTagTracker *tracker, const SceneRecord *layout, u16 id, int userData);
extern void SetTrackerRecordPosition_020b81e8(SceneTagTracker *tracker, SceneRecord *record, int x, int y);
extern void TagTracker_InvokeCallback_020b8210(SceneTagTracker *tracker, SceneRecord *record);

void UpdateGaugeMarker_020738d4(int row, BOOL filled, BOOL last)
{
    int *style = &gHudGaugeTable_0209edcc.markerStyle;
    GaugeState *state = gFieldHudGaugeState_020a04ac;
    int odd = row % 2;
    SceneTagTracker *tracker = GetSceneTagTracker_020711b0();
    int half;
    u16 id;
    SceneRecord *record;

    if (odd == 1) {
        switch (*style) {
        case HUD_GAUGE_MARKER_FILLED_SINGLE:
            *style = filled ? HUD_GAUGE_MARKER_FILLED_PAIR : HUD_GAUGE_MARKER_PARTIAL_PAIR;
            break;
        case HUD_GAUGE_MARKER_EMPTY_SINGLE:
            *style = HUD_GAUGE_MARKER_EMPTY_PAIR;
            break;
        }
    } else {
        *style = filled ? HUD_GAUGE_MARKER_FILLED_SINGLE : HUD_GAUGE_MARKER_EMPTY_SINGLE;
    }

    if (last || odd == 1) {
        half = row / 2;
        id = (u16)(half + 50000);
        if (state->rowCount > 0 && half <= state->rowCount / 2) {
            record = FindActiveRecordById_020b8184(tracker, id);
            CopyElementLayout_020b7f2c(tracker, record, state->markerTemplates[*style]);
        } else {
            s16 x = state->markerTemplates[0]->originX;
            record = AddRecordFromTemplate_020b7ecc(tracker, state->markerTemplates[*style], id, 11);
            SetTrackerRecordPosition_020b81e8(tracker, record, (s16)((s16)(x - half)), (s16)state->markerTemplates[0]->originY);
        }
        TagTracker_InvokeCallback_020b8210(tracker, record);
        *style = HUD_GAUGE_MARKER_NONE;
    }
}
