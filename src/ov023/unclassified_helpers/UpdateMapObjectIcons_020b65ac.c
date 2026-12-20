#include "nitro/types.h"
#include "nitro/fx_types.h"

#pragma optimization_level 4

#pragma opt_common_subs on

#pragma opt_propagation on

#pragma opt_lifetimes on

typedef struct MapPoint {
    fx32 x;
    fx32 y;
} MapPoint;

typedef struct MenuAnimSlot {
    int slot;
    int sequence;
} MenuAnimSlot;

typedef struct MapDrawEntry MapDrawEntry;

typedef struct MapDrawList {
    MapDrawEntry *head;
    MapDrawEntry *tail;
    u16 count;
    u16 linkOffset;
} MapDrawList;

struct MapDrawEntry {
    MapDrawEntry *next;
    MapDrawEntry *previous;
    unsigned int unknown_08;
    MapPoint position;
    int distance;
    int sequence;
    u8 priority;
    u8 unknown_1d[3];
};

typedef struct MapMenu {
    u8 unknown_00[0x20];
    int tileScale;
    u8 unknown_24[0x50 - 0x24];
    int originX;
    int originY;
    u8 renderer[0x64a4 - 0x58];
    MenuAnimSlot icons[121];
    int scratchCount;
    int paletteIndex;
    MapDrawList drawList;
    MapDrawEntry drawPool[64];
    int poolCapacity;
    int poolUsed;
    MapDrawEntry scratch[121];
    u8 unknown_7fa8[0x7fb4 - 0x7fa8];
    BOOL distanceShown;
} MapMenu;

typedef struct MapObjectDescriptor {
    u8 unknown_00[0x7d];
    u8 kind;
} MapObjectDescriptor;

typedef struct MapObject MapObject;

struct MapObject {
    void *unknown_00;
    MapObject *next;
    MapObjectDescriptor *descriptor;
    u8 unknown_0c[0x3b - 0xc];
    u8 lowKind : 4;
    u8 mapKind : 4;
    u8 unknown_3c[0x4e - 0x3c];
    u16 flags;
};

typedef struct MapNodeDescriptor {
    u8 unknown_00[0x5a];
    u8 kind;
} MapNodeDescriptor;

typedef struct MapNode MapNode;

struct MapNode {
    MapNode *next;
    MapNodeDescriptor *descriptor;
    u8 unknown_08[0x30 - 8];
    u16 flags;
};

typedef struct EventTargetInfo {
    u16 id;
    u16 isPartner : 1;
    u16 isLocked : 1;
    u16 isScripted : 1;
    u16 isHidden : 1;
    u16 isVisible : 1;
    u16 reserved : 11;
    u16 kind;
    u16 unknown_06;
    VecFx32 position;
    int width;
    int height;
    int displayWidth;
    int displayHeight;
} EventTargetInfo;

extern void NNS_FndInitList_0201288c(MapDrawList *, u16);
extern MapDrawEntry *NNS_FndGetNextListObject_02012a38(MapDrawList *, MapDrawEntry *);
extern MapObject *GetFieldObjectListHead_0207f08c(void);
extern BOOL UpdateMapTargetDistance_020b6364(MapMenu *, MapObject *);
extern BOOL IsObjectFlagClear_0207f7a4(MapObject *);
extern VecFx32 *FieldObject_GetPosition_0207f810(MapObject *);
extern void WorldToMapPosition_020b60d4(MapMenu *, MapPoint *, const VecFx32 *);
extern BOOL IsMapPointInBounds_020b6110(const MapPoint *);
extern void ChangeMenuAnimSequence_020b5b28(void *, MenuAnimSlot *, int, unsigned int);
extern void IndexedRecords_SetFlag2_0204f378(void *, int, int);
extern void IndexedRecord_SetPair_0204f13c(void *, int, const MapPoint *);
extern int ForwardToActiveServiceWithResult_02087928(void);
extern BOOL GetStageEventTargetInfo_02087960(unsigned int, EventTargetInfo *);
extern int FindNextActiveStageEventIfActive_02087944(int);
extern VecFx32 *GetManagedActorPosition_0206dc4c(int);
extern MapNode *GetFieldEntryListHead_0208723c(void);
extern u16 GetActiveFieldEntryListCount_0208761c(void);
extern BOOL IsNodeFlagBitClear_020872b8(MapNode *);
extern BOOL GetPanelBlockFlag200_020a3490(MapNode *);
extern int Object_GetKindValue_0208744c(MapNode *);
extern int GetObjectPosition_02086504(MapNode *, VecFx32 *);
extern void StartDistanceSqrt_020b613c(const MapPoint *, const MapPoint *);
extern MapDrawEntry *AllocDrawEntry_020b6460(MapMenu *, int, const MapPoint *, u8);
extern void MI_CpuCopy8_01ff89a8(const void *, void *, unsigned int);

