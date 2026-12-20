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

typedef struct StageOrbShare {
    int index;
    int hp;
} StageOrbShare;

typedef struct StageOrbShares {
    StageOrbShare entries[3];
} StageOrbShares;

typedef struct StageOrbAmounts {
    fx32 values[3];
} StageOrbAmounts;

extern const StageOrbShares gNoOrbShares_020cf7f4;
extern const StageOrbAmounts gNoOrbAmounts_020cf7d8;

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
#define STAGE_ENTRY_HURT 0x10
#define STAGE_ENTRY_DODGED 0x20
#define STAGE_ENTRY_GUARDING 0x400
#define STAGE_ENTRY_NOT_TALLIED 0x80000
#define STAGE_ENTRY_VOICE_TOGGLE 0x400000
#define STAGE_ENTRY_STATUS_COUNT 11
#define STAGE_ENTRY_STATUS_3 3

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

extern void GetPositionAboveGround(VecFx32 *position, StageEntry *entry);

void DrawStageEntryModels(StageEntrySlot *slot, BOOL drawShadow);

#define INT_TO_FX32(x) ((fx32)((x) > 0 ? (f32)((x) << FX32_SHIFT) + 0.5f : (f32)((x) << FX32_SHIFT) - 0.5f))

extern void ReleaseEntryStatusItem_020be2ec(u8 entryIndex);
extern void SetSceneEntryAnimation_020c278c(StageEntry *entry, int animation, int blend, int reset);
extern void PlayStageSound_020bcf2c(int seqArcNo, int index, BOOL checked);
extern u32 IsEntryFlag2Set_020c2a24(StageEntry *entry);
extern void RequestFieldRefresh_020720b0(void);
extern void GetEntryOverheadPosition_020c2b28(VecFx32 *out, StageEntry *entry);
extern StageResourceItem *SpawnStageItem_020bd040(StageEntry *owner, int category, u8 index, u8 animation,
                                         const VecFx32 *position, BOOL persistent);
extern void ActorSlot_SetFlag8ByIndex_02036120(int actorIndex, BOOL enable);
extern int GetStageKindSoundArc_020bcecc(int kind);
extern void ActorSlot_SetFlag8_02036140(void *slot, BOOL enable);
extern void VEC_Add_01ff9e0c(const VecFx32 *a, const VecFx32 *b, VecFx32 *ab);
extern int NextSharedRandom16Scaled_0202a9d0(unsigned int range);
extern fx32 GetDifficultyScale_0205117c(void);
extern fx32 FixedPointMultiply12(fx32 a, fx32 b);
extern u8 CountActiveStageEntries_020bcc38(BOOL primary);
extern void StartStageOrbBurst_020ce1f1(StageOrbBurst *burst, StageOrbPool *pool, StageEntry *collector,
                               const VecFx32 *position, fx32 amount);
extern void UpdateStageOrbBurst_020ce259(StageOrbBurst *burst, StageOrbPool *pool);

static inline VecFx32 OverheadOf(StageEntry *entry)
{
    VecFx32 position;

    VEC_Add_01ff9e0c(&entry->slot.node.position, &entry->overheadOffset, &position);
    return position;
}

static inline StageWork *CurrentStageWork(void)
{
    return gMovieContextState_020bc4e0->stageWork;
}

