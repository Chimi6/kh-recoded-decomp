#include "nitro/types.h"
#include "nitro/fx.h"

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

#define STAGE_WORK_PANEL_MOVING 0x4000000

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
#define STAGE_ENTRY_ENEMY 1
#define STAGE_ENTRY_PRESSED_ATTACK 0x80
#define STAGE_ENTRY_COMBO_FINISHED 0x100
#define STAGE_ENTRY_PRESS_PANEL 0x10000
#define STAGE_ENTRY_MISSED 0x100000
#define STAGE_ENTRY_STATUS_COUNT 11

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

typedef struct StageSoundRef {
    int seqArc;
    int index;
} StageSoundRef;

extern const StageSoundRef gAttackVoices_020cf5b4[3][3];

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
#define COMBO_ATTACK 10
#define COMBO_HIT 100
#define COMBO_FINISHER 3
#define COMBO_FOLLOW_UP 1

extern StageEntryAction *GetEntryAction_020c3074(StageEntry *entry);
extern int GetEntryAnimationFrame_020c2a2c(StageEntry *entry);
extern void GetPositionAboveGround(VecFx32 *position, StageEntry *entry);
extern StageResourceItem *SpawnStageItem(StageEntry *owner, int category, u8 index, u8 animation,
                                         const VecFx32 *position, BOOL persistent);
extern void PlayStageSound_020bcf2c(int seqArcNo, int index, BOOL checked);
extern void ShowFieldMessageLine_02072ad0(int kind, ...);
extern int NextSharedRandom16Scaled_0202a9d0(unsigned int range);
extern void ChooseEntryMainTarget_020c3ae8(StageEntry *entry);
extern void FinishEntryAction_020c55c0(StageEntry *entry);
extern void SetSceneEntryAnimation_020c278c(StageEntry *entry, int animation, int blend, int reset);
extern void GetEntryMoveEnds_020c2e04(StageEntry *entry, VecFx32 *start, VecFx32 *end, BOOL toTarget);
extern void AimEntryPathModel_020c40b8(StageEntry *entry, const VecFx32 *start, const VecFx32 *end, BOOL reverse,
                              const fx32 *scale);
extern BOOL MoveEntryAlongPath_020c4238(StageEntry *entry, fx32 delta);
extern BOOL IsStageEntryFrozen_020c2ad4(StageEntry *entry);
extern void ComputeEntryHit_020c4a80(StageEntry *entry, StageEntryHit *hit);
extern void ForEachActionTarget_020c4894(StageEntry *entry, int seqArcNo, int soundIndex);
extern void StartSceneFadeIn_020bcca8(fx32 duration);
extern u8 CountActiveStageEntries_020bcc38(BOOL primary);
extern BOOL MatchesEitherSlotId_020c2a04(StageEntry *entry, int animation);
extern u32 IsEntryFlag2Set_020c2a24(StageEntry *entry);
extern void ClearEntryActionState_020c54b8(StageEntry *entry);
extern void SetStageActorFrame_020c2928(StageEntry *entry, fx32 frame);
extern void SetAnimationFrameIfChanged_020c389c(StageEntry *entry, int frame);
extern void HandleTimedPressWindow_020c433c(StageEntry *entry, int animation, fx32 hitFrame);
extern void ReleaseEntryStatusItem_020be2ec(u8 entryIndex);
extern void GetStrikePosition_020c2f5c(VecFx32 *out, StageEntry *attacker, StageEntry *target, StageEntryAction *action);
extern void StartStagePanelTransition_020c31c4(const VecFx32 *target, fx32 distance, fx32 duration);
extern void FinishStagePanelTransition_020c3200(fx32 duration);
extern BOOL HasEntryWithClearState_020bcbb8(BOOL enemies);

static inline void PlayAttackVoice(StageEntry *entry)
{
    int pick = NextSharedRandom16Scaled_0202a9d0((u16)2000) / 1000;

    PlayStageSound_020bcf2c(gAttackVoices_020cf5b4[0xff - entry->kind][pick].seqArc, gAttackVoices_020cf5b4[0xff - entry->kind][pick].index, TRUE);
}

