#include "nitro/types.h"

typedef struct PageMenu {
    void *questText;
    void *languageText;
    void *battleText;
    int messageView[3];
} PageMenu;

typedef struct ScreenData {
    u8 pad_00[8];
    u32 size;
    u8 rawData[4];
} ScreenData;

typedef struct CharacterData {
    u8 pad_00[0x10];
    u32 size;
    void *rawData;
} CharacterData;

typedef struct PaletteData {
    u8 pad_00[0xc];
    void *rawData;
} PaletteData;

typedef struct BgGraphicsData {
    ScreenData *screen;
    CharacterData *character;
    PaletteData *palette;
} BgGraphicsData;

typedef struct RecordSaveData RecordSaveData;

extern RecordSaveData *gSaveIoStateDataTail_0205fe0c;
extern void G2x_SetBlendAlpha_02006850(vu16 *registerAddress, int firstPlanes, int secondPlanes, int firstWeight,
                               int secondWeight);
extern void *G2_GetBG2CharPtr_02007120(void);
extern void *G2_GetBG2ScrPtr_02006e88(void);
extern void MIi_CpuClearFast_01ff8740(u32 value, void *destination, u32 byteCount);
extern const u16 *FormatSaveLocationLabel_020bcb20(RecordSaveData *save);
extern void DrawLayoutLine_020c4c2c(PageMenu *menu, int line, const void *text, const void *suffix);
extern const u16 *GetPackedFileEntry_020ba2a8(int *view, int index);
extern void *Archive_LoadFile_0202c478(u32 fileId, int heapId);
extern void GetBgDataFromArchive_0202b554(BgGraphicsData *out, void *archive, int screenIndex, int characterIndex,
                                 int paletteIndex);
extern void GX_LoadBGPltt_02007250(const void *src, u32 offset, u32 size);
extern void GX_LoadBG3Char_02007b70(const void *src, u32 offset, u32 size);
extern void GX_LoadBG3Scr_020077f0(const void *src, u32 offset, u32 size);
extern void NNSi_FndFreeFromDefaultHeap_0202a1c4(void *memory);

#define reg_GX_DISPCNT (*(vu32 *)0x04000000)
#define reg_G2_BG0CNT (*(vu16 *)0x04000008)
#define reg_G2_BG1CNT (*(vu16 *)0x0400000a)
#define reg_G2_BG2CNT (*(vu16 *)0x0400000c)
#define reg_G2_BG3CNT (*(vu16 *)0x0400000e)
#define reg_G2_BG1OFS (*(vu32 *)0x04000014)
#define reg_G2_BG2OFS (*(vu32 *)0x04000018)
#define reg_G2_BG3OFS (*(vu32 *)0x0400001c)
#define reg_G2_BLDCNT (*(vu16 *)0x04000050)

static inline int MergeRegisterBits(int kept, int bits)
{
    return kept | bits;
}

static inline void GX_SetVisiblePlane(int plane)
{
    reg_GX_DISPCNT = (reg_GX_DISPCNT & ~0x1f00) | (plane << 8);
}

static inline void GX_SetVisibleWnd(int window)
{
    reg_GX_DISPCNT = (reg_GX_DISPCNT & ~0xe000) | (window << 13);
}

static inline void G2_SetBG0Priority(int priority)
{
    reg_G2_BG0CNT = (u16)MergeRegisterBits(reg_G2_BG0CNT & ~3, priority);
}

static inline void G2_SetBG1Priority(int priority)
{
    reg_G2_BG1CNT = (u16)((reg_G2_BG1CNT & ~3) | priority);
}

static inline void G2_SetBG2Priority(int priority)
{
    reg_G2_BG2CNT = (u16)((reg_G2_BG2CNT & ~3) | priority);
}

static inline void G2_SetBG3Priority(int priority)
{
    reg_G2_BG3CNT = (u16)((reg_G2_BG3CNT & ~3) | priority);
}

static inline void G2_SetBG1Control(int screenSize, int colorMode, int screenBase, int charBase, int bgExtPltt)
{
    reg_G2_BG1CNT = (u16)((reg_G2_BG1CNT & 0x43) | (screenSize << 14) | (colorMode << 7) | (screenBase << 8) |
                          (charBase << 2) | (bgExtPltt << 13));
}

static inline void G2_SetBG2ControlText(int screenSize, int colorMode, int screenBase, int charBase)
{
    reg_G2_BG2CNT = (u16)((reg_G2_BG2CNT & 0x43) | (screenSize << 14) | (colorMode << 7) | (screenBase << 8) |
                          (charBase << 2));
}

static inline void G2_SetBG3ControlText(int screenSize, int colorMode, int screenBase, int charBase)
{
    reg_G2_BG3CNT = (u16)((reg_G2_BG3CNT & 0x43) | (screenSize << 14) | (colorMode << 7) | (screenBase << 8) |
                          (charBase << 2));
}

static inline u32 PackedFileId(void *container)
{
    return ((((u32)container + 0x8000) & 0xfffffc) << 7) | 0x80000000;
}

void SetupPageMenuBackgrounds_020c43c0(PageMenu *menu)
{
    BgGraphicsData bg;
    BgGraphicsData overlay;
    void *file;

    G2x_SetBlendAlpha_02006850(&reg_G2_BLDCNT, 1, 0x1e, 16, 16);
    GX_SetVisiblePlane(0x1d);
    G2_SetBG0Priority(1);
    G2_SetBG1Priority(0);
    G2_SetBG2Priority(2);
    G2_SetBG3Priority(3);
    reg_G2_BG1OFS = 0;
    reg_G2_BG2OFS = 0;
    reg_G2_BG3OFS = 0;
    GX_SetVisibleWnd(0);
    G2_SetBG1Control(0, 0, 0, 2, 0);
    G2_SetBG2ControlText(0, 0, 1, 4);
    G2_SetBG3ControlText(0, 0, 2, 6);
    MIi_CpuClearFast_01ff8740(0, G2_GetBG2CharPtr_02007120(), 0x20);
    MIi_CpuClearFast_01ff8740(0, G2_GetBG2ScrPtr_02006e88(), 0x600);

    DrawLayoutLine_020c4c2c(menu, 0, FormatSaveLocationLabel_020bcb20(gSaveIoStateDataTail_0205fe0c), NULL);
    DrawLayoutLine_020c4c2c(menu, 5, GetPackedFileEntry_020ba2a8(menu->messageView, 0), NULL);
    DrawLayoutLine_020c4c2c(menu, 6, GetPackedFileEntry_020ba2a8(menu->messageView, 1), NULL);

    file = Archive_LoadFile_0202c478(PackedFileId(menu->questText), 15);
    GetBgDataFromArchive_0202b554(&bg, file, 0, 0, 0);
    GX_LoadBGPltt_02007250(bg.palette->rawData, 0, 0x200);
    GX_LoadBG3Char_02007b70(bg.character->rawData, 0, 0x1000);
    GX_LoadBG3Scr_020077f0(bg.screen->rawData, 0, 0x600);
    NNSi_FndFreeFromDefaultHeap_0202a1c4(file);

    file = Archive_LoadFile_0202c478(PackedFileId(menu->languageText), 15);
    GetBgDataFromArchive_0202b554(&overlay, file, -1, 0, -1);
    GX_LoadBG3Char_02007b70(overlay.character->rawData, 0x1000, 0x400);
    NNSi_FndFreeFromDefaultHeap_0202a1c4(file);
}
