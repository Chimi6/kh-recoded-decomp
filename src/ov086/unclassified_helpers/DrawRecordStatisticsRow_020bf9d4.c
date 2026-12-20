#include "nitro/types.h"

typedef struct RecordMenuMessages {
    u32 reserved00;
    u32 entryCount;
    u8 *entries;
} RecordMenuMessages;

typedef struct RecordPageMenu {
    RecordMenuMessages messages;
    u8 textLayer[0x128];
    int pageIndex;
    u8 reserved138[4];
    int stepCount;
} RecordPageMenu;

typedef struct RecordRowMessageIds {
    u32 ids[4];
} RecordRowMessageIds;

extern const RecordRowMessageIds gRecordRowLabelMessageIds_020c2138;
extern const RecordRowMessageIds gRecordRankMessageIds_020c2118;
extern const u32 gRecordStepCounterBitOffsets_020c219c[2][4];
extern const u32 gRecordPageCounterBitOffsets_020c22b0[8][4];
extern u16 gRecordStatisticNumberFormat_020c2fc8[4];

void DrawRecordStatisticsRow_020bf9d4(RecordPageMenu *menu, int row);

extern u32 ReadSessionPackedBits_02064574(int bitOffset, u32 bitCount);
extern void *GetPackedFileEntry_020ba2a8(int *messages, int messageId);
extern void DrawTextAnchored_020015a0(void *layer, int x, int y, int color, u32 flags, const u16 *text);
extern int GetPageSectionIndex_020bf810(RecordPageMenu *menu);
extern int FindThresholdRank_0207ebf4(int section, u32 value);
extern void *OS_SNPrintf_0202e080(char *buffer, unsigned int count, const char *format, ...);
extern void DrawRecordRowNames_020bf8a4(RecordPageMenu *menu, int row, int rank);

void DrawRecordStatisticsRow_020bf9d4(RecordPageMenu *menu, int row)
{
    RecordRowMessageIds labels = gRecordRowLabelMessageIds_020c2138;
    RecordRowMessageIds ranks = gRecordRankMessageIds_020c2118;
    u16 valueText[16];
    u32 bitOffset;
    u32 value;
    const u16 *label;
    int rank;
    int y = row * 0x48;

    if (menu->stepCount > 1) {
        bitOffset = gRecordStepCounterBitOffsets_020c219c[menu->stepCount - 2][row];
    } else {
        bitOffset = gRecordPageCounterBitOffsets_020c22b0[menu->pageIndex][row];
    }
    value = ReadSessionPackedBits_02064574(bitOffset, 20);
    label = GetPackedFileEntry_020ba2a8((int *)&menu->messages, labels.ids[row]);
    DrawTextAnchored_020015a0(menu->textLayer, 6, y + 3, 1, 0x209, label);
    DrawTextAnchored_020015a0(menu->textLayer, 5, y + 2, 2, 0x209, label);
    DrawTextAnchored_020015a0(menu->textLayer, 80, y + 2, 6, 0x209,
                     GetPackedFileEntry_020ba2a8((int *)&menu->messages, 22));
    rank = FindThresholdRank_0207ebf4(GetPageSectionIndex_020bf810(menu), value);
    DrawTextAnchored_020015a0(menu->textLayer, 135, y + 2, 2, 0x209,
                     GetPackedFileEntry_020ba2a8((int *)&menu->messages, ranks.ids[rank]));
    OS_SNPrintf_0202e080((char *)valueText, 16, (const char *)gRecordStatisticNumberFormat_020c2fc8, value);
    DrawTextAnchored_020015a0(menu->textLayer, 185, y + 2, 2, 0x821, valueText);
    DrawTextAnchored_020015a0(menu->textLayer, 185, y + 2, 2, 0x821, valueText);
    DrawRecordRowNames_020bf8a4(menu, row, rank);
}