void EntryActionCombo_020c6b78(u8 entryIndex)
{
    int frame;
    StageWork *work = gMovieContextState_020bc4e0->stageWork;
    StageEntry *entry = &work->entries[entryIndex];
    StageEntryAction *action = GetEntryAction_020c3074(entry);
    BOOL again = FALSE;

    int seqArc;
    int sound;
    fx32 distance;
    fx32 reach;
    VecFx32 start;
    VecFx32 end;
    VecFx32 strike;
    VecFx32 from;
    VecFx32 to;
    VecFx32 backStart;
    VecFx32 backEnd;

    frame = GetEntryAnimationFrame_020c2a2c(entry);
    HandleTimedPressWindow_020c433c(entry, action->comboAnimations[gStageEntryRenderCapturePrefix_020cff28.comboStage],
                           FRAME_TO_FX32(action->comboEndFrames[gStageEntryRenderCapturePrefix_020cff28.comboStage]));
    switch (entry->stateStep) {
    case 0:
        gStageEntryRenderCapturePrefix_020cff28.comboStage = 0;
        gStageEntryRenderCapturePrefix_020cff28.comboHit = 1;
        ReleaseEntryStatusItem_020be2ec(entry->index);
        gStageEntryRenderCapturePrefix_020cff28.comboLength = action->maxRepeats - 1;
        entry->stateStep++;
    case 1:
        ChooseEntryMainTarget_020c3ae8(entry);
        if (entry->mainTarget == entry->index) {
            entry->stateStep = COMBO_HIT + 3;
            again = TRUE;
            break;
        }
        SetSceneEntryAnimation_020c278c(entry, action->comboAnimations[gStageEntryRenderCapturePrefix_020cff28.comboStage], 1, 1);
        frame = GetEntryAnimationFrame_020c2a2c(entry);
        GetEntryMoveEnds_020c2e04(entry, &start, &end, TRUE);
        AimEntryPathModel_020c40b8(entry, &start, &end, TRUE, NULL);
        GetStrikePosition_020c2f5c(&strike, entry, &work->entries[entry->mainTarget], action);
        if (!(work->flags & STAGE_WORK_PANEL_MOVING)) {
            switch (work->shadowHeightIndex) {
            case 0:
                distance = 0x15 << 14;
                break;
            case 1:
                distance = 0x15 << 14;
                break;
            case 2:
                distance = 0x55000;
                break;
            case 3:
                distance = 0x55000;
                break;
            }
        } else {
            distance = 0x19 << 14;
        }
        StartStagePanelTransition_020c31c4(&strike, distance, 5 * FX32_ONE);
        PlayAttackVoice(entry);
        entry->stateStep++;
    case 2:
        MoveEntryAlongPath_020c4238(entry, work->frameStep);
        if (frame < FRAME_TO_FX32(action->comboEndFrames[gStageEntryRenderCapturePrefix_020cff28.comboStage])) {
            break;
        }
        entry->stateStep = COMBO_HIT;
        again = TRUE;
        break;
    case COMBO_ATTACK:
        ChooseEntryMainTarget_020c3ae8(entry);
        if (entry->mainTarget == entry->index) {
            entry->stateStep = COMBO_HIT + 3;
            again = TRUE;
            break;
        }
        SetSceneEntryAnimation_020c278c(entry, action->comboAnimations[gStageEntryRenderCapturePrefix_020cff28.comboStage], 1, 1);
        frame = GetEntryAnimationFrame_020c2a2c(entry);
        switch (gStageEntryRenderCapturePrefix_020cff28.comboStage) {
        case 1:
            switch (action->comboStyle) {
            case 0:
                reach = 0x12 << 10;
                break;
            case 1:
                reach = 3 * FX32_ONE;
                break;
            case 2:
                reach = 3 * FX32_ONE;
                break;
            }
            break;
        case 2:
            switch (action->comboStyle) {
            case 0:
                reach = 3 * FX32_ONE;
                break;
            case 1:
                reach = 6 << 10;
                break;
            case 2:
                reach = 6 << 10;
                break;
            }
            break;
        case COMBO_FINISHER:
            switch (action->comboStyle) {
            case 0:
                reach = 6 << 10;
                break;
            case 1:
                reach = 0x12 << 10;
                break;
            case 2:
                reach = 0x12 << 10;
                break;
            }
            break;
        }
        GetEntryMoveEnds_020c2e04(entry, &from, &to, FALSE);
        AimEntryPathModel_020c40b8(entry, &from, &to, FALSE, &reach);
        if (gStageEntryRenderCapturePrefix_020cff28.comboStage == COMBO_FINISHER) {
            PlayStageSound_020bcf2c(gAttackVoices_020cf5b4[0xff - entry->kind][2].seqArc, gAttackVoices_020cf5b4[0xff - entry->kind][2].index,
                           TRUE);
        } else {
            PlayAttackVoice(entry);
        }
        entry->stateStep++;
    case COMBO_ATTACK + 1:
        entry->stateStep++;
    case COMBO_ATTACK + 2:
        MoveEntryAlongPath_020c4238(entry, work->frameStep);
        if (frame < FRAME_TO_FX32(action->comboEndFrames[gStageEntryRenderCapturePrefix_020cff28.comboStage])) {
            break;
        }
        entry->stateStep = COMBO_HIT;
        again = TRUE;
        break;
    case COMBO_HIT:
        switch (entry->kind) {
        case 0xff:
            seqArc = work->weapon.seqArc;
            switch (gStageEntryRenderCapturePrefix_020cff28.comboStage) {
            case 0:
                sound = 0;
                break;
            case 1:
                sound = 1;
                break;
            case 2:
                sound = 2;
                break;
            case COMBO_FINISHER:
                sound = 4;
                break;
            }
            break;
        case 0xfe:
            seqArc = 0x1a0;
            switch (gStageEntryRenderCapturePrefix_020cff28.comboStage) {
            case 0:
                sound = 8;
                break;
            case 1:
                sound = 8;
                break;
            case 2:
                sound = 8;
                break;
            case COMBO_FINISHER:
                sound = 10;
                break;
            }
            break;
        case 0xfd:
            seqArc = 0x1a0;
            switch (gStageEntryRenderCapturePrefix_020cff28.comboStage) {
            case 0:
                sound = 0xb;
                break;
            case 1:
                sound = 0xb;
                break;
            case 2:
                sound = 0xb;
                break;
            case COMBO_FINISHER:
                sound = 0xd;
                break;
            }
            break;
        }
        ComputeEntryHit_020c4a80(entry, &entry->hit);
        if (gStageEntryRenderCapturePrefix_020cff28.comboHit == gStageEntryRenderCapturePrefix_020cff28.comboLength + 1 &&
            (entry->flags & STAGE_ENTRY_PRESS_PANEL)) {
            entry->flags |= STAGE_ENTRY_COMBO_FINISHED;
        }
        ForEachActionTarget_020c4894(entry, seqArc, sound);
        if ((entry->flags & STAGE_ENTRY_PRESSED_ATTACK) && !(entry->flags & STAGE_ENTRY_MISSED)) {
            StartSceneFadeIn_020bcca8(10 * FX32_ONE);
        }
        entry->stateStep++;
    case COMBO_HIT + 1:
        if (IsStageEntryFrozen_020c2ad4(entry)) {
            break;
        }
        if (gStageEntryRenderCapturePrefix_020cff28.comboHit <= gStageEntryRenderCapturePrefix_020cff28.comboLength &&
            (entry->flags & STAGE_ENTRY_PRESSED_ATTACK) && CountActiveStageEntries_020bcc38(FALSE) != 0 &&
            !(entry->flags & STAGE_ENTRY_MISSED)) {
            entry->flags &= ~STAGE_ENTRY_PRESSED_ATTACK;
            if (work->entries[entry->mainTarget].state != STAGE_ENTRY_OUT) {
                if (gStageEntryRenderCapturePrefix_020cff28.comboHit == gStageEntryRenderCapturePrefix_020cff28.comboLength) {
                    gStageEntryRenderCapturePrefix_020cff28.comboStage = COMBO_FINISHER;
                } else if (gStageEntryRenderCapturePrefix_020cff28.comboHit < gStageEntryRenderCapturePrefix_020cff28.comboLength) {
                    gStageEntryRenderCapturePrefix_020cff28.comboStage = NextSharedRandom16Scaled_0202a9d0((u16)2) + 1;
                }
            } else {
                gStageEntryRenderCapturePrefix_020cff28.comboStage = 0;
            }
            gStageEntryRenderCapturePrefix_020cff28.comboHit++;
        } else {
            gStageEntryRenderCapturePrefix_020cff28.comboHit = 0;
        }
        if ((entry->flags & STAGE_ENTRY_PRESS_PANEL) && !(entry->flags & STAGE_ENTRY_MISSED) &&
            HasEntryWithClearState_020bcbb8(entry->flags & STAGE_ENTRY_ENEMY) &&
            (u32)NextSharedRandom16Scaled_0202a9d0((u16)1000) < entry->actions[COMBO_FOLLOW_UP].chance) {
            switch (entry->kind) {
            case 0xfd:
            case 0xfe:
            case 0xff:
                entry->stateStep = 0;
                entry->actionIndex = COMBO_FOLLOW_UP;
                ClearEntryActionState_020c54b8(entry);
                FinishStagePanelTransition_020c3200(5 * FX32_ONE);
                SetSceneEntryAnimation_020c278c(entry, entry->idleAnimation, 1, 0);
                return;
            }
        }
        entry->stateStep++;
    case COMBO_HIT + 2:
        if (MatchesEitherSlotId_020c2a04(entry, action->comboAnimations[0])) {
            if ((gStageEntryRenderCapturePrefix_020cff28.comboHit == 0 || gStageEntryRenderCapturePrefix_020cff28.comboHit == gStageEntryRenderCapturePrefix_020cff28.comboLength) &&
                frame < FRAME_TO_FX32(action->comboRecoverFrame)) {
                break;
            }
        } else if (IsEntryFlag2Set_020c2a24(entry)) {
            MoveEntryAlongPath_020c4238(entry, work->frameStep);
            break;
        }
        if (gStageEntryRenderCapturePrefix_020cff28.comboHit != 0) {
            ClearEntryActionState_020c54b8(entry);
            if (gStageEntryRenderCapturePrefix_020cff28.comboStage == 0) {
                entry->stateStep = 1;
                entry->mainTarget = entry->index;
            } else {
                entry->stateStep = COMBO_ATTACK;
            }
            again = TRUE;
            break;
        }
        entry->stateStep++;
    case COMBO_HIT + 3:
        if (!MatchesEitherSlotId_020c2a04(entry, action->comboAnimations[0])) {
            SetSceneEntryAnimation_020c278c(entry, action->comboAnimations[0], 0, 0);
            SetStageActorFrame_020c2928(entry, FRAME_TO_FX32(action->comboRecoverFrame));
        } else {
            SetAnimationFrameIfChanged_020c389c(entry, frame);
        }
        GetEntryAnimationFrame_020c2a2c(entry);
        GetEntryMoveEnds_020c2e04(entry, &backStart, &backEnd, FALSE);
        AimEntryPathModel_020c40b8(entry, &backStart, &backEnd, FALSE, NULL);
        FinishStagePanelTransition_020c3200(5 * FX32_ONE);
        entry->stateStep++;
    case COMBO_HIT + 4:
        MoveEntryAlongPath_020c4238(entry, work->frameStep);
        if (IsEntryFlag2Set_020c2a24(entry)) {
            break;
        }
        entry->stateStep++;
    case COMBO_HIT + 5:
        FinishEntryAction_020c55c0(entry);
        break;
    }
    if (again) {
        EntryActionCombo_020c6b78(entryIndex);
    }
}
