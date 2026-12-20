#include "nitro/types.h"
#include "nitro/fx.h"

#pragma opt_common_subs off

#define STAGE_ORB_COUNT 0x80

typedef struct StageOrb {
    int phase;
    VecFx32 velocity;
    fx32 value;
    u32 link[2];
    void *sprite;
    VecFx32 position;
    s16 scale;
    s16 baseScale;
    u8 frame;
    u8 frameTimer;
    u8 width;
    u8 height;
    s16 alpha;
    s16 rotation;
} StageOrb;

typedef struct StageOrbPool {
    StageOrb orbs[STAGE_ORB_COUNT];
    u8 drawList[0x1d0];
    u8 sprite[4];
} StageOrbPool;

#define STAGE_ORB_BURST_MAX 0x34

typedef struct StageOrbBurst {
    u8 active;
    u8 count;
    s8 orbs[STAGE_ORB_BURST_MAX];
    struct StageEntry *collector;
    fx32 timer;
} StageOrbBurst;

typedef struct StageModelResource {
    u8 reserved00[0x1c];
    fx32 positionScale;
} StageModelResource;

typedef struct StageModelRenderObject {
    u32 flags;
    StageModelResource *model;
    u8 reserved08[0x50];
    StageModelResource *drawModel;
} StageModelRenderObject;

typedef struct StageModelNode {
    u16 flags;
    u8 reserved02[0x1e];
    StageModelRenderObject renderObject;
    u8 reserved7c[0x5c];
    u8 jointAnimation[0x24];
    u16 colorScale;
    u8 reservedfe[2];
} StageModelNode;

typedef struct StageResourceHeader {
    u16 reserved00;
    u16 recordCount;
} StageResourceHeader;

typedef struct StageResourceContainer {
    StageResourceHeader *header;
    u8 cursor;
    u8 reserved05[3];
} StageResourceContainer;

typedef struct StageFollowerActor {
    u8 reserved000[0x14];
    StageModelNode node;
    u8 reserved114[0xbc];
    u8 slotId;
    u8 reserved1d1[3];
    int jointIndex;
    MtxFx43 matrix;
    u8 stateFlags;
    u8 reserved209[3];
    StageResourceContainer container;
    int seqArc;
    struct StageEntry *owner;
} StageFollowerActor;

#define STAGE_MOTION_EASE_OUT 1

typedef struct StageMotion {
    fx32 elapsed;
    fx32 duration;
    VecFx32 start;
    VecFx32 end;
    fx32 speed;
    fx32 accel;
} StageMotion;

typedef struct StageItemModel {
    u16 flags;
    u8 reserved02[0x1e];
    StageModelRenderObject renderObject;
    u16 yaw;
    u8 reserved07e[2];
    MtxFx33 rotation;
    VecFx32 position;
    VecFx32 scale;
    u8 reserved0bc[0x1c];
    u8 blend[0x24];
    u16 colorScale;
    u8 reserved0fe[6];
    StageMotion motion;
    u8 reserved12c[0xc];
} StageItemModel;

typedef struct StageResourceItem {
    u8 flags;
    u8 variant;
    u8 reserved02[2];
    StageItemModel model;
} StageResourceItem;

typedef struct StageResourceList {
    StageResourceItem *items;
    u8 count;
    u8 reserved05[3];
} StageResourceList;

typedef struct StageResourceGroup {
    StageResourceList *lists;
    u8 count;
    u8 reserved05[3];
} StageResourceGroup;

typedef struct StageScreenPoint {
    fx32 x;
    fx32 y;
} StageScreenPoint;

typedef struct StageMarker {
    u8 reserved00[0x10];
    StageScreenPoint screen;
    u8 reserved18[0x18];
    u8 timer;
    u8 flags;
    u8 reserved32[2];
} StageMarker;

typedef struct StageMarkerList {
    StageMarker *markers;
    u8 count;
    u8 reserved05[3];
} StageMarkerList;

typedef struct StageHudMessage {
    u8 kind;
    u8 timer;
    u8 flags;
    u8 reserved03;
    union {
        int args[3];
        char text[12];
    };
} StageHudMessage;

