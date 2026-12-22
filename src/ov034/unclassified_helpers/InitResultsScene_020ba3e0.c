#include "nitro/types.h"

#pragma opt_lifetimes off

void *AllocSessionBuffer_02064660(s32 index, u32 size);

u32 func_ov001_0206468c(s32 index);

u32 func_ov001_020646a4(s32 index);

typedef struct ResultsArgs {
    u8 pad_00;
    s8 stage;
    s16 world;
    s16 area;
    u8 pad_06[2];
    s32 score;
    s32 section;
    u8 kind;
} ResultsArgs;

typedef struct ResultsParams {
    s32 earnedAmount;
    s32 bonusAmount;
    u8 pad_08[6];
    u16 bonusRate;
    u8 pad_10[0x12];
    u8 worldId;
    s8 clearRank;
    u8 unlockedRank;
    u8 maxRank;
    s8 missionGrade;
    u8 pad_27[0x51];
    s32 isBonusStage;
    u8 pad_7c[4];
    s32 shopVisited;
    u8 pad_84[0xc];
} ResultsParams;

typedef struct IconCell {
    u16 width;
    u16 height;
    u32 texImageParam;
    u32 plttBase;
} IconCell;

typedef struct ResultsInputState {
    u16 repeatMask;
    u16 delayFrames;
    u16 intervalFrames;
    u16 repeatCounts[10];
} ResultsInputState;

typedef struct TileTable {
    int *ids;
    int count;
    u16 width;
    u16 height;
    u16 rowLength;
    u8 pad_0e[2];
    u16 *rows;
    u8 pad_14[4];
    u8 dirtyMask;
    u8 pad_19[3];
} TileTable;

typedef struct ResultsWork {
    s16 stage;
    s16 world;
    s16 area;
    u16 flags;
    s32 score;
    s32 state;
    u8 pad_0010[0x64d8 - 0x10];
    TileTable tileTable;
    void *task;
    s32 fadeReady;
    s32 fadeActive;
    IconCell iconCells[0x85];
    u8 pad_6b3c[0x6b94 - 0x6b3c];
    ResultsInputState keyRepeat;
    u8 pad_6bae[2];
    s32 fadeMode;
    s32 syncSecondary;
    s32 brightness;
    u8 pad_6bbc[0x6bc8 - 0x6bbc];
    s32 mode;
    s32 prevMode;
    s32 shopOpen;
    s32 promptEnabled;
    s32 popupTimer;
    s32 outcome;
    s32 shownBase;
    s32 shownTotal;
    u8 pad_6be8[0x6c04 - 0x6be8];
    u8 slotFlags[0x140];
    u8 pad_6d44[0x6d60 - 0x6d44];
    u16 *ownedFlags;
    u8 pad_6d64[0x6d74 - 0x6d64];
    s32 selected;
    s32 cursor;
    s32 scroll;
    s32 scrollTarget;
    u8 pad_6d84[0x6d8c - 0x6d84];
    s32 shopSection;
    s32 sessionKind;
    u8 pad_6d94[0x6d98 - 0x6d94];
} ResultsWork;

typedef struct SessionState {
    u8 pad_00[4];
    u16 defaultSeed;
    u16 mode : 3;
    u16 cleared : 1;
    u16 bonus : 1;
    u16 rest : 11;
    u8 progress;
    u8 pad_09[2];
    u8 rank;
    u32 seed;
} SessionState;

typedef struct SessionFlags {
    u8 pad_0000[0x214];
    u32 flagsLow : 4;
    u32 replay : 1;
    u32 flagsHigh : 27;
    u8 pad_0218[0x27fd - 0x218];
    u8 resultsSeen : 1;
    u8 pad_27fd_1 : 7;
} SessionFlags;

typedef struct SaveData {
    u8 pad_0000[0x2888];
    u16 ownedFlags[1];
} SaveData;

typedef struct StageInfo {
    s8 group;
    u8 pad_01[0x27];
} StageInfo;

