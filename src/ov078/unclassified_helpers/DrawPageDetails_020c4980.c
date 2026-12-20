#include "nitro/types.h"

typedef struct PageSlot {
    s16 recordId;
    u8 level;
    u8 rank;
} PageSlot;

typedef struct PageTableEntry {
    u8 reserved00[2];
    PageSlot details[3];
    PageSlot headers[3];
} PageTableEntry;

typedef struct PageMenu {
    void *buffers[3];
    int messageView[3];
    int headerMessageView[3];
    void *nodes[8];
    u8 reserved44[0xc];
    u8 charBuffer[0x580];
    int cursor;
    int page;
} PageMenu;

void DrawPageDetails_020c4980(PageMenu *menu);

typedef struct RecordSlotPair0Entry {
    u8 reserved00[0x40];
    const char *name;
    u8 reserved44[4];
} RecordSlotPair0Entry;

extern u32 gPageMenuLineLayoutPrefix_020c5004[];
extern u32 gPageEmptyText_020c5198[];
extern u16 gPageNameRankFormat_020c519c[];
extern u16 gPageLevelFormat_020c51a8[];
extern u16 gRankGlyphCodepoints_02055fd4[];
extern u8 *GetPageTableEntry_02052124(u32 index);
extern BOOL IsGlobalPackedBitSet_02027304(int bit);
extern u32 ReadGlobalPackedBits_02027348(u32 bit, u32 width);
extern void *GetPackedFileEntry_020ba2a8(int *view, int index);
extern int GetGridTableValue_02051f48(int row, int column);
extern RecordSlotPair0Entry *GetRecordSlotPair0Entry_02051ec8(s32 index);
extern void *OS_SNPrintf_0202e080(char *dst, u32 length, const char *format, ...);
extern void DrawLayoutLine_020c4c2c(PageMenu *menu, int line, const void *text, const void *suffix);

void DrawPageDetails_020c4980(PageMenu *menu)
{
    u32 cursor = menu->cursor;
    PageTableEntry *entry = (PageTableEntry *)GetPageTableEntry_02052124(cursor);
    int extra = IsGlobalPackedBitSet_02027304(cursor + 0xa01);
    int count;
    int limit;
    int i;
    u16 suffix[4];
    u16 text[50];
    PageSlot *slot;
    RecordSlotPair0Entry *record;

    count = ReadGlobalPackedBits_02027348(cursor * 2 + 0x9f7, 2);
    count = (u32)(extra != 0) + count;
    limit = ReadGlobalPackedBits_02027348(0xf38, 4);
    if (limit > 5) {
        limit = 5;
    }
    if ((s32)cursor >= limit) {
        gPageMenuLineLayoutPrefix_020c5004[1 * 9 + 7] = 4;
        DrawLayoutLine_020c4c2c(menu, 1, GetPackedFileEntry_020ba2a8(menu->messageView, 2), NULL);
        gPageMenuLineLayoutPrefix_020c5004[1 * 9 + 7] = 2;
    } else {
        DrawLayoutLine_020c4c2c(menu, 1, (void *)GetGridTableValue_02051f48(cursor, -1), NULL);
    }
    extra = IsGlobalPackedBitSet_02027304(cursor + 0xa01);
    int unlocked = ReadGlobalPackedBits_02027348(cursor * 2 + 0x9f7, 2);
    if ((u32)(extra != 0) + unlocked == 0) {
        goto locked;
    }
    limit = ReadGlobalPackedBits_02027348(0xf38, 4);
    if (limit > 5) {
        limit = 5;
    }
    if ((s32)cursor >= limit) {
locked:
        gPageMenuLineLayoutPrefix_020c5004[2 * 9 + 7] = 4;
        DrawLayoutLine_020c4c2c(menu, 2, GetPackedFileEntry_020ba2a8(menu->messageView, 2), NULL);
        gPageMenuLineLayoutPrefix_020c5004[2 * 9 + 7] = 2;
        DrawLayoutLine_020c4c2c(menu, 3, gPageEmptyText_020c5198, NULL);
        DrawLayoutLine_020c4c2c(menu, 4, gPageEmptyText_020c5198, NULL);
        return;
    }
    for (i = 0; i < count; ++i) {
        slot = &entry->details[i];
        record = GetRecordSlotPair0Entry_02051ec8(slot->recordId);
        OS_SNPrintf_0202e080((char *)text, 50, (const char *)gPageNameRankFormat_020c519c,
                           record->name, gRankGlyphCodepoints_02055fd4[slot->rank]);
        text[49] = 0;
        if (slot->level != 0) {
            OS_SNPrintf_0202e080((char *)suffix, 4, (const char *)gPageLevelFormat_020c51a8, slot->level);
            suffix[3] = 0;
        } else {
            suffix[0] = 0;
        }
        DrawLayoutLine_020c4c2c(menu, i + 2, text, suffix);
    }
    for (; count < 3; ++count) {
        DrawLayoutLine_020c4c2c(menu, count + 2, gPageEmptyText_020c5198, NULL);
    }
}
