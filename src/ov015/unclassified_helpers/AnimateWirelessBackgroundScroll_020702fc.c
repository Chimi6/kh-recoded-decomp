#include "nitro/types.h"
#include "ov027/WidgetPoint.h"

typedef int fx32;

#pragma opt_propagation on

#pragma opt_common_subs off

enum {
    RECORD_SELECTION_GROUP_COUNT = 22,
    RECORD_SELECTION_GROUP_CAPACITY = 16
};

typedef struct RecordSelectionView {
    WidgetPoint position;
    WidgetPoint offset;
    WidgetPoint scale;
    void *selection;
    s32 recordIds[RECORD_SELECTION_GROUP_COUNT];
    u8 objSlots[RECORD_SELECTION_GROUP_COUNT][RECORD_SELECTION_GROUP_CAPACITY];
    u8 recordSlots[RECORD_SELECTION_GROUP_COUNT][RECORD_SELECTION_GROUP_CAPACITY];
    u8 priorities[RECORD_SELECTION_GROUP_COUNT][RECORD_SELECTION_GROUP_CAPACITY];
    u8 counts[RECORD_SELECTION_GROUP_COUNT];
    u8 basePriority;
    struct {
        u8 mode : 2;
        u8 flag2 : 1;
        u8 visible : 1;
        u8 flag4 : 1;
        u8 flag5 : 1;
        u8 flag6 : 1;
        u8 flag7 : 1;
    } flags;
} RecordSelectionView;

typedef union WirelessPaletteColor {
    u16 value;
    struct {
        u16 red : 5;
        u16 green : 5;
        u16 blue : 5;
        u16 unused : 1;
    } rgb;
} WirelessPaletteColor;

typedef struct WirelessSelectionResource {
    u8 data[0x70];
} WirelessSelectionResource;

typedef RecordSelectionView WirelessSelectionView;

typedef struct WirelessMenuContext {
    u8 reserved00[2];
    s8 choiceType;
    s8 choiceIndex;
    u8 reserved04[0xbc - 4];
    u8 focusMode;
    u8 reservedbd[0xc2 - 0xbd];
    WirelessPaletteColor baseColor;
    WirelessPaletteColor highlightColor;
    u8 reservedc6[0x16];
    s32 phaseDegrees;
    u8 reservede0[2];
    struct {
        u8 increasing : 1;
        u8 enabled : 1;
        u8 subEngine : 1;
        u8 reserved : 5;
    } paletteFlags;
    u8 reservede3;
    u8 reservede4[0x69dc];
    u8 widgetManager[0x6444];
    u16 touchCursor;
    u8 reservedcf06[0x52];
    WirelessSelectionResource selections[3];
    WirelessSelectionView views[3];
    u8 reserveddeac[0x18];
} WirelessMenuContext;

#define FX32_SHIFT 12
#define FX32_ONE 0x1000
#define FX32_HALF 0x800
#define FX32_PI 0x3244

typedef struct SubBackgroundScrollRegisters {
    volatile u32 bg0;
    volatile u32 bg1;
    volatile u32 bg2;
} SubBackgroundScrollRegisters;

extern WirelessMenuContext *gWirelessMenuWork_0207e960;
extern const s16 gSinFx12Table_0205356c[4096];

static inline fx32 DegreesToFixed(s32 degrees)
{
    float rounded;
    if (degrees > 0) {
        rounded = degrees * FX32_ONE + 0.5f;
    } else {
        rounded = degrees * FX32_ONE - 0.5f;
    }
    return (fx32)rounded;
}

void AnimateWirelessBackgroundScroll_020702fc(void)
{
    s32 degrees;
    fx32 fixedDegrees;
    s64 radians;
    s32 angleIndex;
    fx32 cosine;
    s32 offset;
    SubBackgroundScrollRegisters *registers =
        (SubBackgroundScrollRegisters *)0x04001010;

    gWirelessMenuWork_0207e960->phaseDegrees += 4;
    gWirelessMenuWork_0207e960->phaseDegrees %= 360;
    degrees = gWirelessMenuWork_0207e960->phaseDegrees;
    fixedDegrees = DegreesToFixed(degrees);
    radians = (s64)fixedDegrees * FX32_PI / (180 * FX32_ONE);
    angleIndex = (radians * 0x10000 / (2 * FX32_PI)) & 0xffff;
    cosine = gSinFx12Table_0205356c[(0x400 - (angleIndex >> 4)) & 0xfff];
    offset = (s32)(((s64)cosine * 2 + FX32_HALF) >> FX32_SHIFT);
    registers->bg0 = ((u32)(offset + 2) << 16) & 0x01ff0000;
    registers->bg2 = ((u32)(-2 - offset) << 16) & 0x01ff0000;
}
