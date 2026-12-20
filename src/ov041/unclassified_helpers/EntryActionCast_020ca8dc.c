typedef unsigned char u8;

typedef unsigned short u16;

typedef unsigned int u32;

typedef signed char s8;

typedef short s16;

typedef int BOOL;

typedef int fx32;

#define NULL ((void *)0)
#define TRUE 1
#define FALSE 0
#define FX32_SHIFT 12
#define FX32_ONE 0x1000

typedef struct VecFx32 {
    fx32 x;
    fx32 y;
    fx32 z;
} VecFx32;

typedef struct MtxFx43 {
    fx32 _00, _01, _02;
    fx32 _10, _11, _12;
    fx32 _20, _21, _22;
    fx32 _30, _31, _32;
} MtxFx43;

typedef union MtxFx33 {
    struct {
        fx32 _00, _01, _02;
        fx32 _10, _11, _12;
        fx32 _20, _21, _22;
    };
    fx32 m[3][3];
    fx32 a[9];
} MtxFx33;

typedef float f32;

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

#define STAGE_MODEL_USE_YAW 0x20
#define STAGE_MOTION_EASE_OUT 1
#define STAGE_MOTION_STEADY 2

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

#define STAGE_ENTRY_OUT 6
#define STAGE_ENTRY_SHOW_HP 8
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
extern void GetPositionAboveGround_020c2ae0(VecFx32 *position, StageEntry *entry);

void DrawStageEntryModels(StageEntrySlot *slot, BOOL drawShadow);

#define FRAME_TO_FX32(x) ((fx32)((x) > 0 ? (f32)((x) << FX32_SHIFT) + 0.5f : (f32)((x) << FX32_SHIFT) - 0.5f))
#define YAW_TURNED 0x3ffc
#define CAST_FROM_ABOVE 0
#define CAST_STRIKE 1
#define CAST_AROUND_CASTER 2
#define CAST_VOLLEY 3
#define CAST_SWEEP 4
#define CAST_STATE_FROM_ABOVE 10
#define CAST_STATE_STRIKE 20
#define CAST_STATE_AROUND_CASTER 30
#define CAST_STATE_VOLLEY 40
#define CAST_STATE_SWEEP 50
#define CAST_STATE_HIT 100
#define CAST_STATE_END 102
#define PRESS_SPAN (4 * FX32_ONE)
#define VOLLEY_INTERVAL(action, first) (((action)->returnFrame - (first)) / (gStageEntryRenderCapturePrefix_020cff28.castCount + 1))

extern StageEntryAction *GetEntryAction_020c3074(StageEntry *entry);
extern int GetEntryAnimationFrame_020c2a2c(StageEntry *entry);
extern void ShowEntryPairPanel_020c4434(StageEntry *entry, StageEntry *target);
extern void CheckPairTimedPress_020c45ec(StageEntry *entry, StageEntry *target);
extern void HandleTimedPressWindow_020c433c(StageEntry *entry, int animation, fx32 hitFrame);
extern int NextSharedRandom16Scaled_0202a9d0(unsigned int range);
extern void ChooseEntryMainTarget_020c3ae8(StageEntry *entry);
extern void FinishEntryAction_020c55c0(StageEntry *entry);
extern void ClearEntryActionState_020c54b8(StageEntry *entry);
extern void SetSceneEntryAnimation_020c278c(StageEntry *entry, int animation, int blend, int reset);
extern void PlayEntryActionSound_020c345c(StageEntry *entry, fx32 frame);
extern void GetEntryPosition_020c2b14(VecFx32 *position, StageEntry *entry);
extern void GetEntryOverheadPosition_020c2b28(VecFx32 *out, StageEntry *entry);
extern void GetPositionAboveGround_020c2ae0(VecFx32 *position, StageEntry *entry);
extern void GetStageGridPosition_020c2b5c(VecFx32 *position, int row, int column);
extern StageResourceItem *SpawnStageItem_020bd040(StageEntry *owner, int category, u8 index, u8 animation,
                                         const VecFx32 *position, BOOL persistent);
extern const fx32 gStageTurnEffectHeights_020cf730[];
extern void MI_Copy48B_01ff87e0(const void *src, void *dest);
extern void PlayStageSound_020bcf2c(int seqArcNo, int index, BOOL checked);
extern void SpawnPanelDriftPreset_020d05c0(int preset);
extern int Anim_GetFrame_0202f4a0(void *anim, int track);
extern void StartStageMotion_020c3f18(VecFx32 *position, StageMotion *motion, const VecFx32 *start, const VecFx32 *end,
                             fx32 duration, int profile);