#define FLURRY_START_FRAME 0
#define FLURRY_RETURN_LENGTH 1
#define FLURRY_ANIMATION 2
#define FLURRY_HIT_END 3
#define FLURRY_RECOVER_ANIMATION 9

typedef struct StageEntryAction {
    s16 soundSeqArc;
    u8 reserved02[2];
    s8 hitSoundIndex;
    s8 soundIndex;
    s16 soundFrame;
    fx32 power;
    u16 chance;
    u16 critical;
    u16 accuracy;
    u8 reserved12[2];
    u8 minRepeats;
    u8 maxRepeats;
    u8 targetKind;
    u8 range;
    u16 pressWindow;
    u16 effectLength;
    u8 kind;
    u8 element;
    u8 reserved1e[2];
    u8 animation;
    u8 reserved21;
    u8 hitEffectCategory;
    u8 hitEffectIndex;
    u8 hitEffectAnimation;
    u8 altEffectCategory;
    u8 altEffectIndex;
    u8 altEffectAnimation;
    union {
        struct {
            union {
                u8 castFrame;
                u8 variant;
            };
            union {
                u8 effectFrame;
                u8 recoverAnimation;
            };
            union {
                u8 returnFrame;
                u8 shotInterval;
            };
            union {
                u8 effectCategory;
                u8 returnEndFrame;
            };
            union {
                u8 effectIndex;
                u8 windupAnimation;
            };
            u8 effectAnimation;
            union {
                struct {
                    u8 healEffectCategory;
                    u8 healEffectIndex;
                    u8 healEffectAnimation;
                };
                struct {
                    u8 reserved2e;
                    u8 attackStyle;
                    u8 extraReach;
                };
                struct {
                    u8 aimEffectCategory;
                    u8 aimEffectIndex;
                    u8 aimEffectAnimation;
                };
                struct {
                    u8 castEffectCategory;
                    u8 castEffectIndex;
                    u8 castEffectAnimation;
                };
                struct {
                    u8 reserved2e2;
                    u8 volleyPause;
                    u8 dropPause;
                };
            };
            u8 shotCategory;
            u8 shotIndex;
            u8 shotAnimation;
            union {
                u8 statusTurns;
                u8 castStyle;
            };
            u8 itemSlot;
            u8 effect;
            u8 effectArg;
        };
        struct {
            u8 reserved28[4];
            u8 rushEffectCategory;
            u8 rushEffectIndex;
            u8 rushEffectAnimation;
        };
        struct {
            u8 comboAnimations[4];
            u8 comboEndFrames[4];
            u8 comboRecoverFrame;
            u8 comboStyle;
        };
        struct {
            u8 flurry[10];
            u8 flurryPressFrames[6];
        };
    };
} StageEntryAction;

typedef struct StageEntry StageEntry;

typedef struct StageItemActionTable {
    u32 count;
    StageEntryAction actions[1];
} StageItemActionTable;

typedef struct StageWork {
    u32 frameCounter;
    u16 turn;
    u8 state;
    s8 stateStep;
    u32 flags;
    u8 stateTimer;
    u8 targetSlot;
    u8 targetColumn;
    u8 introStep;
    u8 introValue;
    u8 introKind;
    u8 reserved012[2];
    StageEntry *entries;
    u8 entryCount;
    u8 primaryCount;
    u8 secondaryCount;
    u8 currentEntry;
    u8 reserved01c[4];
    void *subModeTask;
    u8 commandId;
    u8 fieldSlot;
    u8 targetIndex;
    u8 commandEffectKind;
    u8 reserved028[4];
    StageEntryAction itemActions[3];
    StageMarker *commandMarkers[9];
    StageFollowerActor weapon;
    StageMarkerList markerLists[4];
    u8 reserved334[4];
    StageHudMessage hudMessage;
    u8 shadowHeightIndex;
    u8 panelState;
    u8 reserved34a[2];
    StageFollowerActor *shadowActors[2];
    void *messages;
    StageResourceList *lists[0x3e];
    StageResourceGroup *groups[0x1b];
    u8 reserved4bc[0x53c - 0x4bc];
    StageOrbPool orbPool;
    u8 reserved2310[4];
    StageItemActionTable *itemActionTable;
    int menuDepth;
    int menuStack[3];
    fx32 frameStep;
} StageWork;