typedef struct TileIds {
    int ids[4];
} TileIds;

typedef struct TileTableSource {
    int *ids;
    int count;
    u16 width;
    u16 height;
    int reserved_0c;
} TileTableSource;

typedef int (*ResultsStateFn)(void);

/* The ROM's code needs these defined in this file. */
#if defined(__MWERKS__)
#pragma defer_codegen on
ResultsWork *gResultsWork_020c0f84;
ResultsParams *gResultsParams_020c0f80;
#else
extern ResultsWork *gResultsWork_020c0f84;
extern ResultsParams *gResultsParams_020c0f80;
#endif

extern const TileIds data_ov034_020be8ac;
extern SessionState data_0206085c;
extern SessionFlags *data_ov001_020a0460;
extern StageInfo data_ov034_020bf970[];
extern u8 data_ov034_020bea58[][3];
extern SaveData *data_0205fe0c;
extern u8 OverlayId27_0000001b[];
extern u8 OverlayId24_00000018[];
extern void *NNSi_FndGetCurrentRootHeap_0202a764(void);
extern void MIi_CpuFill8_01ff8830(void *dst, u32 value, u32 size);
extern void func_01ff86fc(u32 value, void *dst, u32 size);
extern void SetupResultsDisplay_020bdc94(void);
extern void func_02029f78(int bank, int value);
extern void func_ov027_020b9a0c(void *table, const TileTableSource *source);
extern int func_0204f58c(s16 *record, s16 *limits);
extern void QueueSoundCommandForArc_0204d670(u32 archive);
extern u32 func_ov001_02063b68(int index);
extern u32 func_0202a9d0(u32 range);
extern u32 random_next_scaled_0202aa04(u32 range);
extern void SetupStageParams_020bdf10(ResultsParams *params, int worldId, int stage);
extern void BuildUniqueItemPriceList_02068604(u16 *items, int count);
extern void SetupResultsShopList_020be328(void);
extern void LoadResultsIconCells_020be588(IconCell *cells);
extern void SetResultsMode_020bb274(u32 mode);
extern int SetSelectionIfChanged_0204d73c(int selection);
extern int func_0204d8b8(int track, int fade);
extern int CloseResultsScreen_020bab94(void);
extern int UpdateResultsScreen_020bac50(void);

static inline void InitResultsTiles(ResultsWork *work, TileIds *tileIds, TileTableSource *source)
{
    *tileIds = data_ov034_020be8ac;
    source->count = 4;
    source->width = 0x20;
    source->height = 0x20;
    source->reserved_0c = 0;
    source->ids = tileIds->ids;
    func_ov027_020b9a0c(&work->tileTable, source);
}

