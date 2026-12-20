#include "nitro/types.h"
#include "nitro/fx.h"

#pragma opt_propagation off

#pragma opt_common_subs off

#pragma opt_rotateloops off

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
#define STAGE_MOTION_EASE_IN 0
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
#define STAGE_ENTRY_ENEMY 1
#define STAGE_ENTRY_PRESSED_ATTACK 0x80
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
extern void GetPositionAboveGround_020c2ae1(VecFx32 *position, StageEntry *entry);

void DrawStageEntryModels(StageEntrySlot *slot, BOOL drawShadow);

#define FRAME_TO_FX32(x) ((fx32)((x) > 0 ? (f32)((x) << FX32_SHIFT) + 0.5f : (f32)((x) << FX32_SHIFT) - 0.5f))
#define YAW_TURNED 0x3ffc
#define SHOT_HEIGHT 0x19a
#define CAST_SHOT 0
#define CAST_LOB 1
#define CAST_AT_TARGET 2
#define CAST_ON_SELF 3
#define CAST_AT_PRIMARIES 4
#define CAST_FROM_HAND 5
#define CAST_NONE 0x32
#define SPELL_SHOT 10
#define SPELL_LOB 20
#define SPELL_AT_TARGET 30
#define SPELL_ON_SELF 40
#define SPELL_AT_PRIMARIES 50
#define SPELL_FROM_HAND 60
#define SPELL_PLAIN 90
#define SPELL_HIT 100

extern StageEntryAction *GetEntryAction_020c3075(StageEntry *entry);
extern int GetEntryAnimationFrame_020c2a2d(StageEntry *entry);
extern void PlayEntryActionSound_020c345d(StageEntry *entry, fx32 frame);
extern void HandleTimedPressWindow_020c433d(StageEntry *entry, int animation, fx32 hitFrame);
extern int NextSharedRandom16Scaled_0202a9d0(unsigned int range);
extern void ChooseEntryMainTarget_020c3ae9(StageEntry *entry);
extern void FinishEntryAction_020c55c1(StageEntry *entry);
extern void SetSceneEntryAnimation_020c278d(StageEntry *entry, int animation, int blend, int reset);
extern void GetEntryPosition_020c2b15(VecFx32 *position, StageEntry *entry);
extern void GetEntryOverheadPosition_020c2b29(VecFx32 *out, StageEntry *entry);
extern void GetPositionAboveGround_020c2ae1(VecFx32 *position, StageEntry *entry);
extern StageResourceItem *SpawnStageItem_020bd041(StageEntry *owner, int category, u8 index, u8 animation,
                                         const VecFx32 *position, BOOL persistent);
extern int FindResourceIndexByName_0201aafc(const void *dict, const char *name);
extern void MI_Copy48B_01ff87e0(const void *src, void *dest);
extern void PlayStageSound_020bcf2d(int seqArcNo, int index, BOOL checked);
extern void StartStageMotion_020c3f19(VecFx32 *position, StageMotion *motion, const VecFx32 *start, const VecFx32 *end,
                             fx32 duration, int profile);
extern BOOL StepStageMotion_020c3fb9(VecFx32 *position, StageMotion *motion, fx32 step);
extern void SpawnPanelDriftPreset_020d05c0(int preset);
extern void ReleaseStageItem_020bd37d(StageResourceItem *item);
extern void ComputeEntryHit_020c4a81(StageEntry *entry, StageEntryHit *hit);
extern void ApplyActionToTargets_020c46a5(StageEntry *entry);
extern const MtxFx43 *GetCachedInverseViewMatrix_02019378(void);
extern void MTX_Concat43_01ff98c0(const MtxFx43 *a, const MtxFx43 *b, MtxFx43 *ab);
extern BOOL IsStageEntryFrozen_020c2ad5(StageEntry *entry);
extern u32 IsEntryFlag2Set_020c2a25(StageEntry *entry);
extern void ClearEntryActionState_020c54b9(StageEntry *entry);
extern BOOL MatchesEitherSlotId_020c2a05(StageEntry *entry, int animation);
extern const char sOv041_Bip01RHand_020cf760[];

static inline void TurnItemModel(StageItemModel *model, u16 yaw)
{
    model->yaw = yaw;
    model->flags |= STAGE_MODEL_USE_YAW;
}