void StageEntryStateDefeated_020c5c4c(u8 entryIndex)
{
    StageWork *work = CurrentStageWork();
    StageEntry *entry = &work->entries[entryIndex];
    int category = 0xc8;
    u8 index = 0;
    u8 animation = 0;
    VecFx32 position;
    StageOrbShares shares;
    StageOrbAmounts amounts;
    int amount;
    int remainder;
    int count;
    int i;
    int j;
    int swap;

    switch (entry->kind) {
    case 0:
    case 0x11:
    case 0x12:
        category = 0xff;
        index = 7;
        animation = 0;
        break;
    case 0x16:
    case 0x17:
        category = 0xff;
        index = 9;
        break;
    case 0xfd:
    case 0xfe:
    case 0xff:
        break;
    default:
        category = 0xff;
        index = 8;
        animation = 0;
        break;
    }
    if (entry->flags & STAGE_ENTRY_NOT_TALLIED) {
        category = 0xff;
        index = 8;
        animation = 0;
    }
    switch (entry->stateStep) {
    case 0:
        for (i = 0; i < STAGE_ENTRY_STATUS_COUNT; i++) {
            if (i != STAGE_ENTRY_STATUS_3) {
                entry->statuses[i] = 0;
            }
        }
        ReleaseEntryStatusItem_020be2ec(entry->index);
        entry->flags &= ~STAGE_ENTRY_GUARDING;
        entry->flags &= ~STAGE_ENTRY_HURT;
        entry->flags &= ~STAGE_ENTRY_DODGED;
        if (!(entry->flags & STAGE_ENTRY_NOT_TALLIED)) {
            SetSceneEntryAnimation_020c278c(entry, entry->hurtAnimation, 1, 1);
            if ((entry->flags & STAGE_ENTRY_ENEMY) && entry->kind != 0x17) {
                if (entry->flags & STAGE_ENTRY_VOICE_TOGGLE) {
                    PlayStageSound_020bcf2c(entry->voiceSeqArc, entry->altHurtVoices[1], TRUE);
                    entry->flags &= ~STAGE_ENTRY_VOICE_TOGGLE;
                } else {
                    PlayStageSound_020bcf2c(entry->voiceSeqArc, entry->altHurtVoices[0], TRUE);
                    entry->flags |= STAGE_ENTRY_VOICE_TOGGLE;
                }
            }
        }
        entry->stateStep++;
    case 1:
        if (IsEntryFlag2Set_020c2a24(entry)) {
            break;
        }
        if (!(entry->flags & STAGE_ENTRY_ENEMY)) {
            SetSceneEntryAnimation_020c278c(entry, entry->downAnimation, 1, 0);
            PlayStageSound_020bcf2c(entry->voiceSeqArc, entry->downVoice, TRUE);
            if (entry->kind == 0xff) {
                RequestFieldRefresh_020720b0();
            }
            entry->stateStep = 3;
            return;
        }
        switch (entry->kind) {
        case 0x17:
            SetSceneEntryAnimation_020c278c(entry, entry->idleAnimation, 1, 0);
            PlayStageSound_020bcf2c(0x44, 1, TRUE);
            break;
        case 0x15:
            if (entry->flags & STAGE_ENTRY_NOT_TALLIED) {
                VecFx32 shown;

                GetEntryOverheadPosition_020c2b28(&shown, entry);
                SpawnStageItem_020bd040(entry, 0xff, 0xa, 0, &shown, FALSE);
                PlayStageSound_020bcf2c(0, 0x24, FALSE);
                ActorSlot_SetFlag8ByIndex_02036120(entry->actorSlot, FALSE);
                break;
            }
        default: {
            VecFx32 shown;

            GetEntryOverheadPosition_020c2b28(&shown, entry);
            SpawnStageItem_020bd040(entry, category, index, animation, &shown, FALSE);
            PlayStageSound_020bcf2c(GetStageKindSoundArc_020bcecc(entry->kind), entry->downVoice, FALSE);
            ActorSlot_SetFlag8ByIndex_02036120(entry->actorSlot, FALSE);
            if (entry->kind == 0x12) {
                ActorSlot_SetFlag8_02036140(entry->attachment, FALSE);
            }
            break;
        }
        case 0x16:
        case 0x18:
        case 0x19:
        case 0x1a:
        case 0xfd:
            break;
        }
        entry->stateStep++;
    case 2:
        if (IsEntryFlag2Set_020c2a24(entry)) {
            break;
        }
        if ((entry->flags & STAGE_ENTRY_ENEMY) && entry->orbsMin != 0 && !(entry->flags & STAGE_ENTRY_NOT_TALLIED)) {
            position = OverheadOf(entry);
            shares = gNoOrbShares_020cf7f4;
            amounts = gNoOrbAmounts_020cf7d8;
            amount = NextSharedRandom16Scaled_0202a9d0((u16)(entry->orbsMax - entry->orbsMin + 1)) + entry->orbsMin;
            amount = FixedPointMultiply12(INT_TO_FX32(amount), GetDifficultyScale_0205117c()) >> FX32_SHIFT;
            remainder = amount % CountActiveStageEntries_020bcc38(TRUE);
            count = work->primaryCount;
            for (i = 0; i < work->primaryCount; i++) {
                if (work->entries[i].state != STAGE_ENTRY_OUT) {
                    shares.entries[i].index = i;
                    shares.entries[i].hp = work->entries[i].hp;
                }
            }
            for (i = 0; i < work->primaryCount - 1; i++) {
                for (j = count - 1; j > i; j--) {
                    if (shares.entries[j - 1].hp < shares.entries[j].hp) {
                        swap = shares.entries[j].index;
                        shares.entries[j].index = shares.entries[j - 1].index;
                        shares.entries[j - 1].index = swap;
                        swap = shares.entries[j].hp;
                        shares.entries[j].hp = shares.entries[j - 1].hp;
                        shares.entries[j - 1].hp = swap;
                    }
                }
            }
            for (i = 0; i < work->primaryCount; i++) {
                j = shares.entries[i].index;
                if (j >= 0 && work->entries[j].state != STAGE_ENTRY_OUT) {
                    amounts.values[j] = INT_TO_FX32(amount / CountActiveStageEntries_020bcc38(TRUE));
                }
            }
            switch (remainder) {
            case 0:
                break;
            case 1:
                for (i = work->primaryCount - 1; i >= 0; i--) {
                    j = shares.entries[i].index;
                    if (j >= 0) {
                        amounts.values[j] += FX32_ONE;
                        break;
                    }
                }
                break;
            case 2:
                for (i = work->primaryCount - 1; i >= 0; i--) {
                    j = shares.entries[i].index;
                    if (j >= 0) {
                        amounts.values[j] += FX32_ONE;
                        if (--remainder == 0) {
                            break;
                        }
                    }
                }
                break;
            }
            for (i = 0; i < work->primaryCount; i++) {
                j = shares.entries[i].index;
                if (j >= 0 && work->entries[j].state != STAGE_ENTRY_OUT && amounts.values[j] >= FX32_ONE) {
                    StartStageOrbBurst_020ce1f1(&entry->orbBursts[i], &work->orbPool, &work->entries[j], &position,
                                       amounts.values[j]);
                }
            }
        }
        entry->stateStep++;
    case 3:
        if ((entry->flags & STAGE_ENTRY_ENEMY) && entry->orbsMin != 0 && !(entry->flags & STAGE_ENTRY_NOT_TALLIED)) {
            for (i = 0; i < 3; i++) {
                if (entry->orbBursts[i].active) {
                    UpdateStageOrbBurst_020ce259(&entry->orbBursts[i], &work->orbPool);
                }
            }
        }
        break;
    }
}
