#include "nitro/types.h"
#include "nitro/fx_types.h"

typedef struct TaggedValue {
    s16 tag;
    s16 unknown02;
    s32 value;
} TaggedValue;

typedef struct PropertyCommand {
    TaggedValue target;
    TaggedValue property;
    TaggedValue argument;
} PropertyCommand;

typedef struct PropertyActor {
    u8 unknown000[0x14];
    u8 animationState[0x11c - 0x14];
    u8 indexedBytes[0x1d0 - 0x11c];
    u8 sequencer[0x26c - 0x1d0];
    u32 motionFlags : 31;
    u32 motionHighBit : 1;
    u16 spawnArg;
    u8 unknown272[2];
    fx32 value274;
    u8 unknown278[8];
    u16 animationId;
    u8 animationState282;
    u8 animationState283;
    u8 unknown284[4];
    u16 flags288Low : 2;
    u16 mode288 : 2;
    u16 unknown288Bits4 : 7;
    u16 flag288Bit11 : 1;
    u16 unknown288Bit12 : 1;
    u16 flag288Bit13 : 1;
    u16 flag288Bit14 : 1;
    u16 flag288Bit15 : 1;
    u16 mode28a : 2;
    u16 state28a : 3;
    u16 toggles28a : 3;
    u16 flag28aBit8 : 1;
    u16 unknown28aBits9 : 7;
    u16 unknown28cBits0 : 14;
    u16 flag28cBit14 : 1;
    u16 unknown28cBit15 : 1;
    u8 unknown28e[0x29c - 0x28e];
    fx32 value29c;
    u8 unknown2a0[8];
    fx32 value2a8;
    fx32 value2ac;
    u8 unknown2b0[0x10];
    VecFx32 position;
    VecFx32 previousPosition;
    VecFx32 nextPosition;
    u8 unknown2e4;
    u8 value2e5;
    u8 unknown2e6[0x31c - 0x2e6];
    fx32 value31c;
    u8 drawPriority;
    u8 unknown321[0x32c - 0x321];
    fx32 value32c;
    fx32 value330;
    fx32 value334;
    u8 unknown338[0x368 - 0x338];
    fx32 value368;
    fx32 value36c;
    fx32 value370;
    u8 unknown374[0x398 - 0x374];
    s32 value398;
    fx32 value39c;
    u8 unknown3a0[8];
    u16 motionId;
} PropertyActor;

typedef struct PropertyEvent {
    u8 unknown00[4];
    u16 flags04Low : 4;
    u16 flag04Bit4 : 1;
    u16 unknown04Bits5 : 7;
    u16 flag04Bit12 : 1;
    u16 flag04Bit13 : 1;
    u16 unknown04Bits14 : 2;
    u16 flags06Low : 10;
    u16 flag06Bit10 : 1;
    u16 flag06Bit11 : 1;
    u16 unknown06Bits12 : 4;
    u8 unknown08[5];
    u8 value0d;
    u16 kind;
    u16 actorId;
    u16 objectId;
    u16 unknown14;
    u16 motionId;
    u16 unknown18;
    u16 tableId;
    u8 unknown1c[0x70 - 0x1c];
    fx32 value70;
    fx32 value74;
    u8 unknown78[0x1bc - 0x78];
    u16 linkedActorId;
} PropertyEvent;

typedef struct PropertyController {
    u8 unknown00[8];
    u16 lowFlags : 2;
    u16 flagBit2 : 1;
    u16 unknownBit3 : 1;
    u16 flagBit4 : 1;
    u16 unknownBits5 : 11;
    u16 eventId;
    s16 actorId;
} PropertyController;

typedef struct PropertyFieldContext {
    PropertyEvent *event;
    PropertyController *controller;
    PropertyActor *actor;
} PropertyFieldContext;

