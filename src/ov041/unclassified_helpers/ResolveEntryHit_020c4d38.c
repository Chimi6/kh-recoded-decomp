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

#define STAGE_MODEL_USE_YAW 0x20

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

#define STAGE_WORK_WON 0x2000
#define STAGE_WORK_FIELD_OP_DONE 0x4000
#define STAGE_WORK_FAST_PANELS 0x20000000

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

#define STAGE_SLOT_FACING_LOCKED 0x20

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
#define STAGE_ENTRY_COMBO_FINISHED 0x100
#define STAGE_ENTRY_GUARDED 0x200
#define STAGE_ENTRY_ALT_VOICES 0x800000
#define STAGE_ENTRY_ENDURE 0x1000000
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

#define STAGE_HEAL_REVIVE 1
#define STAGE_HEAL_HP 2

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

#define COUNT_TO_FX32(x) ((fx32)((x) > 0 ? (f32)((x) << FX32_SHIFT) + 0.5f : (f32)((x) << FX32_SHIFT) - 0.5f))
#define HIT_LANDED 1
#define HIT_CRITICAL 2
#define HIT_DEFEATED 4
#define HIT_GUARDED 8
#define HIT_HEALED 0x10
#define ACTION_KIND_FLURRY 5

extern int NextSharedRandom16Scaled_0202a9d0(unsigned int range);
extern int GetEntryAbility_020c35c4(StageEntry *entry, int ability);
extern void SetEntryState_020c304c(StageEntry *entry, int state);
extern void GetPositionAboveGround_020c2ae0(VecFx32 *position, StageEntry *entry);
extern StageMarker *ShowStageMarker_020bcf4c(int listIndex, const VecFx32 *position, BOOL persistent);
extern void PlayStageSound_020bcf2c(int seqArcNo, int index, BOOL checked);
extern int GetSessionStateFlags2Bit_020649b8(void);
extern BOOL IsPlayerEntryFlagSet_02050014(int player, u32 id);
extern u32 GetPlayerEntryCount_02050050(int player, u32 id);
extern int GetFlagTableValue_020511c4(void);
extern fx32 FixedPointMultiply12(fx32 a, fx32 b);
extern fx32 FX_Div_01ff9c84(fx32 numer, fx32 denom);
extern void CheckEntryHpThresholds_020c308c(StageEntry *entry);
extern u8 CountActiveStageEntries_020bcc38(BOOL primary);
extern StageEntryAction *GetEntryAction_020c3074(StageEntry *entry);
extern int GetStageKindSoundArc_020bcecc(int kind);
extern BOOL PlaySoundChecked_0204d8d0(int seqArcNo, int index);
extern void StartStageFadeOut_020bd7c0(void);

