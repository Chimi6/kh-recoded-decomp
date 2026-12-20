#include "nitro/types.h"

typedef struct ResultsWork {
    u8 pad_0000[0x6d64];
    int itemCount;
    int itemBase;
    int extraPriceA;
    int extraPriceB;
    u8 pad_6d74[0x6d8c - 0x6d74];

    volatile int shopSection;
} ResultsWork;

typedef struct ResultsScreen {
    void *params;
    ResultsWork *work;
} ResultsScreen;

typedef struct ShopEntry {
    s16 itemId;
    u8 extraPriceA;
    u8 extraPriceB;
    u8 pad_04[8];
} ShopEntry;

extern ResultsScreen gResultsScreenPointersPrefix_020c0f80;
extern ShopEntry gResultsShopEntries_020bed4c[];

void SetupResultsShopList_020be328(void)
{
    int index = 0;
    int sections = 0;
    ResultsWork *work = gResultsScreenPointersPrefix_020c0f80.work;
    int count;

    while (sections != work->shopSection) {
        if (gResultsShopEntries_020bed4c[index].itemId == -1) {
            sections++;
        }
        index++;
    }
    count = 0;
    work->itemBase = index;
    gResultsScreenPointersPrefix_020c0f80.work->itemCount = 0;
    while (gResultsShopEntries_020bed4c[gResultsScreenPointersPrefix_020c0f80.work->itemBase + count].itemId != -1) {
        count++;
        gResultsScreenPointersPrefix_020c0f80.work->itemCount++;
    }
    gResultsScreenPointersPrefix_020c0f80.work->extraPriceA = gResultsShopEntries_020bed4c[gResultsScreenPointersPrefix_020c0f80.work->itemBase + count].extraPriceA;
    if (gResultsScreenPointersPrefix_020c0f80.work->extraPriceA > 0) {
        gResultsScreenPointersPrefix_020c0f80.work->itemCount++;
    }
    gResultsScreenPointersPrefix_020c0f80.work->extraPriceB = gResultsShopEntries_020bed4c[gResultsScreenPointersPrefix_020c0f80.work->itemBase + count].extraPriceB;
    if (gResultsScreenPointersPrefix_020c0f80.work->extraPriceB > 0) {
        gResultsScreenPointersPrefix_020c0f80.work->itemCount++;
    }
}