typedef struct StageSpawnSettings {
    u16 ownerId;
    u16 spawnArg;
    s32 scaledValue;
    fx32 value08;
    u16 objectId;
    u16 argument;
    u16 mode;
    u16 unknown12;
    void *name;
} StageSpawnSettings;

typedef struct StageMoveSettings {
    u16 animationId;
    u16 unknown02;
    VecFx32 target;
    VecFx32 direction;
    s32 frames;
    s32 extra;
    u32 unknown24;
    fx32 moveSpeed;
    fx32 speed;
    s32 actorSpeed;
    u32 unknown34;
    u16 motionId;
    u16 unknown3a;
    u16 column;
    u16 row;
    u32 unknown40;
    u16 aimMode;
    u16 unknown46;
    s32 pitchDegrees;
    s32 yawDegrees;
    u32 unknown50;
} StageMoveSettings;

typedef struct SpawnPoint {
    u32 flags;
    VecFx32 offset;
    fx32 spread;
    u32 unknown14;
    s32 angle;
    u32 unknown1c;
} SpawnPoint;

typedef struct PropertyManager {
    u8 unknown00000[0x18e5c];
    fx32 value18e5c;
    u8 unknown18e60[0x18];
    SpawnPoint points[2];
    StageSpawnSettings spawn;
    u16 spawnPending;
    u16 nearestCommand;
    u16 argument18ed4;
    u16 unknown18ed6;
    StageMoveSettings move;
    u8 fadeStart;
    u8 fadeEnd;
    u16 unknown18f2e;
    s32 fadeTimer;
    fx32 fadeDuration;
} PropertyManager;

typedef struct SpawnParams {
    u16 ownerId;
    u16 objectId;
    u16 spawnArg;
    u16 argument;
    u16 hasName : 1;
    u16 modeOne : 1;
    u16 modeTwo : 1;
    u16 unknownBits3 : 13;
    u16 unknown0a;
    void *name;
} SpawnParams;

typedef struct EventPacket {
    u8 unknown00[0xc];
    fx32 value;
    u8 unknown10[0x1e];
    u16 animationId;
    u8 unknown30[0x18];
} EventPacket;

typedef struct RewardParams {
    u16 unknown00;
    u16 unknown02;
    u16 unknown04;
    u16 unknown06;
    u16 count;
    u16 unknown0a;
} RewardParams;

typedef struct LinkMoveCommand {
    u16 mode;
    u16 animationId;
    u16 motionId;
    u16 unknown06;
    VecFx32 target;
    u8 unknown14[0xc];
    s32 frames;
    s32 extra;
    fx32 moveSpeed;
} LinkMoveCommand;

typedef struct PropertyMotion {
    u16 state;
    s16 track;
    VecFx32 first;
    VecFx32 second;
    VecFx32 third;
} PropertyMotion;

