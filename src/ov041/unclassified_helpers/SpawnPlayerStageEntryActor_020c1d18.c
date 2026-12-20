#include "nitro/types.h"
#include "nitro/fx_types.h"

#define RetainOrInitializeSharedRecord RetainOrInitializeSharedRecord_0202c80c
#define LoadResourceBlock LoadFileAllocFromHeapTail_0202c48c
#define RandomBelow NextSharedRandom16Scaled_0202a9d0
#define SetAnimationFrame SetModelAnimationFrameWithSingleWrap_01ffb2f8

typedef struct {
    void *header;
    u8 counter;
    u8 pad_05[3];
} MessageContainer;

typedef struct {
    u8 pad_000[0x14];
    u8 animState[0x24];
    void *modelResource;
    u8 pad_03c[0x50];
    void *model;
    u8 pad_090[0x5c];
    u8 animTable[0xe4];
    u8 slotId;
    u8 pad_1d1[3];
} ActorObject;

typedef struct {
    u8 kind;
    u8 pad_001[7];
    u32 flags;
    u8 pad_00c[0x150];
    ActorObject actor;
    MessageContainer *container;
} StageEntry;

typedef struct {
    ActorObject actor;
    int nodeIndex;
    u8 pad_1d8[0x34];
    MessageContainer container;
    u32 soundArc;
    StageEntry *owner;
} FollowerActor;

typedef struct {
    u8 pad_000[0x14];
    StageEntry *entries;
    u8 pad_018[0xe0];
    FollowerActor weapon;
    u8 pad_314[0x38];
    FollowerActor *shadow;
} StageWork;

typedef struct {
    u8 pad_00[0x10];
    u8 colorIndex;
    u8 pad_11[0xb];
    s16 soundIndex;
} OverlaySelectionRecord;

#define FX_F32_TO_FX32(x) ((fx32)(((x) > 0) ? ((x) * 4096.0f + 0.5f) : ((x) * 4096.0f - 0.5f)))
#define RECORD_KEY(header, counter) ((((u32)(header) + 0x8000) & 0xfffffc) << 7 | 0x80000000 | ((counter)++ & 0x1ff))

extern u8 *gMovieContextState_020bc4e0;
extern char sOv041_RpgPlSoSoP2_020cfa14[];
extern char sOv041_WeaponTg00_020cf750[];
extern char sOv041_RpgPlSoWeP2_020cfa24[];
extern const char gStageSpawnPlayerRootNodeName_020cf770[];
extern void UpdateStageEntryAnimation_020c21d5(void);
extern void DrawStageEntryModels_020c2305(void);
extern void DrawStagePrimaryModel_020c24bd(void);
extern void UpdateStageShadowActor_020c23cd(void);
extern void DrawTrackedStageShadow_020c2431(void);
extern int OS_SPrintf_02002428(char *dst, const char *fmt, ...);
extern void *NNSi_FndAllocFromDefaultHeap_0202a178(u32 size);
extern void NNSi_FndFreeFromDefaultHeap_0202a1c4(void *ptr);
extern void MIi_CpuClearFast_01ff8740(u32 value, void *dst, u32 size);
extern void *Msg_OpenContainerAndReadHeader_0202cc6c(const char *path, int kind, int flags);
extern u32 FindFreeSlotId_020c21b0(void);
extern void ActorEntry_Init_020357d8(int slot, void *entry, u16 group, const u8 *attributes, const void *shape, BOOL flag20,
                            s8 priority);
