typedef unsigned char u8;

typedef unsigned short u16;

typedef unsigned int u32;

typedef signed char s8;

typedef short s16;

typedef int s32;

typedef int BOOL;

typedef int fx32;

#define TRUE 1
#define FALSE 0

typedef struct WidgetPoint {
    int x, y;
} WidgetPoint;

#pragma opt_propagation on

#pragma opt_common_subs off

typedef struct WidgetPositionRecord {
    unsigned char unknown00[0xc];
    int id;
    unsigned char unknown10[4];
    int recordIds[2];
    unsigned char unknown1c[0x18];
    WidgetPoint position;
    WidgetPoint offset;
} WidgetPositionRecord;

WidgetPoint *GetWidgetPosition(void *context, WidgetPositionRecord *widget);

void SetWidgetPosition(void *context, const WidgetPositionRecord *widget,
                       const WidgetPoint *input, int mode);

WidgetPoint *ResolveWidgetPositionComponents(void *context,
                                            WidgetPositionRecord *widget,
                                            WidgetPoint *out, int mode);

enum {
    RECORD_SELECTION_GROUP_COUNT = 22,
    RECORD_SELECTION_GROUP_CAPACITY = 16
};

typedef struct RecordSelectionView {
    WidgetPoint position;
    WidgetPoint offset;
    WidgetPoint scale;
    void *selection;
    s32 recordIds[RECORD_SELECTION_GROUP_COUNT];
    u8 objSlots[RECORD_SELECTION_GROUP_COUNT][RECORD_SELECTION_GROUP_CAPACITY];
    u8 recordSlots[RECORD_SELECTION_GROUP_COUNT][RECORD_SELECTION_GROUP_CAPACITY];
    u8 priorities[RECORD_SELECTION_GROUP_COUNT][RECORD_SELECTION_GROUP_CAPACITY];
    u8 counts[RECORD_SELECTION_GROUP_COUNT];
    u8 basePriority;
    struct {
        u8 mode : 2;
        u8 flag2 : 1;
        u8 visible : 1;
        u8 flag4 : 1;
        u8 flag5 : 1;
        u8 flag6 : 1;
        u8 flag7 : 1;
    } flags;
} RecordSelectionView;

void BuildSelectionViewRecords_02067c10(void *manager, RecordSelectionView *view);

typedef struct RecordIconOffset {
    fx32 x;
    fx32 y;
} RecordIconOffset;

typedef struct RecordCategoryIconEntry {
    s16 firstEntry;
    s8 entryCount;
    s8 xOffset;
    s8 yOffset;
    u8 reserved05;
} RecordCategoryIconEntry;

extern const RecordCategoryIconEntry gMenuRecordIconLayouts_0206af5c[816];

void GetRecordCategoryIconOffset(int category, int index, RecordIconOffset *out);

extern const u16 gMenuRecordCategoryFlagBitOffsets_0206adb4[21];

int GetCategoryDisplayRecordId(int category, int oneBasedIndex, int includeLocked);

typedef struct AvatarArchiveHeader {
    u16 signature;
    u16 countAndFlags;
    u32 mode;
    u32 fileStart;
    u32 dataOffset;
} AvatarArchiveHeader;

typedef struct AvatarEntryName {
    s8 text[8];
} AvatarEntryName;

extern const u16 gMenuCategory12VariantFilter_0206adde[23];
extern char sOv002_WxcAvtFormat02dP2_0206c448[];
extern int OS_SPrintf_02002428(char *buffer, const char *format, ...);
extern AvatarArchiveHeader *Msg_OpenContainerAndReadHeader_0202cc6c(
    const char *path, u32 mode, BOOL allocFromEnd);
extern int PXI_Init_0204f00c(void *manager, u32 imageKey);
extern int PXI_Init_0204f0b4(void *manager, int animation, int image);
extern void Slot_SetMode2Bit_0204f480(void *manager, int record, int mode);
extern void SetIndexedRecordPriority_0204f178(void *manager, int record, int priority);
extern void IndexedRecord_SetPair_0204f13c(void *manager, int record, WidgetPoint *position);
extern void SlotTable_SetEntryPair_0204f35c(void *manager, int record, int xScale, int yScale);
extern void IndexedRecords_SetFlag2_0204f378(void *manager, int record, int visible);
extern int ZeroHalfThenFree_0202cd78(void *allocation);

#define VIEW_FIELD_OFFSET(member) ((u32)&((RecordSelectionView *)0)->member)

