#include "nitro/types.h"
#include "nitro/fx_types.h"

typedef struct SlotDesc {
    u8 pad_00[4];
    u8 group;
    u8 variant;
    u8 pad_06[2];
    int duration;
} SlotDesc;

typedef struct EntryInfo {
    u8 pad_000[0xbc];
    VecFx32 position;
} EntryInfo;

typedef struct EffectSlotOwner {
    u8 pad_000[0x3c];
    s8 entryIndex;
    u8 pad_03d[3];
    s8 flags;
    u8 pad_041[0xe8 - 0x41];
    VecFx32 origin;
    u8 pad_0f4[0x19c - 0xf4];
    int elapsed;
    u32 fileIndex;
    int group;
    int variant;
    int duration;
    int phase;
} EffectSlotOwner;

/* func_ov021_020aed24 is defined in the value form. CodeWarrior passes the result's address in r0 either way,
   and this unit's form gives the ROM's code; other compilers declare the defining form and call it through
   func_ov021_020aed24Into. */
#if defined(__MWERKS__)
extern void func_ov021_020aed24(VecFx32 *out, EffectSlotOwner *owner, u32 fileIndex);
#define func_ov021_020aed24Into func_ov021_020aed24
#else
extern VecFx32 func_ov021_020aed24(EffectSlotOwner *owner, u32 fileIndex);
static inline void func_ov021_020aed24Into(VecFx32 *out, EffectSlotOwner *owner, u32 fileIndex)
{
    *out = func_ov021_020aed24(owner, fileIndex);
}
#endif
extern EntryInfo *GetBoundedEntryField_0206db5c(int index);

void InitSlotOwnerWithOrigin_020d6898(EffectSlotOwner *owner, u32 fileIndex, SlotDesc *desc)
{
    VecFx32 offset;
    owner->flags = 0;
    owner->elapsed = 0;
    owner->fileIndex = fileIndex;
    owner->group = desc->group;
    owner->variant = desc->variant;
    owner->duration = desc->duration;
    owner->phase = 1;
    owner->flags |= 2;
    func_ov021_020aed24Into(&offset, owner, fileIndex);
    owner->origin = GetBoundedEntryField_0206db5c(owner->entryIndex)->position;
}
