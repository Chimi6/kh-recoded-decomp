#include "nitro/types.h"

typedef struct ImagePaletteProxy {
    u32 format;
    BOOL extendedPalette;
    u32 vramAddresses[3];
} ImagePaletteProxy;

typedef struct ImageProxy {
    u32 vramAddresses[3];
    u32 sizeS;
    u32 sizeT;
    u32 format;
    BOOL extendedPalette;
    u32 transparentColor;
    u32 mappingType;
} ImageProxy;

typedef struct ImageInfo {
    u32 format;
    u32 width;
    u32 height;
    void *cellBank;
    void *animBank;
} ImageInfo;

typedef struct ImageEntry {
    BOOL active;
    ImageInfo info;
    void *cellFile;
    void *animFile;
    void *archive;
    ImagePaletteProxy palette;
    ImageProxy image;
    u32 blockCount;
    struct ImageEntry *next;
    s16 paletteSlot;
    u16 reserved66;
} ImageEntry;

typedef struct ImageManager {
    u8 reserved0000[0x4618];
    ImageEntry *head;
    ImageEntry entries[64];
} ImageManager;

extern int FindFreeElementIndex_0204e820(ImageManager *manager);
extern void MI_CpuFill8_01ff8830(void *destination, u32 value, u32 size);
extern void NNS_G2dInitImageProxy_0201528c(ImageProxy *proxy);
extern void G2D_InitializePaletteProxy_020152b8(ImagePaletteProxy *proxy);
extern void DispObj_LoadImage_0204e6e0(ImageManager *manager, int fileId, ImageEntry *image);
extern int DecodeStateAt4604_0204e588(ImageManager *manager);
extern u32 IntArray_Get_020152b0(const ImageProxy *proxy, int vramType);

int CreateImageEntry_0204e84c(ImageManager *manager, int fileId)
{
    ImageEntry *entry;
    int index = FindFreeElementIndex_0204e820(manager);
    entry = &manager->entries[index];

    MI_CpuFill8_01ff8830(entry, (u8)0, sizeof(*entry));
    entry->active = TRUE;
    NNS_G2dInitImageProxy_0201528c(&entry->image);
    G2D_InitializePaletteProxy_020152b8(&entry->palette);
    DispObj_LoadImage_0204e6e0(manager, fileId, entry);
    entry->next = NULL;
    if (manager->head == NULL) {
        manager->head = entry;
    } else {
        int vramType = DecodeStateAt4604_0204e588(manager);
        ImageEntry *current;
        u32 address = IntArray_Get_020152b0(&entry->image, vramType);
        current = manager->head;

        while (current != NULL) {
            if (current->next == NULL) {
                current->next = entry;
                break;
            }
            u32 currentAddress = IntArray_Get_020152b0(&current->image, vramType);
            u32 nextAddress = IntArray_Get_020152b0(&current->next->image, vramType);
            if (currentAddress < address && address < nextAddress) {
                entry->next = current->next;
                current->next = entry;
                break;
            }
            current = current->next;
        }
    }
    return index;
}