u32 ResolveEntryHit_020c4d38(StageEntry *entry, StageEntry *target, StageEntryHit *hit)
{
    u8 heal;
    StageWork *work = gMovieContextState_020bc4e0->stageWork;
    VecFx32 position;
    u32 result;
    BOOL landed;
    BOOL critical;
    BOOL guarded;
    s16 hitChance;
    f32 criticalScale;
    f32 guardScale;
    f32 levelScale;
    f32 boostScale;
    f32 shieldScale;
    f32 rageScale;
    f32 resistScale;
    fx32 defenseScale;
    f32 halfScale;
    f32 enemyScale;
    f32 elementRate;
    f32 difficulty;
    fx32 base;
    fx32 slopeBelow;
    fx32 slopeAbove;
    fx32 power;
    fx32 overDefense;
    int seqArc;
    int index;
    int accuracy;
    u32 element;
    f32 elementScale;
    f32 rate;
    int damage;
    StageEntry *shown;
    f32 scaled;
    s16 amount;
    int level;
    int i;

    result = 0;
    landed = FALSE;
    critical = FALSE;
    guarded = FALSE;
    damage = hit->minDamage;
    criticalScale = 1.0f;
    guardScale = 1.0f;
    levelScale = 1.0f;
    boostScale = 1.0f;
    shieldScale = 1.0f;
    rageScale = 1.0f;
    resistScale = 1.0f;
    defenseScale = FX32_ONE;
    halfScale = 1.0f;
    enemyScale = 1.0f;
    if (GetEntryAbility_020c35c4(target, 4)) {
        defenseScale = 0x1500;
    }
    if (GetEntryAbility_020c35c4(target, 8)) {
        halfScale = 0.5f;
    }
    heal = hit->heal;
    if (heal == STAGE_HEAL_REVIVE || heal == STAGE_HEAL_HP) {
        s16 hp = target->hp;

        target->hp = hp + (s16)(hit->amount >> FX32_SHIFT);
        if (target->hp > target->maxHp) {
            target->hp = target->maxHp;
        }
        if (hit->heal == STAGE_HEAL_REVIVE && hp <= 0 && target->hp > 1) {
            if (!(target->flags & STAGE_ENTRY_ENEMY) && !(target->slot.flags & STAGE_SLOT_FACING_LOCKED)) {
                target->slot.node.yaw = 0xc004;
                target->slot.node.flags |= STAGE_MODEL_USE_YAW;
            }
            SetEntryState_020c304c(target, 1);
        }
        return HIT_HEALED;
    }
    switch (entry->kind) {
    case 0xfd:
    case 0xfe:
    case 0xff:
        if (entry->flags & STAGE_ENTRY_COMBO_FINISHED) {
            critical = TRUE;
        }
        break;
    }
    if (entry->statuses[8] > 0) {
        critical = TRUE;
    }
    if (!critical && (u32)NextSharedRandom16Scaled_0202a9d0((u16)1000) < hit->critical) {
        critical = TRUE;
    }
    switch (target->kind) {
    case 0xfd:
    case 0xfe:
    case 0xff:
        if (target->flags & STAGE_ENTRY_GUARDED) {
            guarded = TRUE;
        }
        break;
    }
    accuracy = hit->accuracy;
    hitChance = (u16)((f32)accuracy * (f32)target->hitRate / 100.0f);
    if (critical) {
        landed = TRUE;
    } else if (accuracy == 500) {
        landed = TRUE;
    } else if (target->hp <= 0) {
        landed = TRUE;
    } else if (NextSharedRandom16Scaled_0202a9d0((u16)1000) < hitChance * 10) {
        landed = TRUE;
    }
    shown = (entry->flags & STAGE_ENTRY_ENEMY) ? target : entry;
    if (!landed) {
        GetPositionAboveGround_020c2ae0(&position, shown);
        position.y += FX32_ONE;
        ShowStageMarker_020bcf4c(2, &position, FALSE);
        PlayStageSound_020bcf2c(0x1a0, 2, TRUE);
    } else if (guarded) {
        GetPositionAboveGround_020c2ae0(&position, shown);
        position.y += FX32_ONE;
        ShowStageMarker_020bcf4c(0, &position, FALSE);
        PlayStageSound_020bcf2c(0x1a0, 3, TRUE);
    } else if (critical) {
        GetPositionAboveGround_020c2ae0(&position, shown);
        position.y += FX32_ONE;
        ShowStageMarker_020bcf4c(1, &position, FALSE);
    }
    if (critical) {
        result |= HIT_CRITICAL;
    }
    if (guarded) {
        result |= HIT_GUARDED;
    }
    if (landed) {
        result |= HIT_LANDED;
    }
    if (!landed) {
        target->flags |= STAGE_ENTRY_DODGED;
        return result;
    }
    elementRate = 100.0f;
    difficulty = 1.0f;
    switch (hit->element) {
    case 0:
        elementRate = 100.0f;
        break;
    case 1:
        elementRate = target->elementRates[0];
        break;
    case 2:
        elementRate = target->elementRates[1];
        break;
    case 3:
        elementRate = target->elementRates[2];
        break;
    case 4:
        elementRate = target->elementRates[3];
        break;
    }
    if (elementRate > 200.0f) {
        rate = 200.0f;
    } else if (elementRate < 0.0f) {
        rate = 0.0f;
    } else {
        rate = elementRate;
    }
    elementScale = rate / 100.0f;
    switch (GetSessionStateFlags2Bit_020649b8()) {
    case 0:
        difficulty = 0.9375f;
        break;
    case 1:
        difficulty = 1.0f;
        break;
    case 2:
        difficulty = 1.0625f;
        break;
    case 3:
        difficulty = 1.125f;
        break;
    }
    element = hit->element;
    if (element != 0) {
        elementScale = elementScale * difficulty;
    }
    if (critical) {
        criticalScale = 1.5f;
    }
    if (guarded) {
        guardScale = 0.5f;
    }
    if ((entry->flags & STAGE_ENTRY_ENEMY) && work->introValue > 1) {
        levelScale = work->introValue;
    }
    if (entry->statuses[1] > 0) {
        boostScale = 2.0f;
    }
    if (target->statuses[2] > 0) {
        shieldScale = 0.5f;
    }
    if (entry->statuses[0] == 1) {
        rageScale = 3.0f;
    }
    if (!(target->flags & STAGE_ENTRY_ENEMY) && element != 0 && element < 5 &&
        IsPlayerEntryFlagSet_02050014(0, element + 4)) {
        resistScale = (100.0f - GetPlayerEntryCount_02050050(0, hit->element + 4)) / 100.0f;
        if (resistScale < 0.0f) {
            resistScale = 0.0f;
        }
    }
    if (entry->flags & STAGE_ENTRY_ENEMY) {
        enemyScale = GetFlagTableValue_020511c4() / 4096.0f;
    }
    base = 0;
    slopeBelow = 0;
    slopeAbove = 0;
    power = hit->amount;
    overDefense = FX_Div_01ff9c84(power, FixedPointMultiply12(COUNT_TO_FX32(target->defense), defenseScale)) - FX32_ONE;
    level = GetSessionStateFlags2Bit_020649b8();
    if (!(entry->flags & STAGE_ENTRY_ENEMY)) {
        level = 1;
    }
    switch (level) {
    case 0:
        base = 0x1c0;
        slopeBelow = 0x1c0;
        slopeAbove = 0xc0;
        break;
    case 1:
        base = 0x280;
        slopeBelow = 0x280;
        slopeAbove = 0x100;
        break;
    case 2:
        base = 0x380;
        slopeBelow = 0x280;
        slopeAbove = 0x200;
        break;
    case 3:
        base = 0x500;
        slopeBelow = 0x280;
        slopeAbove = 0x300;
        break;
    }
    if (hit->amount >= COUNT_TO_FX32(target->defense)) {
        scaled = (f32)FixedPointMultiply12(base + FixedPointMultiply12(slopeAbove, overDefense), hit->amount) / 4096.0f;
    } else {
        scaled = (f32)FixedPointMultiply12(base + FixedPointMultiply12(slopeBelow, overDefense), hit->amount) / 4096.0f;
    }
    scaled = scaled * elementScale;
    scaled = criticalScale * scaled;
    scaled = guardScale * scaled;
    scaled = levelScale * scaled;
    scaled = boostScale * scaled;
    scaled = shieldScale * scaled;
    scaled = rageScale * scaled;
    scaled = halfScale * scaled;
    scaled = resistScale * scaled;
    scaled = enemyScale * scaled;
    amount = (s16)scaled;
    if (amount > 99999) {
        damage = 99999;
    } else if (amount >= damage) {
        damage = amount;
    }
    target->checkedHp = target->hp;
    target->hp -= (s16)damage;
    CheckEntryHpThresholds_020c308c(target);
    if (landed) {
        target->flags |= STAGE_ENTRY_HURT;
    }
    if (critical) {
        target->flags |= STAGE_ENTRY_ALT_VOICES;
    }
    if ((entry->kind == 0xfd && entry->actions[entry->actionIndex].kind == ACTION_KIND_FLURRY &&
         gStageEntryRenderCapturePrefix_020cff28.flurryHit != 5 &&
         (CountActiveStageEntries_020bcc38(entry->flags & STAGE_ENTRY_ENEMY) == 1 || gStageEntryRenderCapturePrefix_020cff28.flurryRound == 2)) ||
        (entry->kind == 0xff && GetEntryAction_020c3074(entry)->kind == 3 && entry->stateStep == 0xb)) {
        if (target->hp <= 0) {
            target->hp = 0;
        }
    } else {
    if (target->hp <= 0) {
        if (target->flags & STAGE_ENTRY_ENDURE) {
            target->hp = 1;
        } else if (target->checkedHp > 1 && GetEntryAbility_020c35c4(target, 0x40)) {
            target->hp = 1;
        } else {
            target->hp = 0;
            SetEntryState_020c304c(target, STAGE_ENTRY_OUT);
            result |= HIT_DEFEATED;

            if (((work->flags & 0x100000) && target->kind == 0xfd) ||
                ((work->flags & 0x200000) && target->kind == 0x16) ||
                ((work->flags & 0x400000) && target->kind == 0x17) ||
                ((work->flags & 0x800000) && target->kind == 0x18) ||
                ((work->flags & 0x1000000) && target->kind == 0x1a) ||
                ((work->flags & 0x2000000) && target->kind == 0x19)) {
                switch (target->kind) {
                case 0x16:
                case 0x18:
                case 0x19:
                case 0x1a:
                case 0xfd:
                    seqArc = GetStageKindSoundArc_020bcecc(target->kind);
                    index = target->downVoice;
                    break;
                case 0x17:
                    seqArc = 0x44;
                    index = 1;
                    break;
                }
                PlayStageSound_020bcf2c(seqArc, index, TRUE);
                PlaySoundChecked_0204d8d0(0, 0x4e);
                work->flags |= STAGE_WORK_FAST_PANELS;
                work->flags |= STAGE_WORK_WON;
                StartStageFadeOut_020bd7c0();
            } else if (target->kind == 0xff && target->statuses[3] == 0) {
                PlayStageSound_020bcf2c(target->voiceSeqArc, target->downVoice, TRUE);
                PlayStageSound_020bcf2c(0, 0x12, TRUE);
                work->flags |= STAGE_WORK_FAST_PANELS;
                work->flags |= STAGE_WORK_FIELD_OP_DONE;
                StartStageFadeOut_020bd7c0();
            }
        }
    }
    if (target->hp >= 1 && GetEntryAbility_020c35c4(target, 0x20)) {
        for (i = 0; i < work->primaryCount; i++) {
            work->entries[i].flags |= STAGE_ENTRY_ENDURE;
        }
    }
    }
    return result;
}
