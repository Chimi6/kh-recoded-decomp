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

#define STAGE_TARGET_ONE 0
#define STAGE_TARGET_COLUMN 1
#define STAGE_TARGET_ALL 4
#define STAGE_TARGET_ONE_PRIMARY 7
#define STAGE_TARGET_ALL_PRIMARY 8
#define STAGE_TARGET_FIELD_MENU 10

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

#define PAD_KEY_RIGHT 0x0010
#define PAD_KEY_LEFT 0x0020
#define PAD_KEY_UP 0x0040
#define PAD_KEY_DOWN 0x0080
#define PAD_BUTTON_L 0x0200

extern u16 gPadHeldAndPrevious_020604fc;
extern u16 gPadPressedStorage_02060500;
extern StageEntry *FindStageEntryBySceneSlot_020c0ea0(int sceneSlot);
extern void PlayStageSound_020bcf2c(int seqArcNo, int index, BOOL checked);
extern void ReleaseCommandMarkers_020bec30(void);
extern u8 CountActiveStageEntries_020bcc38(BOOL primary);
extern StageMarker *ShowStageMarker_020bcf4c(int listIndex, const VecFx32 *position, BOOL persistent);
extern void UpdateMarkerScreenPosition_020bd01c(StageMarker *marker, const VecFx32 *world);
extern BOOL TryCycleFieldMenuCursor_02077e68(void);
extern BOOL TryEnterFieldMenuState3_02077ef4(void);
extern s32 GetFieldMenuListMode_02078494(void);
extern void SetFieldMenuMode_02078360(int mode, int arg);

#define SLOT_IN_FIGHT(slot)                                                                                          \
    (FindStageEntryBySceneSlot_020c0ea0(slot) != NULL && FindStageEntryBySceneSlot_020c0ea0(slot)->state != STAGE_ENTRY_OUT)

static inline VecFx32 *SlotObjectPosition(u32 *object)
{
    return (VecFx32 *)((u8 *)object + 0xa8);
}