typedef struct StageContext {
    u8 reserved000[6];
    u16 flags;
    u8 reserved008[0x1c - 8];
    s8 pendingChoice;
    u8 sceneReady;
    u8 reserved01e[3];
    u8 endKind;
    u8 reserved022[4];
    s16 unk26;
    s16 unk28;
    u8 reserved02a[8];
    s16 cooldown;
    s16 effectTimer;
    u8 reserved036[0xb8 - 0x36];
    StageWork *stageWork;
} StageContext;

extern StageContext *gMovieContextState_020bc4e0;

void CreateStageResourceGroup(int category, StageResourceContainer *container);

void CreateStageResourceList(int index, int count, void *archive, u8 modelIndex, u8 blockIndex);

typedef struct StageEntryNode {
    u16 flags;
    u8 reserved02[0x22];
    void *modelResource;
    u8 reserved028[0x54];
    u16 yaw;
    u8 reserved07e[2];
    MtxFx33 rotation;
    VecFx32 position;
    u8 reserved0b0[0x28];
    u8 jointAnimation[0x24];
    u8 reserved0fc[0x98];
} StageEntryNode;

typedef struct StageEntrySlot {
    u8 reserved000[0x10];
    u32 flags;
    StageEntryNode node;
    VecFx32 shadowPosition;
} StageEntrySlot;

typedef struct StageGroundShadow {
    u8 reserved00[0xa4];
    VecFx32 position;
    VecFx32 scale;
    u8 reservedbc[0x48];
} StageGroundShadow;

#define STAGE_ENTRY_ENEMY 1
#define STAGE_ENTRY_STATUS_COUNT 11
#define STAGE_ENTRY_STATUS_10 10

typedef struct StagePathModel {
    u8 reserved000[0x20];
    u32 renderFlags;
    u8 reserved024[0x104 - 0x24];
    void *nodes;
    int nodeIndex;
    int animation;
    fx32 frame;
    int state;
    VecFx32 position;
    VecFx32 direction;
    fx32 scale;
    u16 angle;
    u16 turn;
} StagePathModel;

typedef struct StageItemSpec {
    u16 category;
    u8 index;
    u8 animation;
} StageItemSpec;

typedef struct StageEntryHit {
    fx32 amount;
    int accuracy;
    u16 critical;
    s16 minDamage;
    u8 element;
    u8 heal;
    StageItemSpec effect;
    StageItemSpec altEffect;
    u8 reserved16[2];
    struct StageEntry *source;
} StageEntryHit;

typedef struct StageEntryMove {
    StageMotion motion;
    fx32 duration;
    fx32 pause;
    u8 phase;
    u8 reserved31[3];
} StageEntryMove;

struct StageEntry {
    u8 kind;
    u8 index;
    s8 row;
    s8 column;
    u8 state;
    u8 previousState;
    u8 stateStep;
    u8 reserved007;
    u32 flags;
    int waitFrames;
    s8 actionIndex;
    u8 mainTarget;
    u8 targetCount;
    u8 targets[9];
    StageOrbBurst orbBursts[3];
    s16 hp;
    s16 maxHp;
    s16 shownHp;
    s16 checkedHp;
    u16 strength;
    u16 defense;
    u8 reserved0e8[4];
    u16 hitRate;
    u8 reserved0ee[2];
    fx32 minDamage;
    BOOL countsForProgress;
    u8 reserved0f8[4];
    u8 orbsMin;
    u8 orbsMax;
    u8 reserved0fe[2];
    u8 elementRates[4];
    u8 reserved104[4];
    s8 actionCount;
    u8 reserved109[3];
    StageEntryAction *actions;
    s8 statuses[STAGE_ENTRY_STATUS_COUNT];
    u8 shownStatusIcon;
    int delay;
    int animationFrame;
    u8 animation;
    u8 sceneSlot;
    u8 reserved126[2];
    fx32 radius;
    fx32 groundHeight;
    VecFx32 overheadOffset;
    u8 idleAnimation;
    u8 hurtAnimation;
    u8 downAnimation;
    u8 stepAnimation;
    u8 guardAnimation;
    u8 hurtVoices[2];
    u8 altHurtVoices[2];
    u8 downVoice;
    u8 reserved146[0x16];
    StageEntrySlot slot;
    u8 reserved310[0x10];
    s16 frameStep;
    u8 reserved322[0xa];
    u8 actorSlot;
    u8 reserved32d[3];
    StageResourceContainer *resources;
    StageFollowerActor *attachment;
    u8 reserved338[4];
    StageEntryHit hit;
    StageEntryMove move;
    StageResourceItem *effects[5];
    StageResourceItem *statusItem;
    StagePathModel *pathModel;
    StageGroundShadow shadow;
    int voiceSeqArc;
    u16 magic;
    u8 abilities;
    u8 reserved4b3;
};

