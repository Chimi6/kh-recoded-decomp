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

#define STAGE_WORK_NO_TIMED_INPUT 4
#define STAGE_WORK_SKIP_CHANCE_B 0x10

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

#define STAGE_ENTRY_ENEMY 1
#define STAGE_ENTRY_HURT 0x10
#define STAGE_ENTRY_DODGED 0x20
#define STAGE_ENTRY_GUARDED 0x200
#define STAGE_ENTRY_GUARDING 0x400
#define STAGE_ENTRY_TURNED 0x2000
#define STAGE_ENTRY_PRESS_PANEL 0x10000
#define STAGE_ENTRY_FLAG_800 0x800
#define STAGE_ENTRY_VOICE_TOGGLE 0x400000
#define STAGE_ENTRY_ALT_VOICES 0x800000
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

#define YAW_TURNED 0x3ffc
#define YAW_FORWARD 0xc004

extern u32 IsEntryFlag2Set_020c2a24(StageEntry *entry);
extern BOOL MatchesEitherSlotId_020c2a04(StageEntry *entry, int animation);
extern void SetSceneEntryAnimation_020c278c(StageEntry *entry, int animation, int blend, int reset);
extern BOOL UpdateStageEntryMove_020c352c(StageEntry *entry, fx32 step);
extern void SetEntryState_020c304c(StageEntry *entry, int state);
extern void PlayStageSound_020bcf2c(int seqArcNo, int index, BOOL checked);
extern void GetEntryPosition_020c2b14(VecFx32 *position, StageEntry *entry);
extern void MoveStageEntryTo_020c34f4(StageEntry *entry, const VecFx32 *destination, fx32 duration, fx32 pause);

static inline VecFx32 PositionOf(StageEntry *entry)
{
    VecFx32 position;

    GetEntryPosition_020c2b14(&position, entry);
    return position;
}