extern BOOL StepStageMotion_020c3fb8(VecFx32 *position, StageMotion *motion, fx32 step);
extern void StartStageEntryMotion_020c3ef0(StageEntry *entry, const VecFx32 *start, const VecFx32 *end, fx32 duration,
                                  int profile);
extern BOOL StepEntryMotion_020c3fa0(StageEntry *entry, fx32 step);
extern void GetEntryMoveEnds_020c2e04(StageEntry *entry, VecFx32 *start, VecFx32 *end, BOOL toTarget);
extern void ReleaseStageItem_020bd37c(StageResourceItem *item);
extern void ComputeEntryHit_020c4a80(StageEntry *entry, StageEntryHit *hit);
extern void ApplyActionToTargets_020c46a4(StageEntry *entry);
extern BOOL IsStageEntryFrozen_020c2ad4(StageEntry *entry);
extern u32 IsEntryFlag2Set_020c2a24(StageEntry *entry);
extern BOOL MatchesEitherSlotId_020c2a04(StageEntry *entry, int animation);

#define SetPanelState SetPanelState_020d0278

extern void SetPanelState(int state, fx32 duration);

static inline void TurnItemModel(StageItemModel *model, u16 yaw)
{
    model->yaw = yaw;
    model->flags |= STAGE_MODEL_USE_YAW;
}