typedef struct StageRenderCapture {
    union {
        u8 unk00;
        u8 flurryRound;
    };
    union {
        u8 comboStage;
        u8 sweepStage;
    };
    union {
        u8 comboCount;
        u8 shotsFired;
        u8 comboHit;
        u8 flurryHit;
        u8 castsDone;
    };
    u8 reserved03;
    union {
        int teamLeader;
        int shotCount;
        int comboLength;
        int castCount;
    };
    union {
        int reviveWait;
        int shotTimer;
        int castWait;
    };
    union {
        fx32 flurryHitEnd;
        fx32 castDelay;
    };
    StageEntry *entry;
    fx32 castTimer;
    VecFx32 panelOffset;
} StageRenderCapture;

extern StageRenderCapture gStageEntryRenderCapturePrefix_020cff28;
extern void GetPositionAboveGround(VecFx32 *position, StageEntry *entry);

void DrawStageEntryModels(StageEntrySlot *slot, BOOL drawShadow);

#define FRAME_TO_FX32(x) ((fx32)((x) > 0 ? (f32)((x) << FX32_SHIFT) + 0.5f : (f32)((x) << FX32_SHIFT) - 0.5f))
#define IN_PRESS_WINDOW(f)                                                                                          \
    (FRAME_TO_FX32(f) - window <= gStageEntryRenderCapturePrefix_020cff28.castTimer && gStageEntryRenderCapturePrefix_020cff28.castTimer < FRAME_TO_FX32(f))
#define IN_EARLY_WINDOW(f)                                                                                          \
    (FRAME_TO_FX32(f) - window - early < gStageEntryRenderCapturePrefix_020cff28.castTimer &&                                          \
     gStageEntryRenderCapturePrefix_020cff28.castTimer < FRAME_TO_FX32(f) - window)
#define FLURRY_RUN 10
#define FLURRY_HITS 20
#define FLURRY_LAST_HITS 25
#define FLURRY_HIT 100
#define FLURRY_RETURN 103

extern StageEntryAction *GetEntryAction_020c3075(StageEntry *entry);
extern BOOL IsStageEntryFrozen_020c2ad5(StageEntry *entry);
extern int GetEntryAnimationFrame_020c2a2d(StageEntry *entry);
extern void ClearEntryActionState_020c54b9(StageEntry *entry);
extern void ChooseEntryMainTarget_020c3ae9(StageEntry *entry);
extern void ShowEntryPairPanel_020c4435(StageEntry *entry, StageEntry *target);
extern void CheckPairTimedPress_020c45ed(StageEntry *entry, StageEntry *target);
extern void GetEntryPosition_020c2b15(VecFx32 *position, StageEntry *entry);
extern StageResourceItem *SpawnStageItem_020bd041(StageEntry *owner, int category, u8 index, u8 animation,
                                         const VecFx32 *position, BOOL persistent);
extern void PlayStageSound_020bcf2d(int seqArcNo, int index, BOOL checked);
extern s32 GetHudLabelId_02072d45(int labelIndex);
extern void ShowFieldMessageLine_02072ad1(int kind, ...);
extern int FindResourceIndexByName_0201aafc(const void *dict, const char *name);
extern void FinishEntryAction_020c55c1(StageEntry *entry);
extern void SetSceneEntryAnimation_020c278d(StageEntry *entry, int animation, int blend, int reset);
extern void GetEntryMoveEnds_020c2e05(StageEntry *entry, VecFx32 *start, VecFx32 *end, BOOL toTarget);
extern void StartStageEntryMotion_020c3ef1(StageEntry *entry, const VecFx32 *start, const VecFx32 *end, fx32 duration,
                                  int profile);
