#include "nitro/types.h"

typedef struct RecordGroupEntry {
    u8 id;
    u8 reserved01[7];
} RecordGroupEntry;

typedef struct RecordGroup {
    u8 reserved00;
    u8 entryCount;
    u8 reserved02[0x1e];
    RecordGroupEntry *entries;
} RecordGroup;

typedef struct RecordGroupTable {
    u8 groupCount;
    u8 reserved01[7];
    RecordGroup *groups[];
} RecordGroupTable;

typedef struct RecordGroupSelection {
    RecordGroupTable *table;
    u8 reserved04[9];
    s8 selectedGroup;
} RecordGroupSelection;

extern RecordGroupSelection *gFieldSceneEntryContext_020a046c;

BOOL FindRecordGroupByEntryId_02067f08(int itemId, int *outGroup)
{
    RecordGroupSelection *scene = gFieldSceneEntryContext_020a046c;

    for (int attempt = 0; attempt < 4; attempt++) {
        int selected = scene->selectedGroup;
        if (selected >= 0) {
            RecordGroup *group = scene->table->groups[selected];
            u8 count = group->entryCount;
            for (int item = 0; item < count; item++) {
                int entryId = group->entries[item].id;
                if (entryId == itemId) {
                    *outGroup = selected;
                    return TRUE;
                }
            }
        }
    }

    RecordGroupTable *table;
    RecordGroup *group;
    RecordGroupEntry *entries;
    int groupCount;
    int count;
    int index;
    int item;
    int entryId;

    table = scene->table;
    groupCount = table->groupCount;
    index = 0;
    for (; index < groupCount; index++) {
        group = table->groups[index];
        count = group->entryCount;
        item = 0;
        if (count > 0) {
            entries = group->entries;
            do {
                entryId = entries[item].id;
                if (entryId == itemId) {
                    *outGroup = index;
                    return TRUE;
                }
                item++;
            } while (item < count);
        }
    }
    return FALSE;
}