void UpdateMapObjectIcons_020b65ac(MapMenu *menu)
{
    VecFx32 positions[64];
    EventTargetInfo info;
    MapPoint iconPoint;
    MapPoint playerPoint;
    MapPoint point;
    int iconCount;
    void *renderer;
    int variant;
    int sequence;
    int eventId;
    VecFx32 *playerPosition;
    u8 priority;
    int count;
    MapNode *node;
    int overflow;
    MapObject *object;
    int kind;
    VecFx32 *objectPosition;
    int i;
    MapDrawEntry *entry;

    renderer = menu->renderer;
    NNS_FndInitList_0201288c(&menu->drawList, 0);
    iconCount = 0;
    variant = menu->tileScale == 1 ? 0 : 1;
    menu->distanceShown = FALSE;
    for (object = GetFieldObjectListHead_0207f08c(); object;) {
        if (object->descriptor->kind == 3) {
            if (!UpdateMapTargetDistance_020b6364(menu, object)) {
                goto finish;
            }
            object = object->next;
            continue;
        }
        if (!IsObjectFlagClear_0207f7a4(object) || !(object->flags & 0x20)) {
            goto advanceObject;
        }
        kind = object->mapKind;
        objectPosition = FieldObject_GetPosition_0207f810(object);

        switch (kind) {
        case 0:
        case 8:
            sequence = -1;
            break;
        case 1:
            sequence = 10;
            priority = 5;
            break;
        case 2:
            sequence = 8;
            priority = 5;
            break;
        case 3:
            sequence = 14;
            priority = 6;
            break;
        case 4:
            sequence = 22;
            priority = 7;
            break;
        case 5:
            sequence = 26;
            priority = 8;
            break;
        case 6:
            sequence = 12;
            priority = 3;
            break;
        case 7:
            sequence = 6;
            priority = 4;
            break;
        }
        if (sequence >= 0 && objectPosition) {
            WorldToMapPosition_020b60d4(menu, &iconPoint, objectPosition);
            if (IsMapPointInBounds_020b6110(&iconPoint)) {
                ChangeMenuAnimSequence_020b5b28(renderer, &menu->icons[iconCount], sequence + variant, priority);
                IndexedRecords_SetFlag2_0204f378(renderer, menu->icons[iconCount].slot, 1);
                IndexedRecord_SetPair_0204f13c(renderer, menu->icons[iconCount].slot, &iconPoint);
                iconCount++;
            }
        }
advanceObject:
        object = object->next;
    }
    eventId = ForwardToActiveServiceWithResult_02087928();
    while (eventId) {
        if (!GetStageEventTargetInfo_02087960(eventId, &info)) {
            eventId = FindNextActiveStageEventIfActive_02087944(eventId);
            continue;
        }
        if (info.isVisible) {
            eventId = FindNextActiveStageEventIfActive_02087944(eventId);
            continue;
        }
        if (info.isPartner == 1) {
            sequence = 12;
            priority = 3;
        } else {
            sequence = 6;
            priority = 4;
        }
        WorldToMapPosition_020b60d4(menu, &iconPoint, &info.position);
        if (IsMapPointInBounds_020b6110(&iconPoint)) {
            ChangeMenuAnimSequence_020b5b28(renderer, &menu->icons[iconCount], sequence + variant, priority);
            IndexedRecords_SetFlag2_0204f378(renderer, menu->icons[iconCount].slot, 1);
            IndexedRecord_SetPair_0204f13c(renderer, menu->icons[iconCount].slot, &iconPoint);
            iconCount++;
        }
        eventId = FindNextActiveStageEventIfActive_02087944(eventId);
    }
    overflow = 0;
    playerPosition = GetManagedActorPosition_0206dc4c(0);
    node = GetFieldEntryListHead_0208723c();
    if (!playerPosition) {
        goto finish;
    }
    menu->scratchCount = iconCount;
    WorldToMapPosition_020b60d4(menu, &playerPoint, playerPosition);
    if (GetActiveFieldEntryListCount_0208761c() - (121 - menu->scratchCount) >= 0) {
        overflow = GetActiveFieldEntryListCount_0208761c() - (121 - menu->scratchCount);
    }
    menu->poolCapacity = overflow;
    menu->poolUsed = 0;
    for (; node; node = node->next) {
        int nodeSequence;
        if (!IsNodeFlagBitClear_020872b8(node) || !(node->flags & 0x10)) {
            continue;
        }
        switch (node->descriptor->kind) {
        case 1:
            if (GetPanelBlockFlag200_020a3490(node)) {
                nodeSequence = 22;
                priority = 7;
            } else {
                nodeSequence = 20;
                priority = 8;
            }
            break;
        case 2:
            nodeSequence = 24;
            priority = 9;
            break;
        case 3:
            nodeSequence = 24;
            priority = 9;
            break;
        case 5:
        case 9:
            kind = Object_GetKindValue_0208744c(node);
            if (kind == 12 || kind == 13 || kind == 14 || kind == 15 || kind == 10 || kind == 1) {
                nodeSequence = 22;
                priority = 7;
            } else if (kind == 0 || kind == 16 || kind == 11 || kind == 3) {
                nodeSequence = 20;
                priority = 8;
            } else {
                nodeSequence = 24;
                priority = 9;
            }
            break;
        default:
            nodeSequence = 20;
            priority = 8;
            break;
        }
        count = GetObjectPosition_02086504(node, positions);
        for (i = 0; i < count; i++) {
            if (nodeSequence < 0) {
                continue;
            }
            WorldToMapPosition_020b60d4(menu, &point, &positions[i]);
            if (!IsMapPointInBounds_020b6110(&point)) {
                continue;
            }
            StartDistanceSqrt_020b613c(&playerPoint, &point);
            entry = AllocDrawEntry_020b6460(menu, (int)&playerPoint, &point, priority);
            if (entry) {
                entry->sequence = nodeSequence + variant;
            }
        }
    }
    if (menu->scratchCount < 121) {
        for (entry = NNS_FndGetNextListObject_02012a38(&menu->drawList, 0); entry;
             entry = NNS_FndGetNextListObject_02012a38(&menu->drawList, entry)) {
            MI_CpuCopy8_01ff89a8(entry, &menu->scratch[menu->scratchCount], sizeof(MapDrawEntry));
            menu->scratchCount++;
        }
    }
    for (i = iconCount; i < menu->scratchCount; i++) {
        entry = &menu->scratch[iconCount];
        ChangeMenuAnimSequence_020b5b28(renderer, &menu->icons[iconCount], entry->sequence, entry->priority);
        IndexedRecords_SetFlag2_0204f378(renderer, menu->icons[iconCount].slot, 1);
        IndexedRecord_SetPair_0204f13c(renderer, menu->icons[iconCount].slot, &entry->position);
        iconCount++;
    }
    for (; iconCount < 121; iconCount++) {
        IndexedRecords_SetFlag2_0204f378(renderer, menu->icons[iconCount].slot, 0);
    }
finish:
    return;
}