ResultsStateFn InitResultsScene_020ba3e0(ResultsArgs *args)
{
    TileIds tileIds;
    TileTableSource source;
    u16 items[22];
    ResultsParams *params;
    int stageIndex;
    int worldCount;
    int stageCount;
    int itemCount;
    int itemSlot;
    int itemIndex;

    gResultsWork_020c0f84 = NNSi_FndGetCurrentRootHeap_0202a764();
    MIi_CpuFill8_01ff8830(gResultsWork_020c0f84, 0, sizeof(ResultsWork));
    func_01ff86fc(-1, gResultsWork_020c0f84->slotFlags, sizeof(gResultsWork_020c0f84->slotFlags));
    gResultsWork_020c0f84->stage = args->stage;
    gResultsWork_020c0f84->world = args->world;
    gResultsWork_020c0f84->area = args->area;
    gResultsWork_020c0f84->score = args->score;
    gResultsWork_020c0f84->shopSection = args->section;
    gResultsWork_020c0f84->sessionKind = args->kind;
    gResultsWork_020c0f84->prevMode = -1;
    gResultsWork_020c0f84->flags = 3;
    SetupResultsDisplay_020bdc94();
    func_02029f78(0, (int)OverlayId27_0000001b);
    func_02029f78(0, (int)OverlayId24_00000018);
    InitResultsTiles(gResultsWork_020c0f84, &tileIds, &source);
    func_0204f58c((s16 *)&gResultsWork_020c0f84->keyRepeat, NULL);
    QueueSoundCommandForArc_0204d670(3 + 0x198);
    gResultsWork_020c0f84->state = 0;

    if (gResultsParams_020c0f80 == NULL) {
        if (func_ov001_020646a4(10) == 0) {
            gResultsParams_020c0f80 = AllocSessionBuffer_02064660(10, sizeof(ResultsParams));
            MIi_CpuFill8_01ff8830(gResultsParams_020c0f80, 0, sizeof(ResultsParams));
            gResultsWork_020c0f84->mode = 0;
            if (args->kind == 1) {

                int bonusStage;
                gResultsWork_020c0f84->shopSection = 0x1a;
                gResultsParams_020c0f80->worldId = gResultsWork_020c0f84->shopSection;
                if (data_0206085c.progress % 10 == 0) {
                    bonusStage = data_0206085c.progress / 10 * 2;
                    data_0206085c.seed = func_0202a9d0(0xffff) + random_next_scaled_0202aa04(-1);
                } else {
                    bonusStage = data_0206085c.progress / 10 * 2 + 1;
                    if (data_0206085c.mode == 0) {
                        data_0206085c.seed = data_0206085c.defaultSeed;
                    }
                }
                SetupStageParams_020bdf10(gResultsParams_020c0f80, gResultsParams_020c0f80->worldId, bonusStage);
                if (data_0206085c.mode == 0) {

                    data_0206085c.cleared = 0;
                    ((volatile SessionState *)&data_0206085c)->bonus = 0;
                }
            } else {
                gResultsParams_020c0f80->worldId = gResultsWork_020c0f84->shopSection;
                if (data_ov001_020a0460->replay) {
                    gResultsParams_020c0f80->earnedAmount = func_ov001_02063b68(1);
                } else {
                    data_0206085c.rank = 1;
                    data_0206085c.seed = func_0202a9d0(0x10000 - 1) + random_next_scaled_0202aa04(-1);
                }
                gResultsParams_020c0f80->unlockedRank = data_0206085c.rank;
                SetupStageParams_020bdf10(gResultsParams_020c0f80, gResultsParams_020c0f80->worldId,
                                 gResultsParams_020c0f80->unlockedRank);
            }
            gResultsWork_020c0f84->shownBase = gResultsParams_020c0f80->earnedAmount;
            gResultsWork_020c0f84->shownTotal = gResultsWork_020c0f84->shownBase;

            worldCount = 0;
            stageIndex = 0;
            while (worldCount != gResultsParams_020c0f80->worldId) {
                if (data_ov034_020bf970[stageIndex].group == -1) {
                    worldCount++;
                }
                stageIndex++;
            }
            stageCount = gResultsParams_020c0f80->maxRank;
            if (args->kind == 1) {
                stageCount = 0x14;
            }
            const int firstStage = stageIndex;
            items[0] = 0x3f;
            items[1] = 0x3e;
            items[2] = 0x63;
            itemCount = 3;
            for (; stageIndex < firstStage + stageCount; stageIndex++) {
                for (itemSlot = 0; itemSlot < 3; itemSlot++) {
                    for (itemIndex = 0; itemIndex < itemCount; itemIndex++) {
                        if (items[itemIndex] == data_ov034_020bea58[data_ov034_020bf970[stageIndex].group][itemSlot]) {
                            break;
                        }
                    }
                    if (itemIndex == itemCount) {
                        items[itemCount++] = data_ov034_020bea58[data_ov034_020bf970[stageIndex].group][itemSlot];
                    }
                }
            }
            BuildUniqueItemPriceList_02068604(items, itemCount);
        } else {
            gResultsParams_020c0f80 = (ResultsParams *)func_ov001_0206468c(10);
            gResultsWork_020c0f84->mode = 2;
            gResultsParams_020c0f80->earnedAmount = func_ov001_02063b68(1);
            gResultsWork_020c0f84->shownBase = gResultsParams_020c0f80->earnedAmount;
            gResultsWork_020c0f84->shownTotal = gResultsWork_020c0f84->shownBase;
            gResultsWork_020c0f84->shopSection = gResultsParams_020c0f80->worldId;
            params = gResultsParams_020c0f80;
            if (params->missionGrade >= 0) {
                if (params->clearRank >= 0 && params->missionGrade < 0xf && params->missionGrade != 0xb) {
                    params->isBonusStage = 1;
                }
                params = gResultsParams_020c0f80;
                if (params->isBonusStage) {
                    params->earnedAmount += params->bonusAmount * params->bonusRate / 10;
                    if (gResultsParams_020c0f80->earnedAmount > 9999999) {
                        gResultsParams_020c0f80->earnedAmount = 9999999;
                    }
                }
            }
        }
    }
    gResultsWork_020c0f84->selected = 0;
    gResultsWork_020c0f84->cursor = 0;
    gResultsWork_020c0f84->scroll = 0;
    gResultsWork_020c0f84->scrollTarget = 0;
    gResultsWork_020c0f84->outcome = -1;
    gResultsWork_020c0f84->fadeActive = 0;
    gResultsWork_020c0f84->ownedFlags = &data_0205fe0c->ownedFlags[gResultsParams_020c0f80->worldId];
    gResultsWork_020c0f84->shopOpen = 0;
    gResultsWork_020c0f84->syncSecondary = 1;
    gResultsWork_020c0f84->promptEnabled = 1;
    gResultsWork_020c0f84->popupTimer = 0;
    gResultsParams_020c0f80->shopVisited = 0;
    SetupResultsShopList_020be328();
    LoadResultsIconCells_020be588(gResultsWork_020c0f84->iconCells);
    if (args->kind == 1 && gResultsWork_020c0f84->mode == 2) {
        data_0206085c.bonus = 1;
    }
    if (args->kind == 1 && data_0206085c.progress % 10 != 0) {
        gResultsWork_020c0f84->syncSecondary = 0;
        if (data_0206085c.mode == 0) {
            if (gResultsWork_020c0f84->mode == 2) {
                if (gResultsParams_020c0f80->isBonusStage) {
                    data_0206085c.cleared = 1;
                }
                gResultsWork_020c0f84->outcome = 1;
            }
            return CloseResultsScreen_020bab94;
        }
        SetResultsMode_020bb274(3);
        if (data_0206085c.mode == 2) {
            gResultsWork_020c0f84->shopOpen = 1;
        }
        return UpdateResultsScreen_020bac50;
    }
    if (gResultsParams_020c0f80->missionGrade < 0) {
        if (gResultsWork_020c0f84->mode == 2) {
            if (gResultsParams_020c0f80->unlockedRank == gResultsParams_020c0f80->maxRank) {
                SetResultsMode_020bb274(3);
                gResultsWork_020c0f84->shopOpen = 1;
                return UpdateResultsScreen_020bac50;
            }
            gResultsParams_020c0f80->unlockedRank++;
            data_0206085c.rank = gResultsParams_020c0f80->unlockedRank;
            data_0206085c.seed = func_0202a9d0(0xffff) + random_next_scaled_0202aa04(0xffff - 0x10000);
            SetupStageParams_020bdf10(gResultsParams_020c0f80, gResultsParams_020c0f80->worldId,
                             gResultsParams_020c0f80->unlockedRank);
        }
        return CloseResultsScreen_020bab94;
    }
    if (gResultsWork_020c0f84->mode == 0) {
        data_ov001_020a0460->resultsSeen = 1;
        SetSelectionIfChanged_0204d73c(0x16);
    } else if (gResultsWork_020c0f84->mode == 2) {
        func_0204d8b8(0x16, 0x1e);
    }
    return UpdateResultsScreen_020bac50;
}
