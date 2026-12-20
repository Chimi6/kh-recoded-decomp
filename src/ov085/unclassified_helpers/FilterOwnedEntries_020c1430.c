#include "nitro/types.h"

typedef struct OwnedItemCategory {
    unsigned int reserved00;
    unsigned int category;
} OwnedItemCategory;

typedef struct OwnedItem {
    u16 total;
    u16 used;
    s16 recordId;
    u16 reserved06;
    OwnedItemCategory *categoryInfo;
} OwnedItem;

typedef struct OwnedEntryOrder {
    u8 reserved00[0xc];
    int order;
} OwnedEntryOrder;

typedef struct OwnedItemEntry {
    u8 *count;
    OwnedItem *item;
    OwnedEntryOrder *sortInfo;
} OwnedItemEntry;

typedef struct OwnedItemMenu {
    u8 reserved00[2];
    u8 useCatalog;
    u8 reserved03[9];
    int hasExtraTab;
    u8 reserved10[0x284 - 0x10];
    u8 catalogList[4];
    u8 reserved288[0x4e4c - 0x288];
    OwnedItemEntry ownedEntries[256];
    OwnedItemEntry *filteredEntries[256];
    unsigned int ownedCount;
    unsigned int filteredCount;
} OwnedItemMenu;

int CompareOwnedItemOrder_020c1420(const void *first, const void *second);

u16 FilterOwnedEntries_020c1430(OwnedItemMenu *menu, const unsigned int *categories, unsigned int categoryCount);

#if defined(__MWERKS__)

#define CATEGORY_BIT(category) (1UL << (category))

#else

#define CATEGORY_BIT(category) (((category) & 0xff) < 32 ? 1UL << ((category) & 0xff) : 0)

#endif

extern void qsort_02021c94(void *base, unsigned int count, unsigned int size,
                  int (*compare)(const void *, const void *));

u16 FilterOwnedEntries_020c1430(OwnedItemMenu *menu, const unsigned int *categories, unsigned int categoryCount)
{
    OwnedItemEntry *entry = menu->ownedEntries;
    u8 *output = (u8 *)menu->filteredEntries;
    unsigned int categoryMask = 0;
    unsigned int filteredCount = 0;
    unsigned int index;

    for (index = 0; index < categoryCount; index++) {
        categoryMask |= CATEGORY_BIT(categories[index]);
    }
    for (index = 0; index < menu->ownedCount; index++, entry++) {
        if (CATEGORY_BIT(entry->item->categoryInfo->category) & categoryMask) {

            *(OwnedItemEntry **)output = entry;
            output += sizeof(OwnedItemEntry *);
            filteredCount++;
        }
    }
    if (filteredCount > 1) {
        qsort_02021c94(menu->filteredEntries, filteredCount, sizeof(OwnedItemEntry *),
              CompareOwnedItemOrder_020c1420);
    }
    menu->filteredCount = filteredCount;
    return filteredCount;
}
