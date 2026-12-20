#include "nitro/types.h"
#include "nitro/fx_types.h"

#define FX32_SHIFT 12
#define FX32_ONE 0x1000

typedef struct FieldScreenPoint {
    fx32 x;
    fx32 y;
} FieldScreenPoint;

extern const FieldScreenPoint gCounterHudDigitPosition_0209df9c;

typedef struct HudDigit {
    s16 width;
    s16 height;
    u32 texture;
    u32 palette;
} HudDigit;

typedef struct HudModel {
    u8 data[0x104];
} HudModel;

typedef struct HudCounterField {
    u8 enabled : 1;
    u8 reserved : 7;
    u8 bitCount;
    u16 bitOffset;
} HudCounterField;

typedef struct CounterHud {
    s32 state;
    s32 fadeState;
    u8 reserved008[0x34 - 8];
    HudDigit digits[10];
    u8 reserved0ac[0xf0 - 0xac];
    BOOL enabled;
    u8 reserved0f4[4];
    BOOL fadeEnabled;
    u8 reserved0fc[4];
    fx32 animatedValue;
    u8 drawFlags;
    u8 reserved105[0x4dc - 0x105];
    HudModel panel;
    u8 reserved5e0[0x704 - 0x5e0];
    HudModel variants[2];
    HudCounterField counter;
} CounterHud;

typedef void (*HudHandler)(CounterHud *hud);

typedef struct CounterHandlers {
    HudHandler entries[6];
} CounterHandlers;

typedef struct FadeHandlers {
    HudHandler entries[5];
} FadeHandlers;

extern CounterHandlers gCounterHudStateHandlers_0209efbc;
extern FadeHandlers gFadeSequenceHandlers_0209efa8;

#pragma opt_propagation off

extern CounterHud *gCounterHudWork_020a04cc;
extern void DrawCounterDigits_0207c540(CounterHud *hud);
extern void DrawScaledTextureQuad_0207ca04(const FieldScreenPoint *position, fx32 scale,
                                  HudDigit *digit, u32 color);
extern void SetFadeOrthoCamera_0207c960(void);
extern void SceneNode_Draw_01ffb12c(HudModel *model);

static inline void DrawCounterHud(CounterHud *hud)
{
    u32 flags;
    if (!(hud->drawFlags & 0x80)) {
        if (hud->drawFlags & 2) {
            FieldScreenPoint position = gCounterHudDigitPosition_0209df9c;
            u32 value = 0;
            if (hud->animatedValue >= 0) {
                value = hud->animatedValue >> FX32_SHIFT;
            }
            if (value < 10) {
                DrawScaledTextureQuad_0207ca04(&position, FX32_ONE, &hud->digits[value % 10], 0x7fff);
            } else {
                position.x += 7 * FX32_ONE;
                DrawScaledTextureQuad_0207ca04(&position, FX32_ONE, &hud->digits[value % 10], 0x7fff);
                position.x -= 14 * FX32_ONE;
                DrawScaledTextureQuad_0207ca04(&position, FX32_ONE, &hud->digits[value / 10], 0x7fff);
            }
        }
        if (hud->drawFlags & 1) {
            SetFadeOrthoCamera_0207c960();
            SceneNode_Draw_01ffb12c(&hud->panel);
        }
        {
            flags = hud->drawFlags;
            if (flags & 0xc) {
                int variant;
                SetFadeOrthoCamera_0207c960();
                variant = (flags & 8) ? 1 : 0;
                SceneNode_Draw_01ffb12c(&hud->variants[variant]);
            }
        }
    }
    hud->drawFlags = 0;
}

int UpdateAndDrawCounterHud_0207b860(void)
{
    CounterHandlers handlers = gCounterHudStateHandlers_0209efbc;
    FadeHandlers fades = gFadeSequenceHandlers_0209efa8;
    CounterHud *hud = gCounterHudWork_020a04cc;
    if (hud->enabled && hud->counter.enabled) {
        DrawCounterDigits_0207c540(hud);
    }
    if (hud->enabled && handlers.entries[hud->state] != NULL) {
        handlers.entries[hud->state](hud);
    }
    if (hud->fadeEnabled && fades.entries[hud->fadeState] != NULL) {
        fades.entries[hud->fadeState](hud);
        hud->drawFlags |= 0x80;
    }
    DrawCounterHud(hud);

    return 0;
}