extern void ActorSlot_SetField1CCByIndex_02036a98(int index, u32 value);
extern void SetRecordSlotValue_02036a70(int index, u32 value);
extern void Obj_SetWord1CC_02036ab8(void *slot, u32 value);
extern void Obj_SetWord1C8_02036a90(void *slot, u32 value);
extern void *RetainOrInitializeSharedRecord(u32 key, int kind);
extern void *LoadResourceBlock(u32 key, int kind);
extern BOOL ApplyRecordTableEntry2_020358b0(int index, void *record, void *block, int kind);
extern void ActorSlot_PlaceAndLink_02035a18(void *slot, int anchor, const VecFx32 *offset);
extern void selectJointAnimationBlend_0202f2cc(void *state, int track, void *table, int blendIndex);
extern u32 RandomBelow(u32 range);
extern int *SetAnimationFrame(void *state, int track, fx32 frame);
extern void LoadStageActorModel_020c26b8(StageEntry *entry);
extern void InstallModelRenderCallback_020c2518(StageEntry *entry);
extern int FindResourceIndexByName_0201aafc(void *dict, const char *name);
extern OverlaySelectionRecord *GetOverlaySelectionRecord(u32 index);
extern BOOL InitSharedRecordThenTexture_0202e9ec(void *dst, void *src, u32 key, int flags);
extern void QueueSoundCommandForArc_0204d670(u32 archive);
extern void Model_SetAllPolygonIds_0201a8c0(void *model, int polygonID);
extern void LoadActorAnimation_020c36ec(StageEntry *entry);

#pragma push

#pragma optimization_level 2