void StageEntryStateWaiting_020c56a0(u8 entryIndex)
{
    StageWork *work = gMovieContextState_020bc4e0->stageWork;
    StageEntry *entry = &work->entries[entryIndex];

    switch (entry->stateStep) {
    case 0:
        if (!IsEntryFlag2Set_020c2a24(entry) && !MatchesEitherSlotId_020c2a04(entry, entry->idleAnimation) &&
            !(entry->flags & STAGE_ENTRY_TURNED)) {
            if (entry->flags & STAGE_ENTRY_ENEMY) {
                SetSceneEntryAnimation_020c278c(entry, entry->idleAnimation, 0, 0);
            } else if (!(work->flags & 0x100)) {
                SetSceneEntryAnimation_020c278c(entry, entry->idleAnimation, 0, 0);
            }
        }
        if (!UpdateStageEntryMove_020c352c(entry, work->frameStep)) {
            break;
        }
        if ((entry->flags & STAGE_ENTRY_FLAG_800) && MatchesEitherSlotId_020c2a04(entry, entry->idleAnimation)) {
            entry->flags &= ~STAGE_ENTRY_FLAG_800;
            SetEntryState_020c304c(entry, 3);
            return;
        }
        if (!(entry->flags & STAGE_ENTRY_ENEMY)) {
            if (work->flags & STAGE_WORK_NO_TIMED_INPUT) {
                if (!(work->flags & STAGE_WORK_SKIP_CHANCE_B)) {
                    if (entry->slot.node.yaw != YAW_TURNED && !(entry->slot.flags & STAGE_SLOT_FACING_LOCKED)) {
                        entry->slot.node.yaw = YAW_TURNED;
                        entry->slot.node.flags |= STAGE_MODEL_USE_YAW;
                    }
                    if (MatchesEitherSlotId_020c2a04(entry, entry->idleAnimation) || !IsEntryFlag2Set_020c2a24(entry)) {
                        SetSceneEntryAnimation_020c278c(entry, entry->stepAnimation, 0, 0);
                    }
                    entry->flags |= STAGE_ENTRY_TURNED;
                } else {
                    if (!(entry->slot.flags & STAGE_SLOT_FACING_LOCKED)) {
                        entry->slot.node.yaw = YAW_FORWARD;
                        entry->slot.node.flags |= STAGE_MODEL_USE_YAW;
                    }
                    if (MatchesEitherSlotId_020c2a04(entry, entry->stepAnimation) || !IsEntryFlag2Set_020c2a24(entry)) {
                        SetSceneEntryAnimation_020c278c(entry, entry->idleAnimation, 0, 0);
                    }
                    entry->flags &= ~STAGE_ENTRY_TURNED;
                }
            } else if (work->flags & 0x100) {
                if (entry->slot.node.yaw != YAW_TURNED && !(entry->slot.flags & STAGE_SLOT_FACING_LOCKED)) {
                    entry->slot.node.yaw = YAW_TURNED;
                    entry->slot.node.flags |= STAGE_MODEL_USE_YAW;
                }
                if (MatchesEitherSlotId_020c2a04(entry, entry->idleAnimation) || !IsEntryFlag2Set_020c2a24(entry)) {
                    SetSceneEntryAnimation_020c278c(entry, entry->stepAnimation, 0, 0);
                }
                entry->flags |= STAGE_ENTRY_TURNED;
            } else if (entry->flags & STAGE_ENTRY_TURNED) {
                if (!(entry->slot.flags & STAGE_SLOT_FACING_LOCKED)) {
                    entry->slot.node.yaw = YAW_FORWARD;
                    entry->slot.node.flags |= STAGE_MODEL_USE_YAW;
                }
                SetSceneEntryAnimation_020c278c(entry, entry->idleAnimation, 0, 0);
                entry->flags &= ~STAGE_ENTRY_TURNED;
            }
        }
        if (!(entry->flags & STAGE_ENTRY_GUARDING) && !(entry->flags & STAGE_ENTRY_HURT) &&
            !(entry->flags & STAGE_ENTRY_DODGED)) {
            break;
        }
        if ((entry->flags & STAGE_ENTRY_GUARDING) && (entry->flags & STAGE_ENTRY_PRESS_PANEL)) {
            SetSceneEntryAnimation_020c278c(entry, entry->guardAnimation, 0, 0);
        }
        entry->stateStep++;
    case 1:
        entry->stateStep++;
    case 2:
        if (entry->flags & STAGE_ENTRY_GUARDING) {
            if (!(entry->flags & STAGE_ENTRY_HURT) && !(entry->flags & STAGE_ENTRY_DODGED) && IsEntryFlag2Set_020c2a24(entry)) {
                break;
            }
            if (!IsEntryFlag2Set_020c2a24(entry)) {
                SetSceneEntryAnimation_020c278c(entry, entry->idleAnimation, 0, 0);
            }
        }
        entry->stateStep++;
    case 3:
        if (!(entry->flags & STAGE_ENTRY_HURT) && !(entry->flags & STAGE_ENTRY_DODGED)) {
            break;
        }
        entry->stateStep++;
    case 4:
        if (!(entry->flags & STAGE_ENTRY_GUARDED)) {
            if (entry->flags & STAGE_ENTRY_HURT) {
                SetSceneEntryAnimation_020c278c(entry, entry->hurtAnimation, 0, 1);
                if (entry->flags & STAGE_ENTRY_ENEMY) {
                    if (entry->kind == 0x17) {
                        if (entry->flags & STAGE_ENTRY_VOICE_TOGGLE) {
                            PlayStageSound_020bcf2c(0x44, 0, TRUE);
                            entry->flags &= ~STAGE_ENTRY_VOICE_TOGGLE;
                        } else {
                            PlayStageSound_020bcf2c(0x44, 5, TRUE);
                            entry->flags |= STAGE_ENTRY_VOICE_TOGGLE;
                        }
                    } else if (entry->flags & STAGE_ENTRY_ALT_VOICES) {
                        if (entry->flags & STAGE_ENTRY_VOICE_TOGGLE) {
                            PlayStageSound_020bcf2c(entry->voiceSeqArc, entry->altHurtVoices[1], TRUE);
                            entry->flags &= ~STAGE_ENTRY_VOICE_TOGGLE;
                        } else {
                            PlayStageSound_020bcf2c(entry->voiceSeqArc, entry->altHurtVoices[0], TRUE);
                            entry->flags |= STAGE_ENTRY_VOICE_TOGGLE;
                        }
                    } else if (entry->flags & STAGE_ENTRY_VOICE_TOGGLE) {
                        PlayStageSound_020bcf2c(entry->voiceSeqArc, entry->hurtVoices[1], TRUE);
                        entry->flags &= ~STAGE_ENTRY_VOICE_TOGGLE;
                    } else {
                        PlayStageSound_020bcf2c(entry->voiceSeqArc, entry->hurtVoices[0], TRUE);
                        entry->flags |= STAGE_ENTRY_VOICE_TOGGLE;
                    }
                } else if (entry->flags & STAGE_ENTRY_VOICE_TOGGLE) {
                    PlayStageSound_020bcf2c(entry->voiceSeqArc, entry->hurtVoices[1], TRUE);
                    entry->flags &= ~STAGE_ENTRY_VOICE_TOGGLE;
                } else {
                    PlayStageSound_020bcf2c(entry->voiceSeqArc, entry->hurtVoices[0], TRUE);
                    entry->flags |= STAGE_ENTRY_VOICE_TOGGLE;
                }
            } else if (!(entry->flags & STAGE_ENTRY_ENEMY)) {
                VecFx32 position = PositionOf(entry);

                position.x += FX32_ONE;
                MoveStageEntryTo_020c34f4(entry, &position, 2 * FX32_ONE, 15 * FX32_ONE);
            }
        } else if (entry->flags & STAGE_ENTRY_HURT) {
            if (!MatchesEitherSlotId_020c2a04(entry, entry->guardAnimation)) {
                SetSceneEntryAnimation_020c278c(entry, entry->guardAnimation, 0, 0);
            }
        } else if (!(entry->flags & STAGE_ENTRY_ENEMY)) {
            VecFx32 position = PositionOf(entry);

            position.x += FX32_ONE;
            MoveStageEntryTo_020c34f4(entry, &position, 2 * FX32_ONE, 15 * FX32_ONE);
        }
        entry->stateStep++;
    case 5:
        entry->stateStep = 0;
        entry->flags &= ~STAGE_ENTRY_GUARDING;
        entry->flags &= ~STAGE_ENTRY_HURT;
        entry->flags &= ~STAGE_ENTRY_DODGED;
        entry->flags &= ~STAGE_ENTRY_GUARDED;
        break;
    }
}