void MoveTargetCursor_020be458(int source)
{
    StageWork *work = gMovieContextState_020bc4e0->stageWork;
    int kind;
    BOOL single = FALSE;
    int count;
    u8 previousSlot = work->targetSlot;
    int i;
    int markers;
    int startSlot = previousSlot;

    switch (source) {
    case 0:
        kind = work->itemActions[0].targetKind;
        break;
    case 1:
        kind = work->commandEffectKind;
        break;
    }
    switch (kind) {
    case STAGE_TARGET_ONE:
        if (gPadPressedStorage_02060500 & PAD_KEY_UP) {
            do {
                if (work->targetSlot % 3 == 0) {
                    work->targetSlot += 2;
                } else {
                    work->targetSlot -= 1;
                }
            } while (!SLOT_IN_FIGHT(work->targetSlot));
        } else if (gPadPressedStorage_02060500 & PAD_KEY_DOWN) {
            do {
                if (work->targetSlot % 3 == 2) {
                    work->targetSlot -= 2;
                } else {
                    work->targetSlot += 1;
                }
            } while (!SLOT_IN_FIGHT(work->targetSlot));
        } else if (gPadPressedStorage_02060500 & PAD_KEY_LEFT) {

            int column = previousSlot % 3;

            do {
                if (work->targetSlot / 3 == 3) {
                    work->targetSlot -= 6;
                } else {
                    work->targetSlot += 3;
                }
                if (!SLOT_IN_FIGHT(work->targetSlot)) {

                    int slot;
                    int start;

                    if (column == 0) {
                        start = work->targetSlot / 3 * 3;
                        for (slot = start; slot < start + 3; slot++) {
                            if (slot / 3 != start / 3) {
                                slot -= 3;
                            }
                            if (SLOT_IN_FIGHT(slot)) {
                                work->targetSlot = slot;
                                break;
                            }
                        }
                    } else if (column == 2) {
                        start = work->targetSlot / 3 * 3 + 2;
                        for (slot = start; slot > start - 3; slot--) {
                            if (slot / 3 != start / 3) {
                                slot += 3;
                            }
                            if (SLOT_IN_FIGHT(slot)) {
                                work->targetSlot = slot;
                                break;
                            }
                        }
                    } else {
                        start = work->targetColumn + work->targetSlot / 3 * 3;
                        for (slot = start; slot < start + 3; slot++) {
                            if (slot / 3 != start / 3) {
                                slot -= 3;
                            }
                            if (SLOT_IN_FIGHT(slot)) {
                                work->targetSlot = slot;
                                break;
                            }
                        }
                    }
                }
            } while (!SLOT_IN_FIGHT(work->targetSlot));
            if (column != 1) {
                work->targetColumn = column;
            }
        } else if (gPadPressedStorage_02060500 & PAD_KEY_RIGHT) {

            int column = previousSlot % 3;

            do {
                if (work->targetSlot / 3 == 1) {
                    work->targetSlot += 6;
                } else {
                    work->targetSlot -= 3;
                }
                if (!SLOT_IN_FIGHT(work->targetSlot)) {

                    int slot;
                    int start;

                    if (column == 0) {
                        start = work->targetSlot / 3 * 3;
                        for (slot = start; slot < start + 3; slot++) {
                            if (slot / 3 != start / 3) {
                                slot -= 3;
                            }
                            if (SLOT_IN_FIGHT(slot)) {
                                work->targetSlot = slot;
                                break;
                            }
                        }
                    } else if (column == 2) {
                        start = work->targetSlot / 3 * 3 + 2;
                        for (slot = start; slot > start - 3; slot--) {
                            if (slot / 3 != start / 3) {
                                slot += 3;
                            }
                            if (SLOT_IN_FIGHT(slot)) {
                                work->targetSlot = slot;
                                break;
                            }
                        }
                    } else {
                        start = work->targetColumn + work->targetSlot / 3 * 3;
                        for (slot = start; slot < start + 3; slot++) {
                            if (slot / 3 != start / 3) {
                                slot -= 3;
                            }
                            if (SLOT_IN_FIGHT(slot)) {
                                work->targetSlot = slot;
                                break;
                            }
                        }
                    }
                }
            } while (!SLOT_IN_FIGHT(work->targetSlot));
            if (column != 1) {
                work->targetColumn = column;
            }
        }
        break;
    case STAGE_TARGET_COLUMN:

        if (gPadPressedStorage_02060500 & PAD_KEY_UP) {
            do {
                for (i = 0; i < 3; i++) {
                    work->targetSlot += 3;
                    if (work->targetSlot >= 12) {
                        work->targetSlot -= 9;
                    }
                    if (SLOT_IN_FIGHT(work->targetSlot)) {
                        break;
                    }
                }
            } while (!SLOT_IN_FIGHT(work->targetSlot));
        } else if (gPadPressedStorage_02060500 & PAD_KEY_DOWN) {
            do {
                for (i = 0; i < 3; i++) {
                    work->targetSlot += 3;
                    if (work->targetSlot >= 12) {
                        work->targetSlot -= 9;
                    }
                    if (SLOT_IN_FIGHT(work->targetSlot)) {
                        break;
                    }
                }
            } while (!SLOT_IN_FIGHT(work->targetSlot));
        }
        break;
    case STAGE_TARGET_ONE_PRIMARY:
        if (gPadPressedStorage_02060500 & PAD_KEY_UP) {
            do {
                if (work->targetSlot % 3 == 0) {
                    work->targetSlot += 2;
                } else {
                    work->targetSlot -= 1;
                }
            } while (!SLOT_IN_FIGHT(work->targetSlot));
        } else if (gPadPressedStorage_02060500 & PAD_KEY_DOWN) {
            do {
                if (work->targetSlot % 3 == 2) {
                    work->targetSlot -= 2;
                } else {
                    work->targetSlot += 1;
                }
            } while (!SLOT_IN_FIGHT(work->targetSlot));
        }
        break;
    case 2:
    case 3:
    case STAGE_TARGET_ALL:
    case 5:
    case 6:
    case STAGE_TARGET_ALL_PRIMARY:
    case 9:
        break;
    case STAGE_TARGET_FIELD_MENU:
        if (gPadPressedStorage_02060500 & PAD_BUTTON_L) {
            work->stateTimer = 1;
        } else if (gPadHeldAndPrevious_020604fc & PAD_BUTTON_L) {
            if (gPadPressedStorage_02060500 & PAD_KEY_DOWN) {
                TryEnterFieldMenuState3_02077ef4();
                work->stateTimer = 2;
            } else if (gPadPressedStorage_02060500 & PAD_KEY_UP) {
                TryCycleFieldMenuCursor_02077e68();
                work->stateTimer = 2;
            } else if (GetFieldMenuListMode_02078494() == 0 && (gPadPressedStorage_02060500 & PAD_KEY_RIGHT)) {
                SetFieldMenuMode_02078360(1, 1);
                work->stateTimer = 2;
            } else if (GetFieldMenuListMode_02078494() == 1 && (gPadPressedStorage_02060500 & PAD_KEY_LEFT)) {
                SetFieldMenuMode_02078360(0, 1);
                work->stateTimer = 2;
            }
        } else if (work->stateTimer == 1) {
            work->stateTimer = 0;
            TryEnterFieldMenuState3_02077ef4();
        }
        break;
    }
    if (work->targetSlot != startSlot) {
        PlayStageSound_020bcf2c(0, 0, FALSE);
    }
    ReleaseCommandMarkers_020bec30();
    switch (kind) {
    case STAGE_TARGET_ALL:
        count = 0;
        if (CountActiveStageEntries_020bcc38(FALSE) > 1) {
            if (!(work->frameCounter & 1)) {
                for (i = 0; i < work->entryCount; i++) {
                    StageEntry *entry = &work->entries[i];

                    if ((entry->flags & STAGE_ENTRY_ENEMY) && entry->state != STAGE_ENTRY_OUT) {
                        VecFx32 position = entry->slot.node.position;

                        work->commandMarkers[count++] = ShowStageMarker_020bcf4c(3, &position, TRUE);
                    }
                }
            }
        } else {
            single = TRUE;
        }
        break;
    case STAGE_TARGET_ALL_PRIMARY:
        if (CountActiveStageEntries_020bcc38(TRUE) > 1) {
            if (!(work->frameCounter & 1)) {
                count = 0;
                for (i = 0; i < work->entryCount; i++) {
                    StageEntry *entry = &work->entries[i];

                    if (!(entry->flags & STAGE_ENTRY_ENEMY) && entry->state != STAGE_ENTRY_OUT) {
                        VecFx32 position = entry->slot.node.position;

                        work->commandMarkers[count++] = ShowStageMarker_020bcf4c(3, &position, TRUE);
                    }
                }
            }
        } else {
            single = TRUE;
        }
        break;
    case STAGE_TARGET_COLUMN:
        count = 0;
        for (i = 0; i < work->entryCount; i++) {
            if ((work->entries[i].flags & STAGE_ENTRY_ENEMY) && work->entries[i].state != STAGE_ENTRY_OUT &&
                work->entries[i].column ==
                    work->entries[FindStageEntryBySceneSlot_020c0ea0(work->targetSlot)->index].column) {
                count++;
            }
        }
        if (count > 1) {
            if (!(work->frameCounter & 1)) {
                markers = 0;
                for (i = 0; i < work->entryCount; i++) {
                    StageEntry *entry = &work->entries[i];

                    if ((entry->flags & STAGE_ENTRY_ENEMY) && entry->state != STAGE_ENTRY_OUT &&
                        entry->column == work->entries[FindStageEntryBySceneSlot_020c0ea0(work->targetSlot)->index].column) {
                        VecFx32 position = entry->slot.node.position;

                        work->commandMarkers[markers++] = ShowStageMarker_020bcf4c(3, &position, TRUE);
                    }
                }
            }
        } else {
            single = TRUE;
        }
        break;
    default:
        single = TRUE;
        break;
    }
    if (single) {
        if (work->commandMarkers[0] == NULL) {
            VecFx32 position =
                *SlotObjectPosition(&work->entries[FindStageEntryBySceneSlot_020c0ea0(work->targetSlot)->index].slot.flags);

            work->commandMarkers[0] = ShowStageMarker_020bcf4c(3, &position, TRUE);
        }
        switch (work->targetSlot) {
        case 0:
            UpdateMarkerScreenPosition_020bd01c(work->commandMarkers[0], SlotObjectPosition(&work->entries[1].slot.flags));
            return;
        case 1:
            UpdateMarkerScreenPosition_020bd01c(work->commandMarkers[0], &work->entries[0].slot.node.position);
            return;
        default:
            UpdateMarkerScreenPosition_020bd01c(
                work->commandMarkers[0],
                SlotObjectPosition(&work->entries[FindStageEntryBySceneSlot_020c0ea0(work->targetSlot)->index].slot.flags));
            return;
        }
    }
}