void BuildSelectionViewRecords_02067c10(void *manager, RecordSelectionView *view)
{
    WidgetPoint position;
    char path[32];
    u8 *groupSlots;
    int firstEntry;
    int entryCount;
    int restricted;
    int visible;
    fx32 scale;
    AvatarArchiveHeader *archive;
    int mode;
    u32 imageKey;
    int group;
    int image;
    int category;
    int i;
    int alternate;
    int record;
    int recordId;
    int created;
    s8 priority;
    AvatarEntryName *entries;
    u8 recordPriority;
    int archiveId;
    int archiveEntryCount;
    int tableIndex;
    const RecordCategoryIconEntry *layout;
    u16 paddedCount;

    mode = view->flags.mode;
    visible = view->flags.visible;
    position.x = view->position.x + view->offset.x;
    position.y = view->position.y + view->offset.y;
    scale = 0x1000;

    for (group = 0; group < RECORD_SELECTION_GROUP_COUNT; group++) {
        recordId = view->recordIds[group];
        archiveId = recordId / 10000;
        category = archiveId - 1;
        if (category < 0 || category >= 20)
            continue;

        if (view->flags.flag2) {
            if (category == 12) {

                if (((const u8 *)gMenuCategory12VariantFilter_0206adde)[recordId % 10000] != 0)
                    continue;
            } else if (category != 11 && category != 17 && category >= 6) {
                continue;
            }
        }

        OS_SPrintf_02002428(path, sOv002_WxcAvtFormat02dP2_0206c448, archiveId);
        archive = Msg_OpenContainerAndReadHeader_0202cc6c(path, 16, FALSE);
        alternate = FALSE;
        restricted = FALSE;
        archiveEntryCount = archive->countAndFlags & 0x1ff;
        tableIndex = gMenuRecordCategoryFlagBitOffsets_0206adb4[category];
        tableIndex += recordId % 10000;
        if (category == 5)
            tableIndex--;
        layout = &gMenuRecordIconLayouts_0206af5c[tableIndex];
        firstEntry = layout->firstEntry;
        entryCount = layout->entryCount;

        paddedCount = ((archiveEntryCount + 1) / 2) * 2;
        entries = (AvatarEntryName *)((u8 *)archive + sizeof(*archive)
                    + paddedCount * 2 + archiveEntryCount * 4);

        if (view->flags.flag2) {
            if (category == 0) {
                alternate = TRUE;
            } else if (category == 17) {
                restricted = TRUE;
            }
        } else if (view->flags.flag4) {
            if (category == 17 || view->flags.flag5) {
                scale = 0x910;
            } else if (category == 0) {
                if (view->flags.flag6)
                    alternate = TRUE;
                else
                    scale = 0x910;
            }
        }
        if (alternate) {
            firstEntry += 4;
            entryCount = 1;
        }

        created = 0;
        i = 0;
        entries += firstEntry;
        if (entryCount > 0) {

            imageKey = ((((u32)archive + 0x8000) & 0x00fffffc) << 7) | 0x80000000;

            groupSlots = (u8 *)view + group * sizeof(view->objSlots[0]);
            do {
                priority = (entries->text[6] & 0xf) * 10 + (entries->text[7] & 0xf);
                if (!restricted || (priority >= 51 && priority < 70)) {
                    image = PXI_Init_0204f00c(manager,
                                imageKey | ((firstEntry + i) & 0x1ff));
                    record = PXI_Init_0204f0b4(manager, 0, image);
                    recordPriority = view->basePriority - priority;
                    Slot_SetMode2Bit_0204f480(manager, record, mode);
                    SetIndexedRecordPriority_0204f178(manager, record, recordPriority);
                    IndexedRecord_SetPair_0204f13c(manager, record, &position);
                    SlotTable_SetEntryPair_0204f35c(manager, record, scale, scale);
                    if (!visible)
                        IndexedRecords_SetFlag2_0204f378(manager, record, FALSE);
                    groupSlots[created + VIEW_FIELD_OFFSET(objSlots)] = image;
                    groupSlots[created + VIEW_FIELD_OFFSET(recordSlots)] = record;
                    groupSlots[created + VIEW_FIELD_OFFSET(priorities)] = priority;
                    created++;
                }
                i++;
                entries++;
            } while (i < entryCount);
        }
        view->counts[group] = created;
        ZeroHalfThenFree_0202cd78(archive);
    }
    view->scale.x = scale;
    view->scale.y = scale;
}