extern BOOL StepEntryMotion_020c3fa1(StageEntry *entry, fx32 step);
extern u32 IsEntryFlag2Set_020c2a25(StageEntry *entry);
extern void ComputeEntryHit_020c4a81(StageEntry *entry, StageEntryHit *hit);
extern void ForEachActionTarget_020c4895(StageEntry *entry, int seqArcNo, int soundIndex);
extern void ApplyActionToTargets_020c46a5(StageEntry *entry);
extern void ReleaseStageItem_020bd37d(StageResourceItem *item);
extern const char sOv041_Bip01_020cf710[];

static inline StageResourceItem *SpawnOnEntry(StageEntry *entry, u8 index, u8 animation, BOOL persistent)
{
    VecFx32 position;

    GetEntryPosition_020c2b15(&position, entry);
    return SpawnStageItem_020bd041(entry, 0xff, index, animation, &position, persistent);
}

static inline void UpdateFlurryHitEnd(StageEntryAction *action)
{
    fx32 hitEnd;

    switch (gStageEntryRenderCapturePrefix_020cff28.flurryHit) {
    default:
        return;
    case 4:
        hitEnd = FRAME_TO_FX32(action->flurry[FLURRY_HIT_END + gStageEntryRenderCapturePrefix_020cff28.flurryHit]);
        break;
    case 5:
        hitEnd = FRAME_TO_FX32(action->flurry[FLURRY_HIT_END + gStageEntryRenderCapturePrefix_020cff28.flurryHit]);
        break;
    }
    gStageEntryRenderCapturePrefix_020cff28.flurryHitEnd = hitEnd;
}

static inline void SelectNextFlurryStep(int *nextStep, StageRenderCapture *capture)
{
    switch (capture->flurryRound) {
    case 0:
        capture->flurryRound++;
        *nextStep = FLURRY_HITS;
        return;
    case 1:
        *nextStep = FLURRY_HITS;
        return;
    case 2:
        *nextStep = FLURRY_HITS;
        return;
    case 3:
        *nextStep = FLURRY_RETURN;
        return;
    }
}