void EntryActionMagic_020c7c14(u8 entryIndex)
{
    StageWork *work = gMovieContextState_020bc4e0->stageWork;
    StageEntry *entry = &work->entries[entryIndex];
    StageEntryAction *action = GetEntryAction_020c3075(entry);
    int frame;
    BOOL again = FALSE;
    BOOL arrived;
    int i;
    VecFx32 shotStart;
    VecFx32 shotEnd;
    VecFx32 lobStart;
    VecFx32 lobEnd;
    VecFx32 dropStart;
    VecFx32 dropEnd;
    VecFx32 primaryStart;
    VecFx32 primaryEnd;
    MtxFx43 hand;
    VecFx32 handStart;
    VecFx32 handEnd;

    frame = GetEntryAnimationFrame_020c2a2d(entry);
    PlayEntryActionSound_020c345d(entry, frame);
    HandleTimedPressWindow_020c433d(entry, action->animation, FRAME_TO_FX32(action->effectLength));
    switch (entry->stateStep) {
    case 0:
        gStageEntryRenderCapturePrefix_020cff28.castsDone = 0;
        gStageEntryRenderCapturePrefix_020cff28.castCount =
            NextSharedRandom16Scaled_0202a9d0((u16)((action->maxRepeats + 1 - action->minRepeats) * 1000)) / 1000 + action->minRepeats;
        entry->stateStep++;
    case 1:
        ChooseEntryMainTarget_020c3ae9(entry);
        if (entry->mainTarget == entry->index) {
            FinishEntryAction_020c55c1(entry);
            return;
        }
        if (action->castStyle == CAST_NONE) {
            entry->stateStep = SPELL_PLAIN;
            again = TRUE;
            break;
        }
        SetSceneEntryAnimation_020c278d(entry, action->animation, 1, 1);
        frame = GetEntryAnimationFrame_020c2a2d(entry);
        PlayEntryActionSound_020c345d(entry, frame);
        entry->stateStep++;
    case 2:
        if (frame < FRAME_TO_FX32(action->castFrame)) {
            break;
        }
        if (action->castStyle == CAST_FROM_HAND) {
            VecFx32 position;
            void *dict;

            GetEntryPosition_020c2b15(&position, entry);
            entry->effects[0] =
                SpawnStageItem_020bd041(entry, action->shotCategory, action->shotIndex, action->shotAnimation, &position, TRUE);
            if (entry->slot.node.modelResource != NULL) {
                dict = (u8 *)entry->slot.node.modelResource + 0x40;
            } else {
                dict = NULL;
            }
            entry->effects[0]->variant =
                dict != NULL ? FindResourceIndexByName_0201aafc(dict, sOv041_Bip01RHand_020cf760) : -1;
            entry->effects[0]->flags |= 0x10;
        } else {
            VecFx32 position;
            StageResourceItem *item;

            GetEntryPosition_020c2b15(&position, entry);
            item = SpawnStageItem_020bd041(entry, action->effectCategory, action->effectIndex, action->effectAnimation, &position,
                                  FALSE);
            if (item != NULL) {
                MI_Copy48B_01ff87e0(&entry->slot.node.rotation, &item->model.rotation);
                if (entry->kind == 5) {
                    item->model.position.x += FX32_ONE;
                    item->model.position.y += 0x333;
                }
            }
        }
        entry->stateStep++;
    case 3:
        if (frame < FRAME_TO_FX32(action->effectFrame)) {
            break;
        }
        if (action->castStyle != CAST_FROM_HAND) {
            VecFx32 position;
            StageResourceItem *item;

            GetEntryOverheadPosition_020c2b29(&position, entry);
            item = SpawnStageItem_020bd041(entry, action->aimEffectCategory, action->aimEffectIndex, action->aimEffectAnimation,
                                  &position, FALSE);
            if (item != NULL) {
                MI_Copy48B_01ff87e0(&entry->slot.node.rotation, &item->model.rotation);
                if (entry->kind != 6) {
                    if (entry->kind == 0xc && action->castStyle == CAST_SHOT) {
                        item->model.position.y += 2 * FX32_ONE;
                    }
                } else {
                    item->model.position.x += FX32_ONE;
                    item->model.position.y += FX32_ONE / 2;
                }
            }
        }
        switch (action->castStyle) {
        case CAST_SHOT:
            entry->stateStep = SPELL_SHOT;
            break;
        case CAST_LOB:
            entry->stateStep = SPELL_LOB;
            break;
        case CAST_AT_TARGET:
            entry->stateStep = SPELL_AT_TARGET;
            break;
        case CAST_ON_SELF:
            entry->stateStep = SPELL_ON_SELF;
            break;
        case CAST_AT_PRIMARIES:
            entry->stateStep = SPELL_AT_PRIMARIES;
            break;
        case CAST_FROM_HAND:
            entry->stateStep = SPELL_FROM_HAND;
            break;
        }
        again = TRUE;
        break;
    case SPELL_SHOT: {
        VecFx32 position;

        GetEntryOverheadPosition_020c2b29(&position, entry);
        entry->effects[0] =
            SpawnStageItem_020bd041(entry, action->shotCategory, action->shotIndex, action->shotAnimation, &position, TRUE);
        TurnItemModel(&entry->effects[0]->model, YAW_TURNED);
        if (entry->kind == 0xc) {
            PlayStageSound_020bcf2d(action->soundSeqArc, 7, FALSE);
        }
        {
            VecFx32 position;

            GetPositionAboveGround_020c2ae1(&position, entry);
            shotStart = position;
        }
        {
            VecFx32 position;

            GetEntryOverheadPosition_020c2b29(&position, &work->entries[entry->mainTarget]);
            shotEnd = position;
        }
        switch (entry->kind) {
        case 0xf:
            shotStart.x += 6 << 10;
            shotStart.y += 2 << 10;
            break;
        case 0x18:
            shotStart.x += 0x299a;
            shotStart.z += 0x333;
            shotStart.y = SHOT_HEIGHT;
            shotEnd.y = SHOT_HEIGHT;
            break;
        case 0xe:
            GetEntryPosition_020c2b15(&shotStart, entry);
            shotStart.x += 0xb33;
            break;
        case 5:
            GetEntryPosition_020c2b15(&shotStart, entry);
            shotStart.y += 2 * FX32_ONE;
            break;
        case 0x12:
            GetEntryPosition_020c2b15(&shotStart, entry);
            shotStart.y += FX32_ONE;
            break;
        case 0xc:
            GetEntryPosition_020c2b15(&shotStart, entry);
            shotStart.y += 2 * FX32_ONE;
            break;
        default:
            shotStart.x += 1 << 10;
            break;
        }
        StartStageMotion_020c3f19(&entry->effects[0]->model.position, &entry->effects[0]->model.motion, &shotStart, &shotEnd,
                         FRAME_TO_FX32(action->effectLength) - FRAME_TO_FX32(action->effectFrame), STAGE_MOTION_STEADY);
        entry->stateStep++;
    }
    case SPELL_SHOT + 1:
        if (!StepStageMotion_020c3fb9(&entry->effects[0]->model.position, &entry->effects[0]->model.motion, work->frameStep)) {
            break;
        }
        entry->stateStep = SPELL_HIT;
        again = TRUE;
        break;
    case SPELL_LOB: {
        VecFx32 position;

        GetEntryOverheadPosition_020c2b29(&position, entry);
        entry->effects[0] =
            SpawnStageItem_020bd041(entry, action->shotCategory, action->shotIndex, action->shotAnimation, &position, TRUE);
        {
            VecFx32 position;

            GetEntryOverheadPosition_020c2b29(&position, entry);
            lobStart = position;
        }
        switch (entry->kind) {
        case 0xf:
            lobStart.x += 0x1b33;
            lobStart.y += 1 << 11;
            break;
        case 0xe:
            lobStart.x += 0x1333;
            break;
        case 6:
            lobStart.y += 1 << 11;
            break;
        default:
            lobStart.x += 1 << 11;
            break;
        }
        lobEnd.x = FX32_ONE;
        lobEnd.y = 4 * FX32_ONE;
        lobEnd.z = 0;
        StartStageMotion_020c3f19(&entry->effects[0]->model.position, &entry->effects[0]->model.motion, &lobStart, &lobEnd,
                         FRAME_TO_FX32(action->returnFrame) - FRAME_TO_FX32(action->effectFrame),
                         STAGE_MOTION_EASE_OUT);
        entry->stateStep++;
    }
    case SPELL_LOB + 1:
        if (StepStageMotion_020c3fb9(&entry->effects[0]->model.position, &entry->effects[0]->model.motion, work->frameStep)) {
            entry->stateStep++;
        }
        break;
    case SPELL_LOB + 2:
        if (frame < FRAME_TO_FX32(action->returnFrame)) {
            break;
        }
        dropStart = entry->effects[0]->model.position;
        {
            VecFx32 position;

            GetEntryOverheadPosition_020c2b29(&position, &work->entries[entry->mainTarget]);
            dropEnd = position;
        }
        StartStageMotion_020c3f19(&entry->effects[0]->model.position, &entry->effects[0]->model.motion, &dropStart, &dropEnd,
                         FRAME_TO_FX32(action->effectLength) - FRAME_TO_FX32(action->returnFrame),
                         STAGE_MOTION_EASE_IN);
        entry->stateStep++;
    case SPELL_LOB + 3:
        if (!StepStageMotion_020c3fb9(&entry->effects[0]->model.position, &entry->effects[0]->model.motion, work->frameStep)) {
            break;
        }
        entry->stateStep = SPELL_HIT;
        again = TRUE;
        break;
    case SPELL_AT_TARGET: {
        VecFx32 position;

        if (frame < FRAME_TO_FX32(action->effectLength)) {
            break;
        }
        GetPositionAboveGround_020c2ae1(&position, &work->entries[entry->mainTarget]);
        SpawnStageItem_020bd041(entry, action->shotCategory, action->shotIndex, action->shotAnimation, &position, FALSE);
        entry->stateStep = SPELL_HIT;
        again = TRUE;
        break;
    }
    case SPELL_ON_SELF: {
        VecFx32 position;
        StageResourceItem *item;

        GetEntryPosition_020c2b15(&position, entry);
        item = SpawnStageItem_020bd041(entry, action->shotCategory, action->shotIndex, action->shotAnimation, &position, FALSE);
        if ((entry->kind == 0x18 || entry->kind == 0x19) && item != NULL) {
            MI_Copy48B_01ff87e0(&entry->slot.node.rotation, &item->model.rotation);
        }
        SpawnPanelDriftPreset_020d05c0(2);
        entry->stateStep++;
    }
    case SPELL_ON_SELF + 1:
        if (frame < FRAME_TO_FX32(action->effectLength)) {
            break;
        }
        entry->stateStep = SPELL_HIT;
        again = TRUE;
        break;
    case SPELL_AT_PRIMARIES:
        for (i = 0; i < work->primaryCount; i++) {
            if (!(work->entries[i].flags & STAGE_ENTRY_ENEMY) && work->entries[i].state != STAGE_ENTRY_OUT) {
                VecFx32 position;

                GetEntryPosition_020c2b15(&position, entry);
                entry->effects[i] = SpawnStageItem_020bd041(entry, action->shotCategory, action->shotIndex, action->shotAnimation,
                                                   &position, TRUE);
                {
                    VecFx32 position;

                    GetEntryPosition_020c2b15(&position, entry);
                    primaryStart = position;
                }
                {
                    VecFx32 position;

                    GetEntryOverheadPosition_020c2b29(&position, &work->entries[i]);
                    primaryEnd = position;
                }
                primaryStart.x += 0x11 << 10;
                primaryStart.y += 0xa << 10;
                StartStageMotion_020c3f19(&entry->effects[i]->model.position, &entry->effects[i]->model.motion, &primaryStart,
                                 &primaryEnd,
                                 FRAME_TO_FX32(action->effectLength) - FRAME_TO_FX32(action->effectFrame),
                                 STAGE_MOTION_STEADY);
            }
        }
        entry->stateStep++;
    case SPELL_AT_PRIMARIES + 1:
        arrived = TRUE;
        for (i = 0; i < work->primaryCount; i++) {
            StageResourceItem *shot = entry->effects[i];

            if (shot != NULL && !StepStageMotion_020c3fb9(&shot->model.position, &shot->model.motion, work->frameStep)) {
                arrived = FALSE;
            }
        }
        if (!arrived) {
            break;
        }
        for (i = 0; i < work->primaryCount; i++) {
            ReleaseStageItem_020bd37d(entry->effects[i]);
            entry->effects[i] = NULL;
        }
        ComputeEntryHit_020c4a81(entry, &entry->hit);
        ApplyActionToTargets_020c46a5(entry);
        entry->stateStep = SPELL_HIT + 1;
        again = TRUE;
        break;
    case SPELL_FROM_HAND:
        entry->effects[0]->flags &= (u8)~0x10;
        {
            VecFx32 position;

            GetEntryOverheadPosition_020c2b29(&position, &work->entries[entry->mainTarget]);
            handEnd = position;
        }
        handEnd.y += 1 << 10;
        MTX_Concat43_01ff98c0((const MtxFx43 *)&entry->effects[0]->model.rotation, GetCachedInverseViewMatrix_02019378(), &hand);
        {

            fx32 z = hand._32;
            fx32 y = hand._31;
            fx32 x = hand._30;

            handStart.x = x;
            handStart.y = y;
            handStart.z = z;
        }
        StartStageMotion_020c3f19(&entry->effects[0]->model.position, &entry->effects[0]->model.motion, &handStart, &handEnd,
                         FRAME_TO_FX32(action->effectLength) - FRAME_TO_FX32(action->effectFrame), STAGE_MOTION_STEADY);
        SpawnStageItem_020bd041(entry, action->aimEffectCategory, action->aimEffectIndex, action->aimEffectAnimation, &handStart,
                       FALSE);
        entry->stateStep++;
    case SPELL_FROM_HAND + 1:
        if (!StepStageMotion_020c3fb9(&entry->effects[0]->model.position, &entry->effects[0]->model.motion, work->frameStep)) {
            break;
        }
        if (gStageEntryRenderCapturePrefix_020cff28.castsDone < gStageEntryRenderCapturePrefix_020cff28.castCount - 1) {
            entry->flags |= STAGE_ENTRY_PRESSED_ATTACK;
        } else {
            entry->flags &= ~STAGE_ENTRY_PRESSED_ATTACK;
        }
        entry->stateStep = SPELL_HIT;
        again = TRUE;
        break;
    case SPELL_PLAIN:
        SetSceneEntryAnimation_020c278d(entry, action->animation, 1, 0);
        frame = GetEntryAnimationFrame_020c2a2d(entry);
        entry->stateStep++;
    case SPELL_PLAIN + 1:
        if (frame < FRAME_TO_FX32(action->effectLength)) {
            break;
        }
        entry->stateStep = SPELL_HIT;
        again = TRUE;
        break;
    case SPELL_HIT:
        ReleaseStageItem_020bd37d(entry->effects[0]);
        entry->effects[0] = NULL;
        ComputeEntryHit_020c4a81(entry, &entry->hit);
        ApplyActionToTargets_020c46a5(entry);
        entry->stateStep++;
    case SPELL_HIT + 1:
        if (IsStageEntryFrozen_020c2ad5(entry)) {
            break;
        }
        entry->stateStep++;
    case SPELL_HIT + 2:
        if (IsEntryFlag2Set_020c2a25(entry)) {
            break;
        }
        if (entry->flags & STAGE_ENTRY_PRESSED_ATTACK) {
            entry->flags &= ~STAGE_ENTRY_PRESSED_ATTACK;
            gStageEntryRenderCapturePrefix_020cff28.castsDone++;
            entry->stateStep = 1;
            ClearEntryActionState_020c54b9(entry);
            break;
        }
        entry->stateStep++;
    case SPELL_HIT + 3:
        FinishEntryAction_020c55c1(entry);
        break;
    }
    if (action->castStyle == CAST_FROM_HAND && gStageEntryRenderCapturePrefix_020cff28.castsDone == 0 &&
        MatchesEitherSlotId_020c2a05(entry, action->animation) && frame >= FX32_ONE && frame < 2 * FX32_ONE) {
        PlayStageSound_020bcf2d(0x44, 2, TRUE);
    }
    if (again) {
        EntryActionMagic_020c7c14(entryIndex);
    }
}
