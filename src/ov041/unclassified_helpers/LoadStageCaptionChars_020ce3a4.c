#include "nitro/types.h"
#include "nnsys/g2d.h"

typedef struct StageTextLine {
    u32 messageId;
    s16 charStart;
    s16 charBase;
    u16 width;
    u16 rows;
    int offset;
    int fixedStart;
} StageTextLine;

typedef struct StageTextSurface {
    u8 reserved00[0x24];
    u8 *chars;
} StageTextSurface;

typedef struct StageCaption {
    u8 reserved000[0x20];
    StageTextSurface *surface;
    u8 reserved024[8];
    u16 tileBase;
    u8 reserved02e[0x44 - 0x2e];
    int charOffset;
    int lineCount;
    int unk4c;
    int unk50;
    int queuedCount;
    StageTextLine lines[3];
    StageTextLine queued[3];
    StageTextLine notice;
    StageTextLine line;
    int state;
    int previousState;
    void *charData;
    NNSG2dCharacterData *unpackedChars;
    void *messages;
    u8 reserved10c[8];
    BOOL hidden;
} StageCaption;

extern u32 MakePrimaryVramKey_020711ec(u32 id);
extern void *LoadFileAllocFromHeapTail_0202c48c(u32 key, int kind);
extern BOOL NNS_G2dGetUnpackedBGCharacterData_02014d38(void *resource, NNSG2dCharacterData **outData);

void LoadStageCaptionChars_020ce3a4(StageCaption *caption)
{
    caption->charData = LoadFileAllocFromHeapTail_0202c48c(MakePrimaryVramKey_020711ec(0xd), 0xe);
    NNS_G2dGetUnpackedBGCharacterData_02014d38(caption->charData, &caption->unpackedChars);
}
