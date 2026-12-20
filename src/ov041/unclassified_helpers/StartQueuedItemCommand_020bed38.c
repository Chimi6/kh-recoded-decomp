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

#define STAGE_WORK_STOP_COMMANDS 0x80000000

typedef struct StageEntry StageEntry;

typedef struct StageFieldCommand {
    int id;
    int arg;
} StageFieldCommand;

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
extern void NNS_G3dGeBufferOP_N(u32 command, const void *data, u32 words);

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

extern void GetPositionAboveGround(VecFx32 *position, StageEntry *entry);

void DrawStageEntryModels(StageEntrySlot *slot, BOOL drawShadow);

#define ITEM_ACTION 2

extern const fx32 gStageSingleItemArgPowerScales_020cf548[];
extern const fx32 gStageGroupItemArgPowerScales_020cf534[];
extern const fx32 gStageGroupItemEntryCountPowerScales_020cf4d0[];
extern const fx32 gStageItemEbPowerScales_020cf490[];
extern const int gStageRandomItemCommandCounts_020cf4c0[];
extern const int gStageRandomItemCommandChoices_020cf574[][4];
extern void MIi_CpuCopyFast_01ff878c(const void *src, void *dest, u32 size);
extern fx32 FixedPointMultiply12(fx32 a, fx32 b);
extern u8 CountActiveStageEntries_020bcc38(BOOL primary);
extern int PickStageTarget_020bd7ec(int mode);
extern int PickNearbyTarget_020c0ee4(StageEntry *entries);
extern void SetStageEntryState_020c0e18(u8 entryIndex, int state);
extern int NextSharedRandom16Scaled_0202a9d0(unsigned int range);
extern int GetCommandEffectKind_020bebd0(int commandId);
extern void InvokeFieldModeOp2c4_02072e80(int commandId);

void StartQueuedItemCommand_020bed38(StageFieldCommand *command)
{
    StageWork *work = gMovieContextState_020bc4e0->stageWork;
    int id = command->id;
    int arg = command->arg;
    int action;
    int i;
    int target;

    switch (id) {
    case 0xe1:
        action = 6;
        break;
    case 0xe2:
        action = 7;
        break;
    case 0xe3:
        action = 8;
        break;
    case 0xe4:
        action = 9;
        break;
    case 0xe5:
        action = 0xc;
        break;
    case 0xe6:
        action = 0xf;
        break;
    case 0xe7:
        action = 0x12;
        break;
    case 0xe8:
        action = 0x13;
        break;
    case 0xe9:
        action = 0x14;
        break;
    case 0xea:
        action = 0x15;
        break;
    case 0xeb:
        action = 0x16;
        break;
    case 0xec:
        action = 0x17;
        break;
    }
    MIi_CpuCopyFast_01ff878c(&work->itemActionTable->actions[action], &work->itemActions[0], sizeof(StageEntryAction));
    work->itemActions[0].effect = id;
    work->itemActions[0].effectArg = arg;
    if (action == 9 || action == 0xc || action == 0xf) {
        if ((work->flags & 0x800) && work->entries[1].state != STAGE_ENTRY_OUT) {
            MIi_CpuCopyFast_01ff878c(&work->itemActionTable->actions[action + 1], &work->itemActions[1], sizeof(StageEntryAction));
        }
        if ((work->flags & 0x400) && work->entries[2].state != STAGE_ENTRY_OUT) {
            MIi_CpuCopyFast_01ff878c(&work->itemActionTable->actions[action + 2], &work->itemActions[2], sizeof(StageEntryAction));
        }
    }
    for (i = 0; i < 3; i++) {
        work->itemActions[i].altEffectCategory = work->itemActions[i].hitEffectCategory;
        work->itemActions[i].altEffectIndex = work->itemActions[i].hitEffectIndex;
        work->itemActions[i].altEffectAnimation = work->itemActions[i].hitEffectAnimation;
    }
    switch (id) {
    case 0xe1:
    case 0xe2:
    case 0xe3:
    case 0xe7:
    case 0xe8:
    case 0xe9:
    case 0xea:
        work->itemActions[0].power = FixedPointMultiply12(work->itemActions[0].power, gStageSingleItemArgPowerScales_020cf548[arg]);
        break;
    case 0xe4:
    case 0xe5:
    case 0xe6:
        work->itemActions[0].power = FixedPointMultiply12(work->itemActions[0].power, gStageGroupItemArgPowerScales_020cf534[arg]);
        work->itemActions[0].power =
            FixedPointMultiply12(work->itemActions[0].power, gStageGroupItemEntryCountPowerScales_020cf4d0[CountActiveStageEntries_020bcc38(TRUE) - 1]);
        break;
    case 0xeb:
        work->itemActions[0].power = FixedPointMultiply12(work->itemActions[0].power, gStageItemEbPowerScales_020cf490[arg]);
        break;
    case 0xec:
        break;
    }
    target = -1;
    switch (work->itemActions[0].targetKind) {
    case 0:
    case 1:
        target = PickStageTarget_020bd7ec(work->itemActions[0].targetKind);
        break;
    case 4:
        target = PickNearbyTarget_020c0ee4(work->entries);
        break;
    case 9:
        break;
    }
    switch (work->itemActions[0].effect) {
    case 0xe4:
    case 0xe5:
    case 0xe6:
        for (i = 0; i < work->primaryCount; i++) {
            if (work->entries[i].state != STAGE_ENTRY_OUT) {
                SetStageEntryState_020c0e18(i, 4);
                work->entries[i].actions[ITEM_ACTION] = work->itemActions[i];
                work->entries[i].actionIndex = ITEM_ACTION;
                work->entries[i].mainTarget = target;
            }
        }
        break;
    case 0xec:
        work->commandId = gStageRandomItemCommandChoices_020cf574[arg][NextSharedRandom16Scaled_0202a9d0((u16)(gStageRandomItemCommandCounts_020cf4c0[arg] * 1000)) / 1000];
        work->commandEffectKind = GetCommandEffectKind_020bebd0(work->commandId);
        switch (work->commandEffectKind) {
        case 7:
        case 8:
            work->commandEffectKind = 8;
        case 9:
            work->targetIndex = 0;
            break;
        }
        SetStageEntryState_020c0e18(0, 0xc);
        InvokeFieldModeOp2c4_02072e80(work->commandId);
        if (work->commandId == 0xcb) {
            work->flags |= STAGE_WORK_STOP_COMMANDS;
        }
        break;
    case 0xeb:
        SetStageEntryState_020c0e18(0, 4);
        work->entries[0].actions[ITEM_ACTION] = work->itemActions[0];
        work->entries[0].actionIndex = ITEM_ACTION;
        work->entries[0].mainTarget = 0;
        work->entries[0].actions[ITEM_ACTION].targetKind = 8;
        break;
    default:
        SetStageEntryState_020c0e18(0, 4);
        work->entries[0].actions[ITEM_ACTION] = work->itemActions[0];
        work->entries[0].actionIndex = ITEM_ACTION;
        work->entries[0].mainTarget = target;
        break;
    }
}
