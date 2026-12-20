#include "nitro/types.h"

typedef struct MenuObjectList {
    u32 reserved_00;
    void *headObject;
    void *tailObject;
    u16 numObjects;
    u16 offset;
    u8 pad_10[0x24];
} MenuObjectList;

typedef struct IconCell {
    u16 width;
    u16 height;
    u32 texImageParam;
    u32 plttBase;
} IconCell;

typedef struct PaletteResource {
    u8 pad_00[0x0c];
    const void *colors;
} PaletteResource;

typedef struct ShopMenu {
    u8 pad_00[2];
    u8 hasPaletteBackup;
    u8 pad_03[0x15];
    u32 savedVisiblePlanes;
    u8 pad_1c[0xf0 - 0x1c];
    MenuObjectList objectLists[4];
    u8 pad_1c0[0x278 - 0x1c0];
    void *ownedPointer;
    u8 pad_27c[0x4810 - 0x27c];
    IconCell icons[133];
    u8 pad_4e4c[0x5e54 - 0x4e4c];
    u32 savedResourceBits[16];
    u32 *sharedResourceBits;
    u8 pad_5e98[8];
    PaletteResource *paletteResource;
    void *paletteBackup;
} ShopMenu;

extern void *GetMenuWork_020bc1bc(void);
extern void *GetPrimaryMenuElement_020bc18c(void);
extern void SweepElements_020b831c(int slot);
extern void FreePointerIfSet_020ba294(void **ptr);
extern void DestroyAllContainerElements_020b900c(void *container);
extern void ReleaseIfMarked_020b903c(void *container);
extern void LoadMenuImageTable_020c1fb4(IconCell *icons);
extern void ReleaseRecordSlot_02051dfc(int slot);
extern BOOL DestroyFndObjectList_020014f0(MenuObjectList *list);
extern void GX_LoadBGPltt_02007250(const void *source, u32 offset, u32 size);
extern void NNSi_FndFreeFromDefaultHeap_0202a1c4(void *pointer);
extern void NNS_GfdResetFrmTexVramState_0201391c(void);
extern void NNS_GfdResetFrmPlttVramState_02013d74(void);

void ResetShopMenuGraphics_020c01b8(ShopMenu *menu)
{
    const u32 *source;
    u32 *destination;
    u32 *end;
    void *container = GetMenuWork_020bc1bc();

    SweepElements_020b831c(GetPrimaryMenuElement_020bc18c());
    FreePointerIfSet_020ba294(&menu->ownedPointer);
    DestroyAllContainerElements_020b900c(container);
    ReleaseIfMarked_020b903c(container);
    LoadMenuImageTable_020c1fb4(menu->icons);
    ReleaseRecordSlot_02051dfc(8);
    ReleaseRecordSlot_02051dfc(0);
    DestroyFndObjectList_020014f0(&menu->objectLists[0]);
    DestroyFndObjectList_020014f0(&menu->objectLists[1]);
    DestroyFndObjectList_020014f0(&menu->objectLists[2]);
    DestroyFndObjectList_020014f0(&menu->objectLists[3]);
    if (menu->hasPaletteBackup) {
        GX_LoadBGPltt_02007250(menu->paletteResource->colors, 0, 0x40);
        NNSi_FndFreeFromDefaultHeap_0202a1c4(menu->paletteBackup);
    }
    NNS_GfdResetFrmTexVramState_0201391c();
    NNS_GfdResetFrmPlttVramState_02013d74();
    *(volatile u32 *)0x04000000 =
        (*(volatile u32 *)0x04000000 & 0xffffe0ff) | (menu->savedVisiblePlanes << 8);
    source = menu->savedResourceBits;
    destination = menu->sharedResourceBits;
    end = destination + 16;
    while (destination < end) {
        *destination |= *source;
        source++;
        destination++;
    }
}