extern PropertyFieldContext gActiveFieldContext_020b56a4;
extern const VecFx32 gZeroVecFx32_02053438;
extern TaggedValue *ResolveTaggedValueRef_020b0374(void *thread, TaggedValue *value);
extern s32 TaggedValueToInt_020b0398(TaggedValue *value);
extern fx32 TaggedValueToFixed_020b03b0(TaggedValue *value);
extern PropertyManager *GetStageManager_0209c3c0(void);
extern PropertyEvent *ResolveEventRecordRef_020b0250(void *thread, int ref);
extern PropertyActor *ResolveStageActorRef_020b02b8(void *thread, int ref);
extern PropertyEvent *GetStageEventRecord_0209c0ec(u32 id);
extern PropertyActor *GetStageActor_0209c040(int id);
extern PropertyMotion *GetStageMotionRecord_0209c18c(u32 id);
extern void SetLinkedActorPartHidden_02091454(PropertyActor *actor, int part, BOOL hidden);
extern void SetWalkerActive_0209178c(PropertyActor *actor, int active);
extern s32 ResolveStageScriptCommandDataOffset_020b4aa4(void *thread, s32 offset);
extern void CacheActorNameIndex_02091c20(PropertyActor *actor, const char *name);
extern void SetActorFacingDegrees_02090f3c(PropertyActor *actor, int degrees);
extern void SetActorTiltDegrees_02090f70(PropertyActor *actor, int degrees);
extern void HandleSessionEffectEvent_0209cb64(int kind, fx32 value);
extern void SetBrightnessAndSyncMain_02029e7c(int brightness);
extern void IndexedBytes_SetAt10_02034050(void *container, int index, u8 value);
extern u16 GetLargeRecordIndex_0209c26c(PropertyActor *actor);
extern void func_01ff88c4(void *destination, u8 value, u32 size);
extern void MI_CpuFill8_01ff8830(void *destination, u32 value, u32 size);
extern int SpawnStageObjectActor_02096ae0(PropertyEvent *event, SpawnParams *params, VecFx32 *position);
extern PropertyController *GetStageController_0209c120(u32 id);
extern void UpdateActorController_020980fc(PropertyController *controller);
extern u16 FindNearestCommandEntry_02096a04(PropertyEvent *event, int kind);
extern void ResetGroupCommandState_02095880(PropertyEvent *event);
extern void StartStageEventEffect_02097b88(PropertyEvent *event);
extern void ReleaseEventLinkedEntries_02097c10(PropertyEvent *event);
extern void ApplyHitToEnemyGroup_020958f4(PropertyEvent *event, EventPacket *packet);
extern void PXI_Init_020958dc(PropertyEvent *event, u32 kind);
extern void *GetSmallTableEntry_0209c340(int id);
extern void TrySpawnFieldEffect_020664f0(int kind, int unknown, const VecFx32 *position, int option);
extern u32 random_next_scaled_0202aa04(u32 limit);
extern void SpawnRewardOrbs_02066514(RewardParams *params, const VecFx32 *position, int option);
extern void MoveLinkedActor_020afda8(PropertyEvent *event, int unused, u16 column, u16 row, LinkMoveCommand *command);
extern void BlendToAnimationTrack_0202f374(void *animation, u16 track, void *table, s16 index, int frame);
extern fx32 ApplyActorScaleFactors_02091818(PropertyActor *actor);
extern fx32 VEC_Mag_01ff9f28(const VecFx32 *vector);
extern fx32 FX_Div_01ff9c84(fx32 numerator, fx32 denominator);
extern void VEC_Add_01ff9e0c(const VecFx32 *a, const VecFx32 *b, VecFx32 *out);
extern void QueueStageEventRequestIfEmpty_02068968(int kind, int index);
extern void RunGridPathCommand_020a1740(PropertyEvent *event, int property);
extern void BindLinkSlotTable_020a132c(PropertyEvent *event, u32 index);
extern void ClaimSlot_020a130c(u32 *table, u32 slot);
extern void ReleaseSlot_020a131c(u32 *table, u32 slot);
extern void ForwardToFirstType11Entry_0208279c(u32 index, fx32 value);
extern void ClearSessionPackedBit_020645e8(u32 flag);
extern void SetSessionFlag_020645dc(u32 flag);
extern void RunOverrideTrack_020b4b9c(void *sequencer, u16 track);

#pragma opt_propagation off

