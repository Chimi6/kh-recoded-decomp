#include "nitro/types.h"

extern const u16 gFieldTextFormats_spacedColon_0209ef6c[];
extern const u16 gFieldTextFormats_colonSpace_0209ef74[];
extern const u16 gFieldTextFormats_copyString_0209ef7c[];
extern const u16 gFieldTextFormats_joinThreeStrings_0209ef84[];

typedef struct PanelHeaderState {
    u8 reserved00[0x18];
    u16 *headerText;
} PanelHeaderState;

extern PanelHeaderState *gSubscenePanelWork_020a04c8;
extern short GetLanguageIndex_0202b788(void);
extern signed char GetCtxModeByte_02068084(void);
extern s32 GetCurrentSceneEntryIndex_02067ed4(void);
extern s32 OS_SNPrintf_0202e080(u16 *out, u32 length, const u16 *format, ...);
extern void NNSi_FndFreeFromDefaultHeap_0202a1c4(void *block);
extern u32 LengthTerminatedHalfwords(const u16 *text);
extern void *NNSi_FndAllocFromDefaultHeap_0202a178(u32 size);
extern BOOL IsPanelMapUpdateAllowed_0207a8fc(PanelHeaderState *panel);
extern void DrawCacheHeaderText_020b5a30(const u16 *text);

static inline BOOL HasHeaderCharacter(const u16 *text)
{
    return *text != 0;
}

void SetPanelHeaderText_0207b0c0(const u16 *prefix, const u16 *name)
{
    PanelHeaderState *panel = gSubscenePanelWork_020a04c8;
    BOOL showPrefix = TRUE;
    const u16 *separator;
    s32 mode, panelId;
    u16 buffer[0x40];
    u16 *source, *destination;
    u16 character;

    separator = GetLanguageIndex_0202b788() == 2 ? gFieldTextFormats_spacedColon_0209ef6c : gFieldTextFormats_colonSpace_0209ef74;
    mode = GetCtxModeByte_02068084();
    panelId = GetCurrentSceneEntryIndex_02067ed4();
    if (mode == 0) {
        switch (panelId) {
        case 1:
        case 2:
        case 3:
            showPrefix = FALSE;
            break;
        }
    }
    if (prefix == NULL || !showPrefix) {
        OS_SNPrintf_0202e080(buffer, 0x40, gFieldTextFormats_copyString_0209ef7c, name);
    } else {
        OS_SNPrintf_0202e080(buffer, 0x40, gFieldTextFormats_joinThreeStrings_0209ef84, prefix, separator, name);
    }
    if (panel->headerText != NULL) {
        NNSi_FndFreeFromDefaultHeap_0202a1c4(panel->headerText);
    }
    panel->headerText = NNSi_FndAllocFromDefaultHeap_0202a178((LengthTerminatedHalfwords(buffer) + 1) * sizeof(u16));
    source = buffer;
    destination = panel->headerText;
    character = *source;
    if (HasHeaderCharacter(source)) {
        do {
            if (character != '\n') {
                *destination++ = character;
            }
            character = *++source;
        } while (character != 0);
    }
    *destination = 0;
    if (IsPanelMapUpdateAllowed_0207a8fc(panel)) {
        DrawCacheHeaderText_020b5a30(panel->headerText);
    }
}