void EntryActionFlurry_020c946c(u8 entryIndex)
{
    StageWork *work = gMovieContextState_020bc4e0->stageWork;
    StageEntry *entry = &work->entries[entryIndex];
    StageEntryAction *action = GetEntryAction_020c3075(entry);
    int frame;
    BOOL again = FALSE;
    int seconds;
    u8 hit;

    if (!IsStageEntryFrozen_020c2ad5(entry) && entry->stateStep > 4) {
        gStageEntryRenderCapturePrefix_020cff28.castTimer += FX32_ONE;
    }
    frame = GetEntryAnimationFrame_020c2a2d(entry);
    seconds = gStageEntryRenderCapturePrefix_020cff28.castTimer >> FX32_SHIFT;
    if (action->flurryPressFrames[0] + 1 == seconds || action->flurryPressFrames[1] + 1 == seconds ||
        action->flurryPressFrames[2] + 1 == seconds) {
        ClearEntryActionState_020c54b9(entry);
        ChooseEntryMainTarget_020c3ae9(entry);
    } else if (action->flurryPressFrames[3] + 1 == seconds || action->flurryPressFrames[4] + 1 == seconds) {
        ClearEntryActionState_020c54b9(entry);
    }
    if (entry->flags & STAGE_ENTRY_ENEMY) {
        StageEntry *target = &work->entries[entry->targets[0]];
        fx32 window = 4 * FX32_ONE;
        fx32 early = window;

        if (entry->statuses[STAGE_ENTRY_STATUS_10] > 0 || target->statuses[STAGE_ENTRY_STATUS_10] > 0) {
            window += 2 * FX32_ONE;
            early -= 2 * FX32_ONE;
        }
        if (IN_PRESS_WINDOW(action->flurryPressFrames[0]) || IN_PRESS_WINDOW(action->flurryPressFrames[1]) ||
            IN_PRESS_WINDOW(action->flurryPressFrames[2]) || IN_PRESS_WINDOW(action->flurryPressFrames[3]) ||
            IN_PRESS_WINDOW(action->flurryPressFrames[4]) || IN_PRESS_WINDOW(action->flurryPressFrames[5])) {
            ShowEntryPairPanel_020c4435(entry, &work->entries[entry->mainTarget]);
        } else if (IN_EARLY_WINDOW(action->flurryPressFrames[0]) || IN_EARLY_WINDOW(action->flurryPressFrames[1]) ||
                   IN_EARLY_WINDOW(action->flurryPressFrames[2]) || IN_EARLY_WINDOW(action->flurryPressFrames[3]) ||
                   IN_EARLY_WINDOW(action->flurryPressFrames[4]) || IN_EARLY_WINDOW(action->flurryPressFrames[5])) {
            CheckPairTimedPress_020c45ed(entry, &work->entries[entry->mainTarget]);
        }
    }
    switch (entry->stateStep) {
    case 0:
        entry->effects[0] = SpawnOnEntry(entry, 0x14, 0, FALSE);
        PlayStageSound_020bcf2d(0x1a0, 6, TRUE);
        ShowFieldMessageLine_02072ad1(0x11, GetHudLabelId_02072d45(0xef));
        gStageEntryRenderCapturePrefix_020cff28.flurryHit = 0;
        gStageEntryRenderCapturePrefix_020cff28.flurryRound = 0;
        gStageEntryRenderCapturePrefix_020cff28.castTimer = 0;
        entry->stateStep++;
    case 1:
        if (entry->effects[0]->flags & 4) {
            break;
        }
        entry->effects[0] = NULL;
        entry->effects[0] = SpawnOnEntry(entry, 0x16, 0, FALSE);
        PlayStageSound_020bcf2d(0x43, 2, TRUE);
        PlayStageSound_020bcf2d(0x1a0, 0x29, TRUE);
        entry->stateStep++;
    case 2: {
        void *dict;

        if (entry->effects[0]->flags & 4) {
            break;
        }
        dict = NULL;
        entry->effects[0] = NULL;
        entry->effects[0] = SpawnOnEntry(entry, 0x16, 1, TRUE);
        if (entry->slot.node.modelResource != NULL) {
            dict = (u8 *)entry->slot.node.modelResource + 0x40;
        }
        entry->effects[0]->variant = dict != NULL ? FindResourceIndexByName_0201aafc(dict, sOv041_Bip01_020cf710) : -1;
        entry->effects[0]->flags |= 0x10;
        entry->stateStep++;
    }
    case 3:
        entry->stateStep++;
        break;
    case 4:
        ChooseEntryMainTarget_020c3ae9(entry);
        if (entry->mainTarget == entry->index) {
            FinishEntryAction_020c55c1(entry);
            return;
        }
        entry->stateStep = FLURRY_RUN;
        again = TRUE;
        break;
    case FLURRY_RUN:
        SetSceneEntryAnimation_020c278d(entry, action->animation, 1, 0);
        frame = GetEntryAnimationFrame_020c2a2d(entry);
        entry->stateStep++;
    case FLURRY_RUN + 1: {
        VecFx32 start;
        VecFx32 end;

        if (frame < FRAME_TO_FX32(action->flurry[FLURRY_START_FRAME])) {
            break;
        }
        GetEntryMoveEnds_020c2e05(entry, &start, &end, TRUE);
        StartStageEntryMotion_020c3ef1(entry, &start, &end, FRAME_TO_FX32(action->effectLength), STAGE_MOTION_EASE_OUT);
        entry->stateStep++;
    }
    case FLURRY_RUN + 2:
        if (!StepEntryMotion_020c3fa1(entry, work->frameStep) || IsEntryFlag2Set_020c2a25(entry)) {
            break;
        }
        SetSceneEntryAnimation_020c278d(entry, action->flurry[FLURRY_ANIMATION], 0, 0);
        frame = GetEntryAnimationFrame_020c2a2d(entry);
        entry->stateStep++;
    case FLURRY_RUN + 3:
        if (frame < FRAME_TO_FX32(action->flurry[FLURRY_HIT_END])) {
            break;
        }
        entry->stateStep = FLURRY_HIT;
        again = TRUE;
        break;
    case FLURRY_HITS: {
        VecFx32 start;
        VecFx32 end;
        u8 animation = action->flurry[FLURRY_ANIMATION] + gStageEntryRenderCapturePrefix_020cff28.flurryHit;

        gStageEntryRenderCapturePrefix_020cff28.flurryHitEnd =
            FRAME_TO_FX32(action->flurry[FLURRY_HIT_END + gStageEntryRenderCapturePrefix_020cff28.flurryHit]);
        SetSceneEntryAnimation_020c278d(entry, animation, 0, 0);
        frame = GetEntryAnimationFrame_020c2a2d(entry);
        GetEntryMoveEnds_020c2e05(entry, &start, &end, TRUE);
        StartStageEntryMotion_020c3ef1(entry, &start, &end, gStageEntryRenderCapturePrefix_020cff28.flurryHitEnd, STAGE_MOTION_EASE_OUT);
        entry->stateStep++;
    }
    case FLURRY_HITS + 1:
        if (!StepEntryMotion_020c3fa1(entry, work->frameStep) || frame < gStageEntryRenderCapturePrefix_020cff28.flurryHitEnd) {
            break;
        }
        entry->stateStep = FLURRY_HIT;
        again = TRUE;
        break;
    case FLURRY_LAST_HITS:
        if (frame < gStageEntryRenderCapturePrefix_020cff28.flurryHitEnd) {
            break;
        }
        entry->stateStep = FLURRY_HIT;
        again = TRUE;
        break;
    case FLURRY_HIT:
        ComputeEntryHit_020c4a81(entry, &entry->hit);
        if (gStageEntryRenderCapturePrefix_020cff28.flurryHit == 5) {
            ForEachActionTarget_020c4895(entry, 0x1a0, 0xd);
        } else {
            ApplyActionToTargets_020c46a5(entry);
        }
        entry->stateStep++;
    case FLURRY_HIT + 1:
        if (IsStageEntryFrozen_020c2ad5(entry)) {
            break;
        }
        if (gStageEntryRenderCapturePrefix_020cff28.flurryHit == 3 || gStageEntryRenderCapturePrefix_020cff28.flurryHit == 4) {
            entry->stateStep = FLURRY_LAST_HITS;
            gStageEntryRenderCapturePrefix_020cff28.flurryHit++;
            UpdateFlurryHitEnd(action);
            break;
        }
        entry->stateStep++;
    case FLURRY_HIT + 2:
        if (IsEntryFlag2Set_020c2a25(entry)) {
            break;
        }
        gStageEntryRenderCapturePrefix_020cff28.flurryHit++;

        hit = *(volatile u8 *)&gStageEntryRenderCapturePrefix_020cff28.flurryHit;
        if (hit == 3 || hit == 6) {
            gStageEntryRenderCapturePrefix_020cff28.flurryRound++;
        }
        SelectNextFlurryStep(&again, &gStageEntryRenderCapturePrefix_020cff28);
        entry->stateStep = again;
        again = TRUE;
        break;
    case FLURRY_RETURN: {
        VecFx32 backStart;
        VecFx32 backEnd;

        SetSceneEntryAnimation_020c278d(entry, action->flurry[FLURRY_RECOVER_ANIMATION], 0, 0);
        GetEntryAnimationFrame_020c2a2d(entry);
        GetEntryMoveEnds_020c2e05(entry, &backStart, &backEnd, FALSE);
        StartStageEntryMotion_020c3ef1(entry, &backStart, &backEnd, FRAME_TO_FX32(action->flurry[FLURRY_RETURN_LENGTH]),
                              STAGE_MOTION_EASE_OUT);
        entry->stateStep++;
    }
    case FLURRY_RETURN + 1:
        if (!StepEntryMotion_020c3fa1(entry, work->frameStep)) {
            break;
        }
        entry->effects[0]->flags &= (u8)~0x10;
        ReleaseStageItem_020bd37d(entry->effects[0]);
        entry->stateStep++;
    case FLURRY_RETURN + 2:
        if (IsEntryFlag2Set_020c2a25(entry)) {
            break;
        }
        entry->stateStep++;
    case FLURRY_RETURN + 3:
        FinishEntryAction_020c55c1(entry);
        break;
    }
    if (again) {
        gStageEntryRenderCapturePrefix_020cff28.castTimer -= FX32_ONE;
        EntryActionFlurry_020c946c(entryIndex);
    }
}
