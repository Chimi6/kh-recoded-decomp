#include "nitro/types.h"

typedef struct ValueEntry {
    u8 kind;
    u8 value;
} ValueEntry;

typedef struct BreakEntry {
    u8 kind;
} BreakEntry;

typedef struct ListEntry {
    u8 kind;
    u8 count;
    u8 pad_02[2];
    u8 *ids;
} ListEntry;

/* CodeWarrior takes the address of a returned structure; standard C needs an object. */
#if defined(__MWERKS__)
#define ResultAddress(type, call) (&call)
#else
#define ResultAddress(type, call) ((type[1]){call})
#endif
extern ListEntry MakeIdList_020c5190(int count, ...);
extern void CopyEntryLists_020c51d8(void *state, ...);

static inline ValueEntry MakeValueEntry(u8 value)
{
    ValueEntry entry;
    entry.kind = 0;
    entry.value = value;
    return entry;
}

static inline BreakEntry MakeBreakEntry(void)
{
    BreakEntry entry;
    entry.kind = 2;
    return entry;
}

void InitEntryTables_020c4260(void *state)
{
    CopyEntryLists_020c51d8(state,
        ResultAddress(BreakEntry, MakeBreakEntry()),
        ResultAddress(ValueEntry, MakeValueEntry(0x02)),
        ResultAddress(ValueEntry, MakeValueEntry(0x03)),
        ResultAddress(ValueEntry, MakeValueEntry(0x04)),
        ResultAddress(ValueEntry, MakeValueEntry(0x05)),
        ResultAddress(ValueEntry, MakeValueEntry(0x06)),
        ResultAddress(ValueEntry, MakeValueEntry(0x07)),
        ResultAddress(ValueEntry, MakeValueEntry(0x08)),
        ResultAddress(ValueEntry, MakeValueEntry(0x09)),
        ResultAddress(ValueEntry, MakeValueEntry(0x0a)),
        ResultAddress(BreakEntry, MakeBreakEntry()),
        ResultAddress(ValueEntry, MakeValueEntry(0x0b)),
        ResultAddress(ListEntry, MakeIdList_020c5190(2, 0x0c, 0x0d)),
        ResultAddress(ValueEntry, MakeValueEntry(0x0e)),
        ResultAddress(ListEntry, MakeIdList_020c5190(2, 0x0f, 0x10)),
        ResultAddress(BreakEntry, MakeBreakEntry()),
        ResultAddress(ListEntry, MakeIdList_020c5190(2, 0x11, 0x12)),
        ResultAddress(ValueEntry, MakeValueEntry(0x13)),
        ResultAddress(ValueEntry, MakeValueEntry(0x14)),
        ResultAddress(ValueEntry, MakeValueEntry(0x15)),
        ResultAddress(ValueEntry, MakeValueEntry(0x16)),
        ResultAddress(BreakEntry, MakeBreakEntry()),
        ResultAddress(ValueEntry, MakeValueEntry(0x17)),
        ResultAddress(ValueEntry, MakeValueEntry(0x18)),
        ResultAddress(ValueEntry, MakeValueEntry(0x19)),
        ResultAddress(ValueEntry, MakeValueEntry(0x1a)),
        ResultAddress(ValueEntry, MakeValueEntry(0x1b)),
        ResultAddress(ValueEntry, MakeValueEntry(0x1c)),
        ResultAddress(ValueEntry, MakeValueEntry(0x1d)),
        ResultAddress(ValueEntry, MakeValueEntry(0x1e)),
        ResultAddress(ValueEntry, MakeValueEntry(0x1f)),
        ResultAddress(ValueEntry, MakeValueEntry(0x20)),
        ResultAddress(ValueEntry, MakeValueEntry(0x21)),
        ResultAddress(ValueEntry, MakeValueEntry(0x22)),
        ResultAddress(ValueEntry, MakeValueEntry(0x23)),
        ResultAddress(BreakEntry, MakeBreakEntry()),
        ResultAddress(ValueEntry, MakeValueEntry(0x24)),
        ResultAddress(ValueEntry, MakeValueEntry(0x25)),
        ResultAddress(ValueEntry, MakeValueEntry(0x26)),
        ResultAddress(ValueEntry, MakeValueEntry(0x27)),
        ResultAddress(ValueEntry, MakeValueEntry(0x28)),
        ResultAddress(ValueEntry, MakeValueEntry(0x29)),
        ResultAddress(BreakEntry, MakeBreakEntry()),
        ResultAddress(ValueEntry, MakeValueEntry(0x2a)),
        ResultAddress(ValueEntry, MakeValueEntry(0x2b)),
        ResultAddress(ListEntry, MakeIdList_020c5190(2, 0x2c, 0x2d)),
        ResultAddress(ListEntry, MakeIdList_020c5190(2, 0x2e, 0x2f)),
        ResultAddress(ValueEntry, MakeValueEntry(0x30)),
        ResultAddress(ValueEntry, MakeValueEntry(0x31)),
        ResultAddress(ValueEntry, MakeValueEntry(0x32)),
        ResultAddress(ValueEntry, MakeValueEntry(0x33)),
        ResultAddress(ValueEntry, MakeValueEntry(0x34)),
        ResultAddress(BreakEntry, MakeBreakEntry()),
        ResultAddress(ValueEntry, MakeValueEntry(0x35)),
        ResultAddress(ValueEntry, MakeValueEntry(0x36)),
        ResultAddress(ValueEntry, MakeValueEntry(0x37)),
        ResultAddress(ValueEntry, MakeValueEntry(0x38)),
        ResultAddress(BreakEntry, MakeBreakEntry()),
        ResultAddress(ValueEntry, MakeValueEntry(0x39)),
        ResultAddress(ValueEntry, MakeValueEntry(0x3a)),
        ResultAddress(ValueEntry, MakeValueEntry(0x3b)),
        ResultAddress(ValueEntry, MakeValueEntry(0x3c)),
        ResultAddress(ValueEntry, MakeValueEntry(0x3d)),
        ResultAddress(BreakEntry, MakeBreakEntry()),
        ResultAddress(ValueEntry, MakeValueEntry(0x3e)),
        ResultAddress(ListEntry, MakeIdList_020c5190(2, 0x3f, 0x40)),
        ResultAddress(ValueEntry, MakeValueEntry(0x41)),
        ResultAddress(ValueEntry, MakeValueEntry(0x42)),
        ResultAddress(ValueEntry, MakeValueEntry(0x43)),
        ResultAddress(ValueEntry, MakeValueEntry(0x44)),
        ResultAddress(ValueEntry, MakeValueEntry(0x45)),
        ResultAddress(ValueEntry, MakeValueEntry(0x46)),
        ResultAddress(ValueEntry, MakeValueEntry(0x47)),
        ResultAddress(BreakEntry, MakeBreakEntry()),
        ResultAddress(ListEntry, MakeIdList_020c5190(2, 0x48, 0x49)),
        ResultAddress(ValueEntry, MakeValueEntry(0x4a)),
        ResultAddress(ValueEntry, MakeValueEntry(0x4b)),
        ResultAddress(ListEntry, MakeIdList_020c5190(2, 0x4d, 0x4e)),
        ResultAddress(ListEntry, MakeIdList_020c5190(5, 0x4f, 0x50, 0x51, 0x52, 0x53)),
        ResultAddress(ListEntry, MakeIdList_020c5190(4, 0x54, 0x55, 0x56, 0x57)),
        ResultAddress(ListEntry, MakeIdList_020c5190(3, 0x58, 0x59, 0x5a)),
        ResultAddress(ListEntry, MakeIdList_020c5190(4, 0x5b, 0x5c, 0x5d, 0x5e)),
        ResultAddress(ListEntry, MakeIdList_020c5190(3, 0x5f, 0x60, 0x61)),
        ResultAddress(ListEntry, MakeIdList_020c5190(16, 0x62, 0x63, 0x64, 0x65, 0x66, 0x67, 0x68, 0x69, 0x6a, 0x6b, 0x6c, 0x6d, 0x6e, 0x6f, 0x70, 0x71)),
        ResultAddress(ValueEntry, MakeValueEntry(0x72)),
        ResultAddress(ValueEntry, MakeValueEntry(0x73)),
        ResultAddress(ListEntry, MakeIdList_020c5190(2, 0x74, 0x75)),
        ResultAddress(ListEntry, MakeIdList_020c5190(2, 0x76, 0x77)),
        ResultAddress(ValueEntry, MakeValueEntry(0x78)),
        ResultAddress(ValueEntry, MakeValueEntry(0x79)),
        ResultAddress(ListEntry, MakeIdList_020c5190(3, 0x7a, 0x7b, 0x7c)),
        ResultAddress(ListEntry, MakeIdList_020c5190(2, 0x7d, 0x7e)),
        ResultAddress(ValueEntry, MakeValueEntry(0x7f)),
        ResultAddress(ListEntry, MakeIdList_020c5190(3, 0x80, 0x81, 0x82)),
        ResultAddress(BreakEntry, MakeBreakEntry()),
        ResultAddress(ValueEntry, MakeValueEntry(0x83)),
        ResultAddress(ValueEntry, MakeValueEntry(0x84)),
        ResultAddress(ValueEntry, MakeValueEntry(0x85)),
        ResultAddress(ValueEntry, MakeValueEntry(0x86)),
        ResultAddress(ValueEntry, MakeValueEntry(0x87)),
        ResultAddress(ValueEntry, MakeValueEntry(0x88)),
        ResultAddress(ListEntry, MakeIdList_020c5190(2, 0x89, 0x8a)),
        ResultAddress(ValueEntry, MakeValueEntry(0x8b)),
        ResultAddress(ValueEntry, MakeValueEntry(0x8c)),
        ResultAddress(BreakEntry, MakeBreakEntry()),
        ResultAddress(ValueEntry, MakeValueEntry(0x8d)),
        ResultAddress(ValueEntry, MakeValueEntry(0x8e)),
        ResultAddress(ValueEntry, MakeValueEntry(0x8f)),
        ResultAddress(ValueEntry, MakeValueEntry(0x90)),
        ResultAddress(ValueEntry, MakeValueEntry(0x91)));
}
