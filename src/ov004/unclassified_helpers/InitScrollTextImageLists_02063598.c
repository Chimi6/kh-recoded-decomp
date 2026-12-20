#include "nitro/types.h"

typedef struct {
    u8 reserved[0x6434];
} ScrollImageList;

typedef struct {
    u32 resourceKey;
    u32 engine;
    u32 options;
    u32 reserved;
} ScrollImageListConfig;

typedef struct {
    u8 reserved00[0xc];
    u32 messageResource;
    u8 reserved10[0x10918 - 0x10];
    s32 mainLineHandles[4];
    u8 reserved10928[0x21258 - 0x10928];
    s32 subLineHandles[4];
    u8 reserved21268[0x23ad4 - 0x21268];
    ScrollImageList mainImages;
    ScrollImageList subImages;
} ScrollTextImageWork;

typedef struct {
    u32 frameCount;
    ScrollTextImageWork *work;
    u32 reserved08[6];
} ScrollTextGlobals;

extern ScrollTextGlobals gScrollTextGlobals_020645a0;
extern void InitObjManager_0204efa8(ScrollImageList *manager, ScrollImageListConfig *config);
extern s32 end_key_share_and_register_result_02063558(ScrollImageList *manager, int value);

void InitScrollTextImageLists_02063598(void)
{
    ScrollImageListConfig config;
    int line;

    config.resourceKey = (((gScrollTextGlobals_020645a0.work->messageResource + 0x8000) & 0x00fffffc) << 7) | 0x80000005;
    config.engine = 1;
    config.options = 0;
    config.reserved = 0;
    InitObjManager_0204efa8(&gScrollTextGlobals_020645a0.work->mainImages, &config);
    config.engine = 2;
    InitObjManager_0204efa8(&gScrollTextGlobals_020645a0.work->subImages, &config);
    for (line = 0; line < 4; line++) {
        gScrollTextGlobals_020645a0.work->mainLineHandles[line] = end_key_share_and_register_result_02063558(&gScrollTextGlobals_020645a0.work->mainImages, line);
        gScrollTextGlobals_020645a0.work->subLineHandles[line] = end_key_share_and_register_result_02063558(&gScrollTextGlobals_020645a0.work->subImages, line);
    }
}