void EntryActionCast_020ca8dc(u8 entryIndex)
{
    StageWork *work;
    StageEntry *entry;
    int i;
    StageEntryAction *action;
    int frame;
    BOOL again;
    BOOL waiting;
    VecFx32 riseStart[1];
    VecFx32 riseEnd;
    VecFx32 aboveMark;
    VecFx32 aboveShotStart;
    VecFx32 aboveShotEnd;
    VecFx32 strikeMark;
    VecFx32 strikeShotStart;
    VecFx32 strikeShotEnd;
    VecFx32 volleyStart;
    VecFx32 volleyEnd;
    VecFx32 dropStart;
    VecFx32 dropEnd;
    VecFx32 sweepMark;
    VecFx32 returnStart;
    VecFx32 returnEnd;

    work = gMovieContextState_020bc4e0->stageWork;
    entry = &work->entries[entryIndex];
    action = GetEntryAction_020c3074(entry);
    again = FALSE;
    waiting = FALSE;
    frame = GetEntryAnimationFrame_020c2a2c(entry);
    for (i = 0; i < entry->targetCount; i++) {
        StageEntry *target = &work->entries[entry->targets[i]];
        fx32 hitFrame = FRAME_TO_FX32(action->effectLength);
        fx32 window = FRAME_TO_FX32(action->pressWindow);
        fx32 early = PRESS_SPAN;
        fx32 lead = FRAME_TO_FX32(action->returnFrame + 1);
        fx32 start;
        fx32 end;

        if (entry->statuses[STAGE_ENTRY_STATUS_10] > 0 || target->statuses[STAGE_ENTRY_STATUS_10] > 0) {
            window += PRESS_SPAN / 2;
            early -= PRESS_SPAN / 2;
        }
        switch (action->castStyle) {
        case CAST_FROM_ABOVE:
            if (entry->stateStep >= CAST_STATE_FROM_ABOVE && entry->stateStep < CAST_STATE_STRIKE) {
                gStageEntryRenderCapturePrefix_020cff28.castTimer += PRESS_SPAN / 4;
                end = hitFrame + lead;
                start = end - window;
                if (start <= gStageEntryRenderCapturePrefix_020cff28.castTimer && gStageEntryRenderCapturePrefix_020cff28.castTimer < end) {
                    ShowEntryPairPanel_020c4434(entry, &work->entries[entry->mainTarget]);
                } else if (end - window - early < gStageEntryRenderCapturePrefix_020cff28.castTimer &&
                           gStageEntryRenderCapturePrefix_020cff28.castTimer < end - window) {
                    CheckPairTimedPress_020c45ec(entry, &work->entries[entry->mainTarget]);
                }
            } else {
                gStageEntryRenderCapturePrefix_020cff28.castTimer = 0;
            }
            break;
        case CAST_STRIKE:
            if (entry->stateStep >= CAST_STATE_STRIKE && entry->stateStep < CAST_STATE_AROUND_CASTER) {
                gStageEntryRenderCapturePrefix_020cff28.castTimer += PRESS_SPAN / 4;
                start = hitFrame - window;
                if (start <= gStageEntryRenderCapturePrefix_020cff28.castTimer && gStageEntryRenderCapturePrefix_020cff28.castTimer < hitFrame) {
                    ShowEntryPairPanel_020c4434(entry, &work->entries[entry->mainTarget]);
                } else if (start - early < gStageEntryRenderCapturePrefix_020cff28.castTimer && gStageEntryRenderCapturePrefix_020cff28.castTimer < start) {
                    CheckPairTimedPress_020c45ec(entry, &work->entries[entry->mainTarget]);
                }
            } else {
                gStageEntryRenderCapturePrefix_020cff28.castTimer = 0;
            }
            break;
        case CAST_AROUND_CASTER:
            HandleTimedPressWindow_020c433c(entry, action->animation, FRAME_TO_FX32(action->effectLength));
            break;
        case CAST_VOLLEY:
            if (entry->stateStep >= CAST_STATE_VOLLEY + 5 && entry->stateStep < CAST_STATE_SWEEP) {
                gStageEntryRenderCapturePrefix_020cff28.castTimer += PRESS_SPAN / 4;
                start = hitFrame - window - lead;
                if (start <= gStageEntryRenderCapturePrefix_020cff28.castTimer && gStageEntryRenderCapturePrefix_020cff28.castTimer < hitFrame - lead) {
                    ShowEntryPairPanel_020c4434(entry, &work->entries[entry->mainTarget]);
                } else if (start - early < gStageEntryRenderCapturePrefix_020cff28.castTimer && gStageEntryRenderCapturePrefix_020cff28.castTimer < start) {
                    CheckPairTimedPress_020c45ec(entry, &work->entries[entry->mainTarget]);
                }
            } else {
                gStageEntryRenderCapturePrefix_020cff28.castTimer = 0;
            }
            break;
        case CAST_SWEEP:
            if (entry->stateStep >= CAST_STATE_SWEEP + 1 && entry->stateStep < CAST_STATE_SWEEP + 10) {
                gStageEntryRenderCapturePrefix_020cff28.castTimer += PRESS_SPAN / 4;
                end = hitFrame + lead;
                start = end - window;
                if (start <= gStageEntryRenderCapturePrefix_020cff28.castTimer && gStageEntryRenderCapturePrefix_020cff28.castTimer < end) {
                    ShowEntryPairPanel_020c4434(entry, &work->entries[entry->mainTarget]);
                } else if (start - early < gStageEntryRenderCapturePrefix_020cff28.castTimer && gStageEntryRenderCapturePrefix_020cff28.castTimer < start) {
                    CheckPairTimedPress_020c45ec(entry, &work->entries[entry->mainTarget]);
                }
            } else {
                gStageEntryRenderCapturePrefix_020cff28.castTimer = 0;
            }
            break;
        }
    }
    switch (entry->stateStep) {
    case 0:
        gStageEntryRenderCapturePrefix_020cff28.castsDone = 0;
        gStageEntryRenderCapturePrefix_020cff28.castCount =
            action->minRepeats + NextSharedRandom16Scaled_0202a9d0((u16)((action->maxRepeats - action->minRepeats + 1) * 1000)) / 1000 - 1;
        if (action->minRepeats == action->maxRepeats) {
            gStageEntryRenderCapturePrefix_020cff28.castCount = action->minRepeats - 1;
        }
        gStageEntryRenderCapturePrefix_020cff28.castDelay = 0;
        gStageEntryRenderCapturePrefix_020cff28.sweepStage = 0;
        entry->stateStep++;
    case 1:
        switch (action->castStyle) {
        case CAST_FROM_ABOVE:
        case CAST_STRIKE:
        case CAST_VOLLEY:
        case CAST_SWEEP:
            break;
        default:
            ChooseEntryMainTarget_020c3ae8(entry);
            if (entry->mainTarget == entry->index) {
                FinishEntryAction_020c55c0(entry);
                return;
            }
            break;
        }
        SetSceneEntryAnimation_020c278c(entry, action->animation, 1, 1);
        frame = GetEntryAnimationFrame_020c2a2c(entry);
        PlayEntryActionSound_020c345c(entry, frame);
        if (action->castStyle == CAST_SWEEP) {
            VecFx32 position;

            GetPositionAboveGround_020c2ae0(&position, entry);
            riseStart[0] = position;
            riseEnd = riseStart[0];
            riseEnd.x += FX32_ONE;
            StartStageEntryMotion_020c3ef0(entry, riseStart, &riseEnd, 5 * FX32_ONE, STAGE_MOTION_STEADY);
        }
        entry->stateStep++;
    case 2:
        if (action->castStyle == CAST_SWEEP) {
            StepEntryMotion_020c3fa0(entry, work->frameStep);
        }
        if (frame < FRAME_TO_FX32(action->castFrame)) {
            break;
        }
        {
            VecFx32 position;
            StageResourceItem *item;

            GetEntryPosition_020c2b14(&position, entry);
            item = SpawnStageItem_020bd040(entry, action->effectCategory, action->effectIndex, action->effectAnimation,
                                  &position, FALSE);
            if (item != NULL) {
                MI_Copy48B_01ff87e0(&entry->slot.node.rotation, &item->model.rotation);
            }
        }
        if (action->castStyle == CAST_SWEEP) {
            PlayStageSound_020bcf2c(action->soundSeqArc, action->soundIndex, TRUE);
            SpawnPanelDriftPreset_020d05c0(0);
        }
        entry->stateStep++;
    case 3:
        switch (action->castStyle) {
        case CAST_FROM_ABOVE:
            entry->stateStep = CAST_STATE_FROM_ABOVE;
            break;
        case CAST_STRIKE:
            entry->stateStep = CAST_STATE_STRIKE;
            break;
        case CAST_AROUND_CASTER:
            entry->stateStep = CAST_STATE_AROUND_CASTER;
            break;
        case CAST_VOLLEY:
            entry->stateStep = CAST_STATE_VOLLEY;
            break;
        case CAST_SWEEP:
            entry->stateStep = CAST_STATE_SWEEP;
            break;
        }
        again = TRUE;
        break;
    case CAST_STATE_FROM_ABOVE:
        ChooseEntryMainTarget_020c3ae8(entry);
        if (entry->mainTarget == entry->index) {
            entry->stateStep = CAST_STATE_END;
            return;
        }
        entry->stateStep++;
    case CAST_STATE_FROM_ABOVE + 1: {
        VecFx32 overhead;
        VecFx32 grid;

        if (gStageEntryRenderCapturePrefix_020cff28.castDelay < FRAME_TO_FX32(action->returnFrame)) {
            gStageEntryRenderCapturePrefix_020cff28.castDelay += FX32_ONE;
            break;
        }
        GetEntryOverheadPosition_020c2b28(&overhead, &work->entries[entry->mainTarget]);
        aboveMark = overhead;
        GetStageGridPosition_020c2b5c(&grid, (u8)work->entries[entry->mainTarget].row, (u8)work->entries[entry->mainTarget].column);
        aboveMark.x = grid.x;
        entry->effects[0] =
            SpawnStageItem_020bd040(entry, action->castEffectCategory, action->castEffectIndex, action->castEffectAnimation,
                           &aboveMark, FALSE);
        if (entry->effects[0] != NULL) {
            aboveMark.x -= 8 * FX32_ONE;
            entry->effects[0]->model.position = aboveMark;
        }
        PlayStageSound_020bcf2c(action->soundSeqArc, action->soundIndex, TRUE);
        entry->stateStep++;
    }
    case CAST_STATE_FROM_ABOVE + 2: {
        VecFx32 overhead;
        VecFx32 grid;

        if (Anim_GetFrame_0202f4a0(&entry->effects[0]->model, 0) < FRAME_TO_FX32(action->effectFrame)) {
            break;
        }
        entry->effects[1] = SpawnStageItem_020bd040(entry, action->shotCategory, action->shotIndex, action->shotAnimation,
                                           &entry->effects[0]->model.position, TRUE);
        TurnItemModel(&entry->effects[1]->model, YAW_TURNED);
        aboveShotStart = entry->effects[0]->model.position;
        GetEntryOverheadPosition_020c2b28(&overhead, &work->entries[entry->mainTarget]);
        aboveShotEnd = overhead;
        GetStageGridPosition_020c2b5c(&grid, (u8)work->entries[entry->mainTarget].row, (u8)work->entries[entry->mainTarget].column);
        aboveShotEnd.x = grid.x;
        StartStageMotion_020c3f18(&entry->effects[1]->model.position, &entry->effects[1]->model.motion, &aboveShotStart,
                         &aboveShotEnd,
                         FRAME_TO_FX32(action->effectLength) - FRAME_TO_FX32(action->effectFrame),
                         STAGE_MOTION_STEADY);
        entry->effects[0] = NULL;
        entry->stateStep++;
    }
    case CAST_STATE_FROM_ABOVE + 3:
        if (!StepStageMotion_020c3fb8(&entry->effects[1]->model.position, &entry->effects[1]->model.motion, work->frameStep)) {
            break;
        }
        ReleaseStageItem_020bd37c(entry->effects[1]);
        entry->stateStep = CAST_STATE_HIT;
        again = TRUE;
        break;
    case CAST_STATE_STRIKE:
        ClearEntryActionState_020c54b8(entry);
        ChooseEntryMainTarget_020c3ae8(entry);
        if (entry->mainTarget == entry->index) {
            entry->stateStep = CAST_STATE_END;
            return;
        }
        {
            VecFx32 overhead;
            VecFx32 grid;

            GetEntryOverheadPosition_020c2b28(&overhead, &work->entries[entry->mainTarget]);
            strikeMark = overhead;
            GetStageGridPosition_020c2b5c(&grid, (u8)work->entries[entry->mainTarget].row, (u8)work->entries[entry->mainTarget].column);
            strikeMark.x = grid.x;
            entry->effects[0] =
                SpawnStageItem_020bd040(entry, action->castEffectCategory, action->castEffectIndex, action->castEffectAnimation,
                               &strikeMark, FALSE);
            if (entry->effects[0] != NULL) {
                strikeMark.y += 8 * FX32_ONE;
                entry->effects[0]->model.position = strikeMark;
            }
        }
        PlayStageSound_020bcf2c(action->soundSeqArc, action->soundIndex, TRUE);
        entry->stateStep++;
    case CAST_STATE_STRIKE + 1: {
        VecFx32 overhead;
        VecFx32 grid;

        if (Anim_GetFrame_0202f4a0(&entry->effects[0]->model, 0) < FRAME_TO_FX32(action->effectFrame)) {
            break;
        }
        entry->effects[1] = SpawnStageItem_020bd040(entry, action->shotCategory, action->shotIndex, action->shotAnimation,
                                           &entry->effects[0]->model.position, TRUE);
        strikeShotStart = entry->effects[0]->model.position;
        GetEntryOverheadPosition_020c2b28(&overhead, &work->entries[entry->mainTarget]);
        strikeShotEnd = overhead;
        GetStageGridPosition_020c2b5c(&grid, (u8)work->entries[entry->mainTarget].row, (u8)work->entries[entry->mainTarget].column);
        strikeShotEnd.x = grid.x;
        StartStageMotion_020c3f18(&entry->effects[1]->model.position, &entry->effects[1]->model.motion, &strikeShotStart,
                         &strikeShotEnd,
                         FRAME_TO_FX32(action->effectLength) - FRAME_TO_FX32(action->effectFrame),
                         STAGE_MOTION_STEADY);
        entry->effects[0] = NULL;
        entry->stateStep++;
    }
    case CAST_STATE_STRIKE + 2:
        if (!StepStageMotion_020c3fb8(&entry->effects[1]->model.position, &entry->effects[1]->model.motion, work->frameStep)) {
            break;
        }
        SpawnStageItem_020bd040(entry, action->shotCategory, (u8)(action->shotIndex + 1), action->shotAnimation,
                       &entry->effects[1]->model.position, FALSE);
        ReleaseStageItem_020bd37c(entry->effects[1]);
        entry->stateStep = CAST_STATE_HIT;
        again = TRUE;
        break;
    case CAST_STATE_AROUND_CASTER:
        ChooseEntryMainTarget_020c3ae8(entry);
        if (entry->mainTarget == entry->index) {
            FinishEntryAction_020c55c0(entry);
            return;
        }
        {
            VecFx32 position;

            GetPositionAboveGround_020c2ae0(&position, entry);
            entry->effects[0] =
                SpawnStageItem_020bd040(entry, action->castEffectCategory, action->castEffectIndex, action->castEffectAnimation,
                               &position, FALSE);
            if (entry->effects[0] != NULL) {
                MI_Copy48B_01ff87e0(&entry->slot.node.rotation, &entry->effects[0]->model.rotation);
            }
        }
        entry->stateStep++;
    case CAST_STATE_AROUND_CASTER + 1:
        PlayEntryActionSound_020c345c(entry, frame);
        if (frame < FRAME_TO_FX32(action->effectLength)) {
            break;
        }
        entry->stateStep = CAST_STATE_HIT;
        again = TRUE;
        break;
    case CAST_STATE_VOLLEY:
        if (frame < FRAME_TO_FX32(action->effectFrame)) {
            break;
        }
        entry->stateStep++;
    case CAST_STATE_VOLLEY + 1: {
        u8 first = action->effectFrame;

        if ((frame - FRAME_TO_FX32(first)) >> FX32_SHIFT != 0) {
            int elapsed = frame - FRAME_TO_FX32(first);

            if ((elapsed >> FX32_SHIFT) % VOLLEY_INTERVAL(action, first) == 0) {

                int offset = (((frame - FRAME_TO_FX32(first)) >> FX32_SHIFT) / VOLLEY_INTERVAL(action, first) - 1) *
                             sizeof(StageResourceItem *);
                StageResourceItem **slot = (StageResourceItem **)((u8 *)entry->effects + offset);
                VecFx32 position;
                VecFx32 casterPosition;
                VecFx32 grid;

                GetEntryPosition_020c2b14(&position, entry);
                *slot = SpawnStageItem_020bd040(entry, action->shotCategory, action->shotIndex, action->shotAnimation, &position,
                                       FALSE);
                GetEntryPosition_020c2b14(&casterPosition, entry);
                volleyStart = casterPosition;
                GetStageGridPosition_020c2b5c(&grid, (u8)2, (u8)1);
                volleyEnd = grid;
                volleyEnd.y = 16 * FX32_ONE;
                volleyStart.y += 0x22 << 10;
                volleyStart.z += FX32_ONE;
                StartStageMotion_020c3f18(&(*slot)->model.position, &(*slot)->model.motion, &volleyStart, &volleyEnd,
                                 FRAME_TO_FX32(action->effectLength) - FRAME_TO_FX32(action->effectFrame),
                                 STAGE_MOTION_STEADY);
            }
        }
        for (i = 0; i < 5; i++) {
            if (entry->effects[i] != NULL) {
                StepStageMotion_020c3fb8(&entry->effects[i]->model.position, &entry->effects[i]->model.motion,
                                work->frameStep);
            }
        }
        if (frame < FRAME_TO_FX32(action->returnFrame)) {
            break;
        }
        entry->stateStep++;
    }
    case CAST_STATE_VOLLEY + 2: {
        BOOL moving = FALSE;

        for (i = 0; i < 5; i++) {
            if (entry->effects[i] != NULL &&
                !StepStageMotion_020c3fb8(&entry->effects[i]->model.position, &entry->effects[i]->model.motion,
                                 work->frameStep)) {
                moving = TRUE;
            }
        }
        if (moving) {
            break;
        }
        for (i = 0; i < 5; i++) {
            ReleaseStageItem_020bd37c(entry->effects[i]);
            entry->effects[i] = NULL;
        }
        gStageEntryRenderCapturePrefix_020cff28.castWait = action->volleyPause;
        entry->stateStep++;
        break;
    }
    case CAST_STATE_VOLLEY + 3:
        if (gStageEntryRenderCapturePrefix_020cff28.castWait > 0) {
            gStageEntryRenderCapturePrefix_020cff28.castWait--;
            break;
        }
        gStageEntryRenderCapturePrefix_020cff28.castWait = action->dropPause;
        entry->stateStep++;
    case CAST_STATE_VOLLEY + 4:
        if (gStageEntryRenderCapturePrefix_020cff28.castWait > 0) {
            gStageEntryRenderCapturePrefix_020cff28.castWait--;
            break;
        }
        ClearEntryActionState_020c54b8(entry);
        entry->stateStep++;
    case CAST_STATE_VOLLEY + 5: {
        VecFx32 overhead;
        VecFx32 position;
        VecFx32 position2;
        VecFx32 grid;

        ChooseEntryMainTarget_020c3ae8(entry);
        if (entry->mainTarget == entry->index) {
            entry->stateStep = CAST_STATE_END;
            return;
        }
        GetEntryOverheadPosition_020c2b28(&overhead, &work->entries[entry->mainTarget]);
        entry->effects[0] =
            SpawnStageItem_020bd040(entry, action->shotCategory, action->shotIndex, action->shotAnimation, &overhead, TRUE);
        GetEntryOverheadPosition_020c2b28(&position, &work->entries[entry->mainTarget]);
        dropStart = position;
        GetEntryOverheadPosition_020c2b28(&position2, &work->entries[entry->mainTarget]);
        dropEnd = position2;
        dropStart.y += 12 * FX32_ONE;
        GetStageGridPosition_020c2b5c(&grid, (u8)work->entries[entry->mainTarget].row, (u8)work->entries[entry->mainTarget].column);
        dropEnd.x = grid.x;
        StartStageMotion_020c3f18(&entry->effects[0]->model.position, &entry->effects[0]->model.motion, &dropStart, &dropEnd,
                         FRAME_TO_FX32(action->effectLength) - FRAME_TO_FX32(action->returnFrame),
                         STAGE_MOTION_STEADY);
        entry->stateStep++;
    }
    case CAST_STATE_VOLLEY + 6:
        if (!StepStageMotion_020c3fb8(&entry->effects[0]->model.position, &entry->effects[0]->model.motion, work->frameStep)) {
            break;
        }
        ReleaseStageItem_020bd37c(entry->effects[0]);
        entry->effects[0] = NULL;
        again = TRUE;
        SpawnPanelDriftPreset_020d05c0(1);
        entry->stateStep = CAST_STATE_HIT;
        break;
    case CAST_STATE_SWEEP:
        if (MatchesEitherSlotId_020c2a04(entry, action->animation) && IsEntryFlag2Set_020c2a24(entry)) {
            break;
        }
        entry->stateStep++;
    case CAST_STATE_SWEEP + 1: {
        BOOL done = FALSE;

        switch (gStageEntryRenderCapturePrefix_020cff28.sweepStage) {
        case 0:
            if ((work->flags & 0x800) && work->entries[1].state != STAGE_ENTRY_OUT) {
                entry->targetCount = 1;
                entry->mainTarget = 1;
                entry->targets[0] = 1;
                gStageEntryRenderCapturePrefix_020cff28.sweepStage = 1;
                break;
            }
        case 1:
            if (work->entries[0].state != STAGE_ENTRY_OUT) {
                entry->targetCount = 1;
                entry->mainTarget = 0;
                entry->targets[0] = 0;
                gStageEntryRenderCapturePrefix_020cff28.sweepStage = 2;
                break;
            }
        case 2:
            if ((work->flags & 0x400) && work->entries[2].state != STAGE_ENTRY_OUT) {
                entry->targetCount = 1;
                entry->mainTarget = 2;
                entry->targets[0] = 2;
                break;
            }
            gStageEntryRenderCapturePrefix_020cff28.castWait = 20;
            entry->stateStep = CAST_STATE_END;
            done = TRUE;
            break;
        }
        if (done) {
            break;
        }
        for (i = 0; i < entry->targetCount; i++) {
            work->entries[entry->targets[i]].flags |= STAGE_ENTRY_SHOW_HP;
        }
        {
            VecFx32 ground;

            GetPositionAboveGround_020c2ae0(&ground, &work->entries[entry->mainTarget]);
            sweepMark = ground;
            sweepMark.y = gStageTurnEffectHeights_020cf730[work->shadowHeightIndex];
            entry->effects[0] =
                SpawnStageItem_020bd040(entry, action->castEffectCategory, action->castEffectIndex, action->castEffectAnimation,
                               &sweepMark, FALSE);
        }
        entry->stateStep++;
    }
    case CAST_STATE_SWEEP + 2:
        if (entry->effects[0] != NULL &&
            Anim_GetFrame_0202f4a0(&entry->effects[0]->model, 0) < FRAME_TO_FX32(action->effectFrame)) {
            break;
        }
        {
            VecFx32 ground;

            GetPositionAboveGround_020c2ae0(&ground, &work->entries[entry->mainTarget]);
            entry->effects[1] =
                SpawnStageItem_020bd040(entry, action->shotCategory, action->shotIndex, action->shotAnimation, &ground, FALSE);
        }
        SpawnPanelDriftPreset_020d05c0(1);
        entry->stateStep++;
    case CAST_STATE_SWEEP + 3:
        if (entry->effects[1] != NULL &&
            Anim_GetFrame_0202f4a0(&entry->effects[1]->model, 0) < FRAME_TO_FX32(action->effectLength)) {
            break;
        }
        entry->stateStep = CAST_STATE_HIT;
        again = TRUE;
        break;
    case CAST_STATE_HIT:
        ComputeEntryHit_020c4a80(entry, &entry->hit);
        ApplyActionToTargets_020c46a4(entry);
        entry->stateStep++;
    case CAST_STATE_HIT + 1:
        if (IsStageEntryFrozen_020c2ad4(entry)) {
            break;
        }
        if (action->castStyle == CAST_SWEEP && entry->effects[1] != NULL &&
            Anim_GetFrame_0202f4a0(&entry->effects[1]->model, 0) < FRAME_TO_FX32(action->returnFrame)) {
            break;
        }
        switch (action->castStyle) {
        case CAST_FROM_ABOVE:
            if (gStageEntryRenderCapturePrefix_020cff28.castsDone < gStageEntryRenderCapturePrefix_020cff28.castCount) {
                ClearEntryActionState_020c54b8(entry);
                gStageEntryRenderCapturePrefix_020cff28.castsDone++;
                entry->stateStep = CAST_STATE_FROM_ABOVE;
                again = TRUE;
                gStageEntryRenderCapturePrefix_020cff28.castDelay = 0;
                gStageEntryRenderCapturePrefix_020cff28.castTimer = 0;
            }
            break;
        case CAST_STRIKE:
            if (gStageEntryRenderCapturePrefix_020cff28.castsDone < gStageEntryRenderCapturePrefix_020cff28.castCount) {
                gStageEntryRenderCapturePrefix_020cff28.castWait = 5;
                gStageEntryRenderCapturePrefix_020cff28.castsDone++;
                entry->stateStep = CAST_STATE_STRIKE;
                again = TRUE;
                waiting = TRUE;
            }
            break;
        case CAST_VOLLEY:
            if (gStageEntryRenderCapturePrefix_020cff28.castsDone < gStageEntryRenderCapturePrefix_020cff28.castCount) {
                gStageEntryRenderCapturePrefix_020cff28.castsDone++;
                entry->stateStep = CAST_STATE_VOLLEY + 3;
                again = TRUE;
            }
            break;
        case CAST_SWEEP:
            if (gStageEntryRenderCapturePrefix_020cff28.castsDone < gStageEntryRenderCapturePrefix_020cff28.castCount) {
                ClearEntryActionState_020c54b8(entry);
                gStageEntryRenderCapturePrefix_020cff28.castsDone++;
                entry->stateStep = CAST_STATE_SWEEP + 1;
                again = TRUE;
                gStageEntryRenderCapturePrefix_020cff28.castDelay = 0;
            }
            break;
        }
        if (waiting || again) {
            break;
        }
        entry->stateStep++;
        switch (action->castStyle) {
        case CAST_FROM_ABOVE:
            gStageEntryRenderCapturePrefix_020cff28.castWait = 20;
            break;
        case CAST_STRIKE:
            gStageEntryRenderCapturePrefix_020cff28.castWait = 20;
            break;
        case CAST_AROUND_CASTER:
            gStageEntryRenderCapturePrefix_020cff28.castWait = 0;
            break;
        case CAST_VOLLEY:
            gStageEntryRenderCapturePrefix_020cff28.castWait = 20;
            break;
        }
    case CAST_STATE_END:
        if (MatchesEitherSlotId_020c2a04(entry, action->animation) && IsEntryFlag2Set_020c2a24(entry)) {
            break;
        }
        if (gStageEntryRenderCapturePrefix_020cff28.castWait > 0) {
            gStageEntryRenderCapturePrefix_020cff28.castWait--;
            break;
        }
        FinishEntryAction_020c55c0(entry);
        break;
    }
    switch (action->castStyle) {
    case CAST_FROM_ABOVE:
        break;
    case CAST_STRIKE:
        if (MatchesEitherSlotId_020c2a04(entry, action->animation)) {
            if (frame >= 10 * FX32_ONE && frame < 11 * FX32_ONE) {
                SetPanelState(5, 10 * FX32_ONE);
            }
            if (frame >= 50 * FX32_ONE && frame < 51 * FX32_ONE) {
                SetPanelState(work->panelState, 10 * FX32_ONE);
            }
        }
        break;
    case CAST_AROUND_CASTER:
        break;
    case CAST_VOLLEY:
        if (MatchesEitherSlotId_020c2a04(entry, action->animation)) {
            if (frame >= 23 * FX32_ONE && frame < 24 * FX32_ONE) {
                SetPanelState(4, 10 * FX32_ONE);
            }
            if (frame >= 50 * FX32_ONE && frame < 51 * FX32_ONE) {
                SetPanelState(work->panelState, 10 * FX32_ONE);
            }
        }
        break;
    case CAST_SWEEP:
        break;
    }
    if (MatchesEitherSlotId_020c2a04(entry, action->animation)) {
        if (IsEntryFlag2Set_020c2a24(entry)) {
            if (action->castStyle == CAST_SWEEP) {
                if (frame >= 34 * FX32_ONE && frame < 35 * FX32_ONE) {
                    GetEntryMoveEnds_020c2e04(entry, &returnStart, &returnEnd, FALSE);
                    StartStageEntryMotion_020c3ef0(entry, &returnStart, &returnEnd, 5 * FX32_ONE, STAGE_MOTION_EASE_OUT);
                }
                if (frame >= 34 * FX32_ONE) {
                    StepEntryMotion_020c3fa0(entry, work->frameStep);
                }
            }
        } else {
            SetSceneEntryAnimation_020c278c(entry, entry->idleAnimation, 1, 0);
        }
    }
    if (action->castStyle == CAST_SWEEP && MatchesEitherSlotId_020c2a04(entry, action->animation) && frame >= 0 &&
        frame < FX32_ONE) {
        PlayStageSound_020bcf2c(0x44, 3, TRUE);
    }
    if (again) {
        EntryActionCast_020ca8dc(entryIndex);
    }
}