void SpawnPlayerStageEntryActor_020c1d18(int index, u8 slot)
{
    char path[64];
    VecFx32 offset;
    u8 attributes[4];
    StageWork *work = *(StageWork **)(gMovieContextState_020bc4e0 + 0xb8);
    StageEntry *entry = (StageEntry *)((u8 *)work->entries + index * 0x4b4);
    ActorObject *actor = &entry->actor;
    MessageContainer *container;
    void *record;
    void *block;
    FollowerActor *shadow;
    void *weaponDict;
    void *shadowDict;

    offset.x = 0;
    offset.y = 0;
    offset.z = 0;
    if (slot == 0xff) {
        entry->flags &= ~1;
        attributes[0] = 0;
        OS_SPrintf_02002428(path, sOv041_RpgPlSoSoP2_020cfa14);
    }
    container = entry->container = NNSi_FndAllocFromDefaultHeap_0202a178(sizeof(MessageContainer));
    MIi_CpuClearFast_01ff8740(0, container, sizeof(MessageContainer));
    container->header = Msg_OpenContainerAndReadHeader_0202cc6c(path, 0x12, 0);
    entry->actor.slotId = FindFreeSlotId_020c21b0();
    ActorEntry_Init_020357d8(entry->actor.slotId, actor, 0, attributes, NULL, FALSE, 0x20);
    ActorSlot_SetField1CCByIndex_02036a98(entry->actor.slotId, (u32)UpdateStageEntryAnimation_020c21d5);
    SetRecordSlotValue_02036a70(entry->actor.slotId, (u32)DrawStageEntryModels_020c2305);
    record = RetainOrInitializeSharedRecord(RECORD_KEY(container->header, container->counter), 0x12);
    block = LoadResourceBlock(RECORD_KEY(container->header, container->counter), 0xf);
    ApplyRecordTableEntry2_020358b0(entry->actor.slotId, record, block, 0x12);
    NNSi_FndFreeFromDefaultHeap_0202a1c4(block);
    ActorSlot_PlaceAndLink_02035a18(actor, 0, &offset);
    selectJointAnimationBlend_0202f2cc(entry->actor.animState, 0, actor->animTable, 0);
    SetAnimationFrame(actor->animState, 0, FX_F32_TO_FX32((float)RandomBelow(30)));
    LoadStageActorModel_020c26b8(entry);
    InstallModelRenderCallback_020c2518(entry);

    work->weapon.owner = entry;
    weaponDict = NULL;
    if (actor->modelResource != NULL) {
        weaponDict = (u8 *)actor->modelResource + 0x40;
    }
    work->weapon.nodeIndex =
        weaponDict != NULL ? FindResourceIndexByName_0201aafc(weaponDict, sOv041_WeaponTg00_020cf750) : -1;
    actor = &work->weapon.actor;
    shadowDict = NULL;
    attributes[0] = 0;
    work->weapon.actor.slotId = FindFreeSlotId_020c21b0();
    ActorEntry_Init_020357d8(work->weapon.actor.slotId, actor, 0, attributes, NULL, FALSE, 0x20);
    Obj_SetWord1C8_02036a90(actor, (u32)DrawStagePrimaryModel_020c24bd);
    container = &work->weapon.container;
    work->weapon.container.header = Msg_OpenContainerAndReadHeader_0202cc6c(sOv041_RpgPlSoWeP2_020cfa24, 0x12, 0);
    container->counter = GetOverlaySelectionRecord(0)->colorIndex * 2;
    record = RetainOrInitializeSharedRecord(RECORD_KEY(work->weapon.container.header, container->counter), 0x12);
    block = LoadResourceBlock(RECORD_KEY(work->weapon.container.header, container->counter), 0xf);
    ApplyRecordTableEntry2_020358b0(work->weapon.actor.slotId, record, block, 0x12);
    NNSi_FndFreeFromDefaultHeap_0202a1c4(block);
    ActorSlot_PlaceAndLink_02035a18(actor, 0, &offset);
    container->counter = 0x16;
    InitSharedRecordThenTexture_0202e9ec(actor->animTable, actor->animState,
                                RECORD_KEY(work->weapon.container.header, container->counter), 0x12);
    selectJointAnimationBlend_0202f2cc(actor->animState, 0, actor->animTable, 0);
    work->weapon.soundArc = GetOverlaySelectionRecord(0)->soundIndex + 0x48;
    QueueSoundCommandForArc_0204d670(work->weapon.soundArc);

    work->shadow = NNSi_FndAllocFromDefaultHeap_0202a178(sizeof(FollowerActor));
    shadow = work->shadow;
    MIi_CpuClearFast_01ff8740(0, shadow, sizeof(FollowerActor));
    shadow->owner = entry;
    if (entry->actor.modelResource != NULL) {
        shadowDict = (u8 *)entry->actor.modelResource + 0x40;
    }
    shadow->nodeIndex = shadowDict != NULL ? FindResourceIndexByName_0201aafc(shadowDict, gStageSpawnPlayerRootNodeName_020cf770) : -1;
    attributes[0] = 0;
    shadow->actor.slotId = FindFreeSlotId_020c21b0();
    ActorEntry_Init_020357d8(shadow->actor.slotId, shadow, 0, attributes, NULL, FALSE, 0x20);
    Obj_SetWord1CC_02036ab8(shadow, (u32)UpdateStageShadowActor_020c23cd);
    Obj_SetWord1C8_02036a90(shadow, (u32)DrawTrackedStageShadow_020c2431);
    container->counter += (u8)(GetOverlaySelectionRecord(0)->colorIndex * 2);
    record = RetainOrInitializeSharedRecord(RECORD_KEY(container->header, container->counter), 0x12);
    block = LoadResourceBlock(RECORD_KEY(container->header, container->counter), 0xf);
    ApplyRecordTableEntry2_020358b0(shadow->actor.slotId, record, block, 0x12);
    NNSi_FndFreeFromDefaultHeap_0202a1c4(block);
    container->counter = 0x2d;
    InitSharedRecordThenTexture_0202e9ec(shadow->actor.animTable, shadow->actor.animState,
                                RECORD_KEY(container->header, container->counter), 0x12);
    selectJointAnimationBlend_0202f2cc(shadow->actor.animState, 0, shadow->actor.animTable, 0);
    Model_SetAllPolygonIds_0201a8c0(shadow->actor.model, 0x3f);
    ActorSlot_PlaceAndLink_02035a18(shadow, 0, &offset);
    LoadActorAnimation_020c36ec(entry);
}

#pragma pop
