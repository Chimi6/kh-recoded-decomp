#include "nitro/types.h"

typedef struct RecordEntry {
    u16 kind : 2;
    u16 variant : 3;
    u16 levelProgress : 11;
    u16 active : 1;
    u16 level : 7;
    u16 category : 8;
} RecordEntry;

typedef struct ItemDef {
    u32 handle;
    u32 category;
    u8 unknown08[0x10];
    u16 sortKey;
} ItemDef;

typedef struct ItemStock {
    u16 total;
    u16 used;
    s16 recordIndex;
    u8 unknown06[2];
    ItemDef *def;
} ItemStock;

typedef struct ItemList {
    ItemStock stocks[0x200];
    ItemStock records[600];
    ItemStock *filtered[0x458];
    u16 filteredCount;
    u8 ready;
    u8 unknown4583;
    u32 categoryMask;
} ItemList;

extern void InitItemListEntries_020c5fd4(ItemList *list);
extern RecordEntry *GetActiveRecordEntryOrNull_02029548(int index);
extern void qsort_02021c94(void *base, u32 count, u32 width,
    int (*compare)(const void *left, const void *right));
extern int ItemList_CompareStock_020c5f64(const void *left, const void *right);

void ItemList_ApplyCategoryFilter_020c642c(ItemList *list, const u32 *categories, u32 categoryCount, BOOL invert)
{
    ItemStock **out = list->filtered;
    u32 categoryMask = 0;

    if (!list->ready) {
        InitItemListEntries_020c5fd4(list);
    }
    if (categoryCount == 0) {
        ItemStock *stock = list->records;
        u32 recordMask = 12;
        if (invert) {
            recordMask = ~recordMask;
        }
        list->filteredCount = 0;
        for (u32 index = 0; index < 600; ++index, ++stock) {
            RecordEntry *record = GetActiveRecordEntryOrNull_02029548((u16)index);
            if (record != NULL && stock->def->sortKey < 9999 && stock->total != 0) {
                u16 category = (u16)record->category;
                u16 entryStride = sizeof(ItemStock);
                category = (u8)category;
                int byteOffset = entryStride * category;
                ItemStock *baseStock = (ItemStock *)((u8 *)list->stocks + byteOffset);
                if ((recordMask & (1u << baseStock->def->category)) && record->variant != 0) {
                    *out++ = stock;
                    ++list->filteredCount;
                }
            }
        }
        qsort_02021c94(list->filtered, list->filteredCount, sizeof(ItemStock *), ItemList_CompareStock_020c5f64);
        return;
    }
    for (u32 index = 0; index < categoryCount; ++index) {
        categoryMask |= 1u << categories[index];
    }
    if (invert) {
        categoryMask = ~categoryMask;
    }
    list->filteredCount = 0;
    if (list->categoryMask & categoryMask) {
        if (categoryMask & ~12u) {
            ItemStock *stock = list->stocks;
            for (u32 index = 0; index < 0x200; ++index, ++stock) {
                if (index > 0x7f && stock->total != 0 && stock->def->sortKey < 9999 &&
                    ((1u << stock->def->category) & categoryMask)) {
                    *out++ = stock;
                    ++list->filteredCount;
                }
            }
        }
        if (categoryMask & 12) {
            ItemStock *stock = list->records;
            for (u32 index = 0; index < 600; ++index, ++stock) {
                RecordEntry *record = GetActiveRecordEntryOrNull_02029548((u16)index);
                if (record != NULL && stock->def->sortKey < 9999 && stock->total != 0) {
                    u16 category = (u16)record->category;
                    u16 entryStride = sizeof(ItemStock);
                    category = (u8)category;
                    int byteOffset = entryStride * category;
                    ItemStock *baseStock = (ItemStock *)((u8 *)list->stocks + byteOffset);
                    if (categoryMask & (1u << baseStock->def->category)) {
                        *out++ = stock;
                        ++list->filteredCount;
                    }
                }
            }
        }
        qsort_02021c94(list->filtered, list->filteredCount, sizeof(ItemStock *), ItemList_CompareStock_020c5f64);
    }
}
