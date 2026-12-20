#include "nitro/types.h"

typedef struct ContinueMenuTileConfig {
    const s32 *ids;
    s32 count;
    u16 width;
    u16 height;
    u16 reserved[2];
} ContinueMenuTileConfig;

typedef struct ContinueMenuWidgetSource {
    u8 reserved00[8];
    void *screenData;
} ContinueMenuWidgetSource;

typedef struct ContinueMenuWidget {
    u8 reserved00[2];
    s16 x;
    s16 y;
    u16 srcX;
    u16 srcY;
    u8 reserved0a[6];
    s32 tableId;
    u8 reserved14[4];
    ContinueMenuWidgetSource *source;
} ContinueMenuWidget;

typedef struct ContinueMenuListConfig {
    s32 recordCount;
    s32 elementCount;
    s32 textCount;
    void (*blitWidget)(ContinueMenuWidget *);
    void (*clearWidget)(ContinueMenuWidget *);
} ContinueMenuListConfig;

typedef struct ContinueMenuTileTable {
    s32 *ids;
    s32 count;
    u16 width;
    u16 height;
    u16 rowLength;
    u16 reserved0e;
    u16 *rows;
    s32 loadImmediately;
    u8 dirtyMask;
    u8 reserved19[3];
} ContinueMenuTileTable;

typedef struct ContinueMenuGraphicsState {
    u8 reserved00[8];
    u8 list[0x4c];
    ContinueMenuTileTable tileTable;
} ContinueMenuGraphicsState;

extern ContinueMenuGraphicsState *gContinueScreenContext_020bb764;
extern const s32 gContinueMenuTileIds_020bb628[2];
extern const ContinueMenuTileConfig gContinueMenuTileConfig_020bb63c;
extern const ContinueMenuListConfig gContinueMenuListConfig_020bb65c;

typedef struct ContinueMenuTileIdList {
    s32 ids[2];
} ContinueMenuTileIdList;

typedef struct NNSG2dPaletteData {
    u32 format;
    BOOL isExtended;
    u32 size;
    void *data;
} NNSG2dPaletteData;

typedef struct NNSG2dCharacterData {
    u8 reserved00[0x10];
    u32 size;
    void *data;
} NNSG2dCharacterData;

typedef struct BgGraphicsData {
    void *screen;
    NNSG2dCharacterData *character;
    NNSG2dPaletteData *palette;
} BgGraphicsData;

extern char sOv037_CntCntPbgZ_020bb6e4[];
extern char sOv037_CntCntBguiZ_020bb6f4[];
extern void *LoadFileAllocFromHeapTail_0202c48c(const char *path, u32 flags);
extern void GetBgDataFromArchive_0202b554(BgGraphicsData *out, void *archive, int screenIndex, int characterIndex,
                                 int paletteIndex);
extern void GX_LoadBGPltt_02007250(const void *src, u32 offset, u32 size);
extern void GX_LoadBG3Char_02007b70(const void *src, u32 offset, u32 size);
extern void NNSi_FndFreeFromDefaultHeap_0202a1c4(void *memory);
extern void InitTileTableFrom_020b9a0c(ContinueMenuTileTable *table, const ContinueMenuTileConfig *source);
extern void InitBackgroundContainer_020b7d58(void *list, const ContinueMenuListConfig *config);
extern void LoadTagTrackerResourceFile_020b7e24(void *list, const char *path);
extern void RefreshMenuListLayout_020bad64(void);

void LoadContinueMenuBackground_020baebc(void)
{
    ContinueMenuTileConfig tiles = gContinueMenuTileConfig_020bb63c;
    ContinueMenuListConfig listConfig = gContinueMenuListConfig_020bb65c;
    ContinueMenuTileIdList ids = *(const ContinueMenuTileIdList *)gContinueMenuTileIds_020bb628;
    ContinueMenuGraphicsState *context = gContinueScreenContext_020bb764;
    BgGraphicsData bg;
    void *archive;
    u8 *list = context->list;

    archive = LoadFileAllocFromHeapTail_0202c48c(sOv037_CntCntPbgZ_020bb6e4, 0xe);
    GetBgDataFromArchive_0202b554(&bg, archive, -1, 0, 0);
    GX_LoadBGPltt_02007250(bg.palette->data, 0, bg.palette->size);
    GX_LoadBG3Char_02007b70(bg.character->data, 0, bg.character->size);
    NNSi_FndFreeFromDefaultHeap_0202a1c4(archive);
    tiles.ids = ids.ids;
    InitTileTableFrom_020b9a0c(&gContinueScreenContext_020bb764->tileTable, &tiles);
    InitBackgroundContainer_020b7d58(list, &listConfig);
    LoadTagTrackerResourceFile_020b7e24(list, sOv037_CntCntBguiZ_020bb6f4);
    RefreshMenuListLayout_020bad64();
}