s32 ScriptCmd_SetProperty_020b39d4(void *thread, PropertyCommand *command)
{
    EventPacket valuePacket;
    EventPacket copiedValuePacket;
    SpawnParams spawnParams;
    RewardParams rewards;
    LinkMoveCommand moveCommand;
    PropertyFieldContext savedContext;
    VecFx32 zero;
    TaggedValue *target = ResolveTaggedValueRef_020b0374(thread, &command->target);
    TaggedValue *property = ResolveTaggedValueRef_020b0374(thread, &command->property);
    TaggedValue *argument = ResolveTaggedValueRef_020b0374(thread, &command->argument);
    PropertyManager *manager = GetStageManager_0209c3c0();
    PropertyEvent *event = ResolveEventRecordRef_020b0250(thread, target->value);
    PropertyActor *actor = ResolveStageActorRef_020b02b8(thread, target->value);
    PropertyController *controller = gActiveFieldContext_020b56a4.controller;
    PropertyMotion *motion;
    u16 overrideTrack = 0;
    BOOL handled = FALSE;

    if (actor != NULL) {
        switch (property->value) {
        case 0xac:
            actor->flag288Bit11 = (u16)TaggedValueToInt_020b0398(argument);
            handled = TRUE;
            break;
        case 0x98:
            actor->value368 += TaggedValueToFixed_020b03b0(argument);
            handled = TRUE;
            break;
        case 0x99:
            actor->value36c += TaggedValueToFixed_020b03b0(argument);
            handled = TRUE;
            break;
        case 0x9a:
            actor->value370 += TaggedValueToFixed_020b03b0(argument);
            handled = TRUE;
            break;
        case 0x8d:
            SetLinkedActorPartHidden_02091454(actor, (u16)TaggedValueToInt_020b0398(argument), FALSE);
            handled = TRUE;
            break;
        case 0x8e:
            SetLinkedActorPartHidden_02091454(actor, (u16)TaggedValueToInt_020b0398(argument), TRUE);
            handled = TRUE;
            break;
        case 0xab:
            SetWalkerActive_0209178c(actor, TaggedValueToInt_020b0398(argument));
            handled = TRUE;
            break;
        case 0xa7:
            actor->flag28cBit14 = (u16)TaggedValueToInt_020b0398(argument);
            handled = TRUE;
            break;
        case 0xa5:
            CacheActorNameIndex_02091c20(actor, (const char *)ResolveStageScriptCommandDataOffset_020b4aa4(thread, argument->value));
            handled = TRUE;
            break;
        case 0xa4:
            actor->value2e5 = TaggedValueToInt_020b0398(argument);
            handled = TRUE;
            break;
        case 0x89:
            actor->mode288 = (u16)TaggedValueToInt_020b0398(argument);
            handled = TRUE;
            break;
        case 0x17:
            overrideTrack = argument->value;
            handled = TRUE;
            break;
        case 0x06:
            actor->spawnArg = TaggedValueToInt_020b0398(argument);
            handled = TRUE;
            break;
        case 0x7e:
            actor->value32c = TaggedValueToFixed_020b03b0(argument);
            handled = TRUE;
            break;
        case 0x7f:
            actor->value330 = TaggedValueToFixed_020b03b0(argument);
            handled = TRUE;
            break;
        case 0x6b:
            actor->value31c = TaggedValueToFixed_020b03b0(argument);
            handled = TRUE;
            break;
        case 0x7c:
            actor->drawPriority = TaggedValueToInt_020b0398(argument);
            handled = TRUE;
            break;
        case 0x7b:
            actor->value398 = TaggedValueToInt_020b0398(argument);
            handled = TRUE;
            break;
        case 0x7a:
            actor->value39c = TaggedValueToFixed_020b03b0(argument);
            handled = TRUE;
            break;
        case 0x6f:
            actor->flag28aBit8 = (u16)argument->value;
            handled = TRUE;
            break;
        case 0x6c:
            actor->animationId = TaggedValueToInt_020b0398(argument);
            handled = TRUE;
            break;
        case 0x69:
            actor->flag288Bit15 = (u16)TaggedValueToInt_020b0398(argument);
            handled = TRUE;
            break;
        case 0x1b:
            actor->mode28a = (u16)argument->value;
            handled = TRUE;
            break;
        case 0x13:
            actor->value29c = TaggedValueToFixed_020b03b0(argument);
            handled = TRUE;
            break;
        case 0x14:
            actor->value2ac = TaggedValueToFixed_020b03b0(argument);
            handled = TRUE;
            break;
        case 0x15:
            actor->value2a8 = TaggedValueToFixed_020b03b0(argument);
            handled = TRUE;
            break;
        case 0x30:
            actor->flag288Bit13 = (u16)argument->value;
            handled = TRUE;
            break;
        case 0x19:
            actor->motionFlags |= 1;
            handled = TRUE;
            break;
        case 0x34:
            actor->value334 = TaggedValueToFixed_020b03b0(argument);
            handled = TRUE;
            break;
        case 0x31: {
            int bits;
            if (argument->value != 0) {
                bits = actor->toggles28a | 1;
            } else {
                bits = actor->toggles28a & ~1;
            }
            actor->toggles28a = (u16)bits;
            handled = TRUE;
            break;
        }
        case 0x32: {
            int bits;
            if (argument->value != 0) {
                bits = actor->toggles28a | 2;
            } else {
                bits = actor->toggles28a & ~2;
            }
            actor->toggles28a = (u16)bits;
            handled = TRUE;
            break;
        }
        case 0x33: {
            int bits;
            if (argument->value != 0) {
                bits = actor->toggles28a | 4;
            } else {
                bits = actor->toggles28a & ~4;
            }
            actor->toggles28a = (u16)bits;
            handled = TRUE;
            break;
        }
        case 0x35:
            actor->motionId = argument->value;
            handled = TRUE;
            break;
        case 0x67:
            actor->flag288Bit14 = (u16)argument->value;
            handled = TRUE;
            break;
        case 0x58:
            SetActorFacingDegrees_02090f3c(actor, TaggedValueToFixed_020b03b0(argument));
            handled = TRUE;
            break;
        case 0x57:
            SetActorTiltDegrees_02090f70(actor, TaggedValueToFixed_020b03b0(argument));
            handled = TRUE;
            break;
        case 0x5b:
            actor->state28a = (u16)argument->value;
            handled = TRUE;
            break;
        case 0x5c:
            actor->mode28a = (u16)argument->value;
            handled = TRUE;
            break;
        case 0x5d:
            actor->value274 = TaggedValueToFixed_020b03b0(argument);
            handled = TRUE;
            break;
        case 0x5e:
            HandleSessionEffectEvent_0209cb64(2, TaggedValueToFixed_020b03b0(argument));
            handled = TRUE;
            break;
        case 0x66:
            SetBrightnessAndSyncMain_02029e7c(argument->value);
            handled = TRUE;
            break;
        case 0x92:
            IndexedBytes_SetAt10_02034050(actor->indexedBytes, 3, TaggedValueToInt_020b0398(argument));
            handled = TRUE;
            break;
        case 0x37:
            manager->spawn.scaledValue = argument->value << 12;
            handled = TRUE;
            break;
        case 0x38:
            manager->spawn.value08 = TaggedValueToFixed_020b03b0(argument);
            handled = TRUE;
            break;
        case 0x39:
            manager->spawn.argument = GetLargeRecordIndex_0209c26c(ResolveStageActorRef_020b02b8(thread, argument->value));
            handled = TRUE;
            break;
        case 0x3a:
            manager->spawn.name = (void *)ResolveStageScriptCommandDataOffset_020b4aa4(thread, argument->value);
            handled = TRUE;
            break;
        case 0x3b:
            manager->spawn.mode = argument->value;
            handled = TRUE;
            break;
        case 0x3c:
            manager->spawn.objectId = argument->value;
            handled = TRUE;
            break;
        case 0x36:
            manager->spawn.ownerId = argument->value;
            handled = TRUE;
            break;
        case 0x8c:
            manager->spawn.spawnArg = argument->value;
            handled = TRUE;
            break;
        case 0x3e:
            func_01ff88c4(&manager->spawn, 0, sizeof(manager->spawn));
            handled = TRUE;
            break;
        case 0x3f: {
            PropertyController *spawnedController;
            if (event == NULL && controller != NULL) {
                event = GetStageEventRecord_0209c0ec(controller->eventId);
            }
            func_01ff88c4(&spawnParams, 0, sizeof(spawnParams));
            spawnParams.objectId = manager->spawn.objectId;
            spawnParams.spawnArg = manager->spawn.spawnArg;
            spawnParams.argument = manager->spawn.argument;
            spawnParams.name = manager->spawn.name;
            spawnParams.hasName = spawnParams.name != NULL;
            spawnParams.modeOne = manager->spawn.mode == 1;
            spawnParams.modeTwo = manager->spawn.mode == 2;
            spawnParams.ownerId = manager->spawn.ownerId;
            spawnedController = GetStageController_0209c120(SpawnStageObjectActor_02096ae0(event, &spawnParams, NULL));
            if (spawnedController == NULL) {
                return 0;
            }
            UpdateActorController_020980fc(spawnedController);
            func_01ff88c4(&manager->spawn, 0, sizeof(manager->spawn));
            handled = TRUE;
            break;
        }
        case 0x41:
            manager->spawnPending = 1;
            handled = TRUE;
            break;
        case 0x42:
            manager->argument18ed4 = argument->value;
            handled = TRUE;
            break;
        case 0x40:
            manager->nearestCommand = TaggedValueToInt_020b0398(argument);
            if (manager->nearestCommand == 0) {
                manager->nearestCommand = FindNearestCommandEntry_02096a04(event, 1);
            }
            handled = TRUE;
            break;
        }
        if (handled) {
            goto runOverride;
        }
    }
    {
        if (controller != NULL) {
            switch (property->value) {
            case 0x97:
                controller->flagBit2 = (u16)TaggedValueToInt_020b0398(argument);
                handled = TRUE;
                break;
            case 0xa6:
                controller->flagBit4 = (u16)TaggedValueToInt_020b0398(argument);
                handled = TRUE;
                break;
            }
        }
        if (event != NULL) {
            if (event->motionId == 0) {
                return 0;
            }
            motion = GetStageMotionRecord_0209c18c((u16)event->motionId);
            switch (property->value) {
            case 0x12:
                event->flag04Bit12 = (u16)argument->value;
                handled = TRUE;
                break;
            case 0x6a:
                event->flag04Bit13 = (u16)argument->value;
                handled = TRUE;
                break;
            case 0x10:
                event->value0d = argument->value;
                handled = TRUE;
                break;
            case 0x0c:
                event->flag04Bit4 = (u16)argument->value;
                handled = TRUE;
                break;
            case 0x16:
                event->value70 = TaggedValueToFixed_020b03b0(argument);
                handled = TRUE;
                break;
            case 0x9c:
                event->flag06Bit11 = (u16)TaggedValueToInt_020b0398(argument);
                handled = TRUE;
                break;
            case 0x8a:
                ResetGroupCommandState_02095880(event);
                handled = TRUE;
                break;
            case 0x1e:
                StartStageEventEffect_02097b88(event);
                handled = TRUE;
                break;
            case 0x1f:
                ReleaseEventLinkedEntries_02097c10(event);
                handled = TRUE;
                break;
            case 0x72:
                func_01ff88c4(&valuePacket, 0, sizeof(valuePacket));
                valuePacket.animationId = actor->animationId;
                valuePacket.value = TaggedValueToFixed_020b03b0(argument);
                ApplyHitToEnemyGroup_020958f4(event, &valuePacket);
                handled = TRUE;
                break;
            case 0x80:
                PXI_Init_020958dc(event, (u16)(TaggedValueToInt_020b0398(argument)));
                handled = TRUE;
                break;
            case 0x84: {
                void *entry = GetSmallTableEntry_0209c340((u16)event->tableId);
                if (event != NULL && entry != NULL) {
                    if (event->kind == 0x2b) {
                        TrySpawnFieldEffect_020664f0(5, 0, &actor->position, 0);
                    } else if (event->kind == 0x3f) {
                        RewardParams *params = &rewards;
                        params->unknown00 = 0;
                        params->unknown02 = 0;
                        params->unknown04 = 0;
                        params->unknown06 = 0;
                        params->count = 0;
                        params->unknown0a = 0;
                        params->count = random_next_scaled_0202aa04(40) + 10;
                        SpawnRewardOrbs_02066514(params, &actor->position, 0);
                    } else {
                        event->flag06Bit10 = 1;
                    }
                }
                handled = TRUE;
                break;
            }
            case 0x54:
                manager->move.animationId = TaggedValueToInt_020b0398(argument);
                handled = TRUE;
                break;
            case 0x43:
                manager->move.aimMode = argument->value;
                handled = TRUE;
                break;
            case 0x47:
                manager->move.motionId = argument->value;
                handled = TRUE;
                break;
            case 0x44:
                manager->move.target.x = TaggedValueToFixed_020b03b0(argument);
                handled = TRUE;
                break;
            case 0x45:
                manager->move.target.y = TaggedValueToFixed_020b03b0(argument);
                handled = TRUE;
                break;
            case 0x46:
                manager->move.target.z = TaggedValueToFixed_020b03b0(argument);
                handled = TRUE;
                break;
            case 0x4b:
                manager->move.speed = TaggedValueToFixed_020b03b0(argument);
                handled = TRUE;
                break;
            case 0x4d:
                manager->move.frames = TaggedValueToFixed_020b03b0(argument);
                handled = TRUE;
                break;
            case 0x4e:
                manager->move.extra = TaggedValueToFixed_020b03b0(argument);
                handled = TRUE;
                break;
            case 0x52:
                manager->move.column = argument->value;
                handled = TRUE;
                break;
            case 0x53:
                manager->move.row = argument->value;
                handled = TRUE;
                break;
            case 0x4f:
                manager->move.moveSpeed = TaggedValueToFixed_020b03b0(argument);
                handled = TRUE;
                break;
            case 0x49:
                manager->move.pitchDegrees = TaggedValueToFixed_020b03b0(argument);
                handled = TRUE;
                break;
            case 0x4a:
                manager->move.yawDegrees = TaggedValueToFixed_020b03b0(argument);
                handled = TRUE;
                break;
            case 0x8f:
                manager->move.unknown34 = TaggedValueToFixed_020b03b0(argument);
                handled = TRUE;
                break;
            case 0x4c:
                manager->move.actorSpeed = TaggedValueToFixed_020b03b0(argument);
                handled = TRUE;
                break;
            case 0x55:
                func_01ff88c4(&manager->move, 0, sizeof(manager->move));
                handled = TRUE;
                break;
            case 0x56: {
                PropertyController *activeController = gActiveFieldContext_020b56a4.controller;
                if (event == NULL && activeController != NULL) {
                    event = GetStageEventRecord_0209c0ec(activeController->eventId);
                }
                MI_CpuFill8_01ff8830(&moveCommand, 0, sizeof(moveCommand));
                moveCommand.mode = manager->move.aimMode;
                moveCommand.motionId = manager->move.motionId;
                moveCommand.frames = manager->move.frames;
                moveCommand.extra = manager->move.extra;
                moveCommand.moveSpeed = manager->move.moveSpeed;
                moveCommand.animationId = manager->move.animationId;
                MoveLinkedActor_020afda8(event, 0, manager->move.column,
                                  manager->move.row, &moveCommand);
                handled = TRUE;
                break;
            }
            case 0x87:
                if (event->linkedActorId != 0) {
                    PropertyActor *linked = GetStageActor_0209c040((s16)event->linkedActorId);
                    if (linked != NULL) {
                        motion->state = 1;
                        motion->track = argument->value;
                        zero = gZeroVecFx32_02053438;
                        motion->first = zero;
                        motion->second = zero;
                        motion->third = zero;
                        linked->animationState282 = 0;
                        linked->animationState283 = 0;
                        BlendToAnimationTrack_0202f374(linked->animationState, 0, NULL,
                                              motion->track, 0);
                    }
                }
                handled = TRUE;
                break;
            case 0x88:
                if (event->linkedActorId != 0) {
                    PropertyActor *linked = GetStageActor_0209c040((s16)event->linkedActorId);
                    if (linked != NULL) {
                        fx32 scale = ApplyActorScaleFactors_02091818(linked);
                        if (scale != 0) {
                            actor->value29c = FX_Div_01ff9c84(VEC_Mag_01ff9f28(&motion->third), scale);
                        } else {
                            actor->value29c = 0;
                        }
                        VEC_Add_01ff9e0c(&actor->position, &motion->third, &actor->previousPosition);
                        actor->nextPosition = actor->previousPosition;
                    }
                }
                handled = TRUE;
                break;
            case 0x68:
                QueueStageEventRequestIfEmpty_02068968(0, event->objectId - 1);
                break;
            case 0x61:
                RunGridPathCommand_020a1740(event, (u16)property->value);
                break;
            case 0x62:
                RunGridPathCommand_020a1740(event, (u16)property->value);
                break;
            case 0x63:
                RunGridPathCommand_020a1740(event, (u16)property->value);
                break;
            case 0x74:
                BindLinkSlotTable_020a132c(event, (u16)argument->value);
                break;
            case 0x78:
                ClaimSlot_020a130c((u32 *)motion, argument->value);
                break;
            case 0x79:
                ReleaseSlot_020a131c((u32 *)motion, argument->value);
                break;
            case 0x90: {
                PropertyEvent *other = ResolveEventRecordRef_020b0250(thread, TaggedValueToInt_020b0398(argument));
                if (event != NULL && other != NULL) {
                    fx32 previous = event->value70;
                    event->value70 = other->value70;
                    event->value74 = other->value74;
                    if (event->kind == 0x3d && previous > 0 && event->value70 <= 0) {
                        func_01ff88c4(&copiedValuePacket, 0, sizeof(copiedValuePacket));
                        copiedValuePacket.value = event->value74;
                        event->value70 = 1;
                        ApplyHitToEnemyGroup_020958f4(event, &copiedValuePacket);
                    }
                }
                break;
            }
            case 0x96: {
                u32 index = random_next_scaled_0202aa04(4) & 3;
                ForwardToFirstType11Entry_0208279c(index, TaggedValueToFixed_020b03b0(argument));
                break;
            }
            case 0x93:
                if (TaggedValueToInt_020b0398(argument) != 0) {
                    SetSessionFlag_020645dc(0x3713);
                } else {
                    ClearSessionPackedBit_020645e8(0x3713);
                }
                break;
            case 0xa8:
                SetSessionFlag_020645dc(0x380b);
                break;
            }
            if (handled) {
                goto runOverride;
            }
        }
        if (manager != NULL) {
            switch (property->value) {
            case 0xa2:
                manager->points[0].flags = TaggedValueToInt_020b0398(argument);
                break;
            case 0xa3:
                manager->points[0].offset.x = TaggedValueToInt_020b0398(argument);
                break;
            case 0x1d:
                manager->value18e5c = TaggedValueToFixed_020b03b0(argument);
                break;
            case 0xa0:
                manager->fadeStart = 0;
                manager->fadeEnd = 16;
                manager->fadeTimer = 0;
                manager->fadeDuration = TaggedValueToFixed_020b03b0(argument);
                break;
            case 0xa1:
                manager->fadeStart = 16;
                manager->fadeEnd = 0;
                manager->fadeTimer = 0;
                manager->fadeDuration = TaggedValueToFixed_020b03b0(argument);
                break;
            }
        }
    }
runOverride:
    if (overrideTrack != 0) {
        savedContext = gActiveFieldContext_020b56a4;
        RunOverrideTrack_020b4b9c(actor->sequencer, overrideTrack);
        gActiveFieldContext_020b56a4 = savedContext;
    }
    return 0;
}
