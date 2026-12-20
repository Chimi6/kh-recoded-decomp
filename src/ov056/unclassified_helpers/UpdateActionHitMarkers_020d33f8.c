#include "nitro/types.h"

#pragma opt_common_subs off

typedef struct ActionMarkerActor ActionMarkerActor;

typedef struct ActionRecord {
    u8 reserved00[0x3c];
    u32 flags;
    u8 reserved40[0x50];
} ActionRecord;

typedef struct ActionMarkerState {
    u32 kind;
    u32 type;
    u32 reserved08;
    void *info;
    u8 reserved10[0x58 - 0x10];
    s32 index;
    s32 startFrame;
    s32 endFrame;
    s32 style;
    u32 reserved68;
    ActionRecord *records;
    u32 reserved70;
    BOOL emitHitMarkers;
    u32 reserved78;
    s16 *groupId;
    u8 reserved80;
    s8 markerHandle;
} ActionMarkerState;

typedef struct ActionHitEntry {
    void (*onHit)(ActionMarkerActor *, void *, void *);
    void *context;
    u8 reserved08[0x18];
} ActionHitEntry;

struct ActionMarkerActor {
    u8 reserved00[0x1f8];
    void (*onEnd)(ActionMarkerActor *, int, int);
    u8 reserved1fc[0x234 - 0x1fc];
    u32 modelFlags;
    u8 reserved238[0x760 - 0x238];
    s32 frame;
    u32 reserved764;
    BOOL modeChangePending;
    u8 reserved76c[0x9b4 - 0x76c];
    u8 player;
    u8 reserved9b5[0x9ec - 0x9b5];
    s32 markerTarget;
    u8 reserved9f0[0xa51 - 0x9f0];
    s8 actionIndex;
    u8 reserveda52[0x1078 - 0xa52];
    ActionMarkerState *action;
    u8 reserved107c[0x10ec - 0x107c];
    void (*onEvent)(ActionMarkerActor *, int);
};

extern BOOL InvokeFieldMinigameActiveCallback_02072040(void);
extern void SelectHitReaction_020cfdb4(ActionMarkerActor *, ActionRecord *, int);
extern void ApplyAnimRootMotion_020cff8c(ActionMarkerActor *, ActionRecord *);
extern void InitSlotEntryFromRecord_020d1a68(ActionHitEntry *, void *, int, void *, int);
extern void SpawnGroupHitMarker_020d3c30(ActionMarkerActor *, void *, void *);
extern void SetGroupSlotTarget_020a8ea8(int groupId, int index, s32 target);
extern BOOL IsGroupMemberActive_020a8d1c(int groupId, int index);
extern void StopAndClearSoundEmitter_020a8e14(int groupId, int index);
extern void SpawnTimedAuraMarker_020d3b4c(ActionMarkerState *, ActionMarkerActor *, s32 frame);
extern int ProcessTargetHitEntries_020d012c(ActionMarkerActor *, ActionRecord *, ActionHitEntry *);
extern BOOL UpdateActionPhase_020d0294(ActionMarkerActor *, ActionRecord *, int);
extern BOOL HandlePendingCommand_020d03b8(ActionMarkerActor *);

void UpdateActionHitMarkers_020d33f8(ActionMarkerActor *actor)
{
    BOOL which = InvokeFieldMinigameActiveCallback_02072040();
    ActionMarkerState *state = actor->action;
    ActionRecord *record = &state->records[actor->actionIndex];
    ActionHitEntry hitEntry;
    s16 groupId;

    SelectHitReaction_020cfdb4(actor, record, which);
    ApplyAnimRootMotion_020cff8c(actor, record);
    InitSlotEntryFromRecord_020d1a68(&hitEntry, record, which, state, actor->player);
    if (state->emitHitMarkers != FALSE) {
        hitEntry.onHit = SpawnGroupHitMarker_020d3c30;
        hitEntry.context = state;
    }
    if (state->groupId != NULL) {
        groupId = *state->groupId;
        if (state->markerHandle != -1) {
            SetGroupSlotTarget_020a8ea8(groupId, state->markerHandle, actor->markerTarget);
            if (actor->frame >= state->endFrame
                && IsGroupMemberActive_020a8d1c(groupId, state->markerHandle)) {
                StopAndClearSoundEmitter_020a8e14(groupId, state->markerHandle);
                state->markerHandle = -1;
            }
        }
        SpawnTimedAuraMarker_020d3b4c(state, actor, actor->frame);
    }
    if (!ProcessTargetHitEntries_020d012c(actor, record, &hitEntry)
        && !UpdateActionPhase_020d0294(actor, record, which) && actor->modeChangePending) {
        u32 modelFlag4 = actor->modelFlags & 4;

        if (!HandlePendingCommand_020d03b8(actor)) {
            if (modelFlag4) {
                if (!(record->flags & 4)) {
                    actor->onEvent(actor, 1);
                    if (actor->onEnd != NULL) {
                        actor->onEnd(actor, 0, -1);
                    }
                } else {
                    actor->onEvent(actor, 5);
                }
            } else {
                actor->onEvent(actor, 4);
            }
        }
    }
}
